#include <Arduino.h>
#include <Wire.h>
#include <WiFi.h>
#include <time.h>
#include <WebServer.h>
#include <ArduinoOTA.h>
#include <TFT_eSPI.h>
#include <Preferences.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include "pins.h"
#include "secrets.h"
#include "pet_face.h"

// Retro-Bot firmware: display, IMU, RGB, clock, focus/calm timers, Wi-Fi/NTP
// and OTA. Voice is optional and disabled by default until the audio PCB ECO;
// J4 touch signals and battery sensing are not routed in the current PCB.
TFT_eSPI tft;
RoboEyesTftCanvas eyeCanvas(tft);
RetroRoboEyes petEyes(eyeCanvas);
Preferences prefs;
WebServer server(80);

enum class Mood : uint8_t { Happy, Listening, Thinking, Speaking, Sleep, Angry, LowBattery, Surprised };
enum class Page : uint8_t { Home, Focus, Calm, Settings };
enum class TimerState : uint8_t { Idle, Focus, Break, Paused, Calm };
Mood mood = Mood::Happy;
Page page = Page::Home;
TimerState timerState = TimerState::Idle;
uint32_t timerDeadlineMs = 0, pausedRemaining = 0, lastUi = 0, lastImu = 0;
uint8_t profile = 0, brightness = 180, volume = 70;
int16_t ax = 0, ay = 0, az = 0;
uint32_t sessionCount = 0;
String statusLine = "Starting";
void setMood(Mood m);
void drawUi();
#include "voice_assistant.h"

const uint16_t focusMins[] = {25, 50, 15};
const uint16_t breakMins[] = {5, 10, 3};

void setRgb(uint8_t r, uint8_t g, uint8_t b) {
  // J5 passes three LED channels through series resistors; polarity depends on the LED.
  analogWrite(Pins::RGB_R, r); analogWrite(Pins::RGB_G, g); analogWrite(Pins::RGB_B, b);
}
void setMood(Mood m) {
  mood = m;
  switch (m) {
    case Mood::Happy: petEyes.setMood(ZeroEyes::HAPPY); break;
    case Mood::Listening: petEyes.setMood(ZeroEyes::FOCUSED); break;
    case Mood::Thinking: petEyes.setMood(ZeroEyes::CURIOUS); break;
    case Mood::Speaking: petEyes.setMood(ZeroEyes::GLEE); break;
    case Mood::Sleep: petEyes.setMood(ZeroEyes::SLEEPY); break;
    case Mood::Angry: petEyes.setMood(ZeroEyes::ANGRY); break;
    case Mood::LowBattery: petEyes.setMood(ZeroEyes::LOW_BATTERY_EYES); break;
    case Mood::Surprised: petEyes.setMood(ZeroEyes::SURPRISED); break;
  }
  switch (m) {
    case Mood::Happy: setRgb(0, 180, 0); break;
    case Mood::Listening: setRgb(0, 0, 180); break;
    case Mood::Thinking: setRgb(100, 0, 180); break;
    case Mood::Speaking: setRgb(0, 150, 180); break;
    case Mood::Sleep: setRgb(0, 0, 30); break;
    case Mood::Angry: setRgb(180, 0, 0); break;
    case Mood::LowBattery: setRgb((millis() / 350) % 2 ? 180 : 0, 0, 0); break;
    case Mood::Surprised: setRgb(0, 80, 180); break;
  }
}
String timeText() {
  struct tm t; if (!getLocalTime(&t, 10)) return "--:--";
  char b[24]; strftime(b, sizeof(b), "%H:%M  %a %d %b", &t); return String(b);
}
uint32_t remaining() {
  if (timerState == TimerState::Paused || timerState == TimerState::Idle) return pausedRemaining;
  int32_t d = (int32_t)(timerDeadlineMs - millis()); return d > 0 ? d / 1000 : 0;
}
void beginTimer(TimerState s, uint32_t seconds) {
  timerState = s; pausedRemaining = seconds; timerDeadlineMs = millis() + seconds * 1000UL;
  setMood(s == TimerState::Calm ? Mood::Sleep : Mood::Thinking);
}
void stopTimer() { timerState = TimerState::Idle; pausedRemaining = 0; setMood(Mood::Happy); }
void updateTimer() {
  if ((timerState == TimerState::Focus || timerState == TimerState::Break || timerState == TimerState::Calm) && (int32_t)(timerDeadlineMs - millis()) <= 0) {
    if (timerState == TimerState::Focus) { sessionCount++; beginTimer(TimerState::Break, breakMins[profile] * 60); statusLine = "Focus done. Break time!"; }
    else if (timerState == TimerState::Break) { stopTimer(); statusLine = "Break done. Ready?"; }
    else { stopTimer(); statusLine = "Calm session complete"; }
  }
}
void drawUi() {
  tft.fillScreen(TFT_BLACK); tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.setTextSize(2); tft.setCursor(8, 8); tft.print("RETRO-BOT");
  tft.setTextSize(1); tft.setCursor(8, 30); tft.print(timeText());
  tft.drawFastHLine(8, 231, 224, TFT_DARKGREY);
  tft.setTextSize(2);
  if (page == Page::Focus) {
    tft.setCursor(18, 246); tft.print("FOCUS");
    tft.setTextSize(3); tft.setCursor(70, 276); uint32_t r = remaining();
    char b[12]; snprintf(b, sizeof(b), "%02lu:%02lu", (unsigned long)(r/60), (unsigned long)(r%60)); tft.print(b);
  } else if (page == Page::Calm) {
    tft.setCursor(18, 246); tft.print("CALM SOS");
    tft.setTextSize(2); tft.setCursor(14, 280); tft.print("Breathe in... out...");
    tft.setCursor(90, 305); uint32_t r = remaining(); tft.printf("%02lu:%02lu", (unsigned long)(r/60), (unsigned long)(r%60));
  } else if (page == Page::Settings) {
    tft.setCursor(12, 245); tft.print("SETTINGS"); tft.setTextSize(1);
    tft.setCursor(12, 275); tft.printf("Brightness %u   Volume %u", brightness, volume);
    tft.setCursor(12, 292); tft.printf("Focus profile %u  Sessions %lu", profile+1, (unsigned long)sessionCount);
    tft.setCursor(12, 308); tft.print("Serial: p profile, +/- light");
  } else {
    tft.setCursor(8, 242); tft.print("AI  FOCUS  MOVE  CALM");
    tft.setCursor(8, 270); tft.print("EXERCISE WEATHER TASKS");
    tft.setTextSize(1); tft.setCursor(8, 300); tft.print(statusLine);
    tft.setCursor(8, 313); tft.print("Tap buttons via serial: f/m/c/s");
  }
  tft.setTextSize(1);
}
void readImu() {
  // MPU6050 raw accelerometer registers. I2C address 0x68 (AD0 low on board).
  Wire.beginTransmission(0x68); Wire.write(0x3B);
  if (Wire.endTransmission(false) != 0 || Wire.requestFrom(0x68, 6, true) != 6) return;
  ax = (Wire.read()<<8) | Wire.read(); ay = (Wire.read()<<8) | Wire.read(); az = (Wire.read()<<8) | Wire.read();
  if (abs((int)ax) > 12000) petEyes.setPosition(ax > 0 ? 3 : 7);
  else if (abs((int)ay) > 12000) petEyes.setPosition(ay > 0 ? 5 : 1);
  else petEyes.setPosition(0);
  if (abs((int)ax) > 24000 || abs((int)ay) > 24000) { setMood(Mood::Surprised); }
}
void connectServices() {
  if (strlen(WIFI_SSID) == 0) { statusLine = "Set Wi-Fi in include/secrets.h"; return; }
  WiFi.mode(WIFI_STA); WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  uint32_t start = millis(); while (WiFi.status() != WL_CONNECTED && millis()-start < 12000) delay(250);
  if (WiFi.status() == WL_CONNECTED) {
    configTzTime("IST-5:30", "pool.ntp.org", "time.google.com");
    ArduinoOTA.setHostname("retro-bot");
    if (strlen(OTA_PASSWORD)) ArduinoOTA.setPassword(OTA_PASSWORD);
    ArduinoOTA.begin(); statusLine = "Wi-Fi ready";
  } else statusLine = "Wi-Fi unavailable";
}
void startWeb() {
  server.on("/", HTTP_GET, [](){ server.send(200, "text/plain", "Retro-Bot online. GET /status"); });
  server.on("/status", HTTP_GET, [](){
    JsonDocument d; d["mood"]=(int)mood; d["timer"]=(int)timerState; d["remaining_s"]=remaining();
    d["battery_percent"]="unavailable: ADC not routed"; d["sessions"]=sessionCount;
    String out; serializeJson(d,out); server.send(200,"application/json",out);
  });
  server.begin();
}
void command(char c) {
  switch(c) {
    case 'f': page=Page::Focus; beginTimer(TimerState::Focus, focusMins[profile]*60); statusLine="Focus started"; break;
    case 'm': profile=(profile+1)%3; prefs.putUChar("profile",profile); statusLine="Focus profile changed"; break;
    case 'c': page=Page::Calm; beginTimer(TimerState::Calm,60); statusLine="Calm breathing started"; break;
    case 's': page=Page::Settings; break;
    case 'h': page=Page::Home; break;
    case ' ': if (timerState==TimerState::Paused) { timerState=TimerState::Focus; timerDeadlineMs=millis()+pausedRemaining*1000UL; } else if (timerState!=TimerState::Idle) { pausedRemaining=remaining(); timerState=TimerState::Paused; } else { page=Page::Home; } break;
    case 'x': stopTimer(); break;
    case '+': brightness=min(255,(int)brightness+16); prefs.putUChar("bright",brightness); statusLine="LCD backlight pin is not routed"; break;
    case '-': brightness=max(16,(int)brightness-16); prefs.putUChar("bright",brightness); statusLine="LCD backlight pin is not routed"; break;
    case 'p': profile=(profile+1)%3; break;
  }
}
void setup() {
  Serial.begin(115200); delay(150);
  pinMode(Pins::RGB_R,OUTPUT); pinMode(Pins::RGB_G,OUTPUT); pinMode(Pins::RGB_B,OUTPUT);
  prefs.begin("retro",false); brightness=prefs.getUChar("bright",180); profile=prefs.getUChar("profile",0); sessionCount=prefs.getUInt("sessions",0);
  tft.init(); tft.setRotation(0);
  eyeCanvas.clearDisplay();
  petEyes.begin(RoboEyesTftCanvas::WIDTH, RoboEyesTftCanvas::HEIGHT, 30);
  petEyes.setWidth(62, 62);
  petEyes.setHeight(58, 58);
  petEyes.setSpacebetween(24);
  petEyes.setBorderradius(20, 20);
  petEyes.setDisplayColors(0, 1);
  petEyes.setAutoblinker(true, 4, 3);
  petEyes.setIdleMode(true, 3, 2);
  Wire.begin(Pins::I2C_SDA,Pins::I2C_SCL); Wire.setClock(400000);
  Wire.beginTransmission(0x68); Wire.write(0x6B); Wire.write(0); Wire.endTransmission();
  if (!VoiceAssistant::begin()) Serial.println("Voice I2S disabled. Enable only after the voice PCB ECO and relay setup.");
  connectServices(); if (WiFi.status()==WL_CONNECTED) startWeb();
  setMood(Mood::Happy); Serial.println("Retro-Bot ready. Commands: f focus, space pause, x stop, c calm, s settings, h home, m profile, +/- brightness.");
}
void loop() {
  if (WiFi.status()==WL_CONNECTED) { ArduinoOTA.handle(); server.handleClient(); }
  while (Serial.available()) command((char)Serial.read());
  VoiceAssistant::handleButton();
  updateTimer();
  if (millis()-lastImu > 100) { lastImu=millis(); readImu(); }
  if (millis()-lastUi > 250) { lastUi=millis(); if (mood==Mood::LowBattery) setMood(mood); drawUi(); }
  petEyes.update();
  if (timerState==TimerState::Idle && millis()%10000 < 100) prefs.putUInt("sessions",sessionCount);
  delay(2);
}
