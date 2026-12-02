#pragma once
#include <Arduino.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <ESP_I2S.h>
#include "voice_pins.h"
#include "secrets.h"

extern String statusLine;
extern void setMood(Mood m);
extern void drawUi();

#ifndef ENABLE_VOICE_ASSISTANT
#define ENABLE_VOICE_ASSISTANT 0
#endif

// 3 seconds keeps the mono recording under 96 kB on the no-PSRAM N8 module.
// PCM capture is held in a single allocation and sent to a trusted LAN relay.
namespace VoiceAssistant {
constexpr uint32_t MAX_SECONDS = 3;
constexpr size_t MAX_PCM_SAMPLES = VoicePins::MIC_SAMPLE_RATE * MAX_SECONDS;
constexpr size_t WAV_HEADER_BYTES = 44;
constexpr size_t MAX_WAV_BYTES = WAV_HEADER_BYTES + MAX_PCM_SAMPLES * sizeof(int16_t);
constexpr size_t RX_FRAMES = 256;
static bool ready = false;
static bool previousPressed = false;
static I2SClass microphoneI2S(I2S_NUM_0);
static I2SClass speakerI2S(I2S_NUM_1);

inline void put16(uint8_t *p, uint16_t v) { p[0] = v & 0xff; p[1] = v >> 8; }
inline void put32(uint8_t *p, uint32_t v) { p[0]=v&0xff; p[1]=(v>>8)&0xff; p[2]=(v>>16)&0xff; p[3]=(v>>24)&0xff; }
inline uint16_t get16(const uint8_t *p) { return (uint16_t)p[0] | ((uint16_t)p[1] << 8); }
inline uint32_t get32(const uint8_t *p) { return (uint32_t)p[0] | ((uint32_t)p[1]<<8) | ((uint32_t)p[2]<<16) | ((uint32_t)p[3]<<24); }
inline void writeWavHeader(uint8_t *h, uint32_t dataBytes) {
  memcpy(h, "RIFF", 4); put32(h+4, 36+dataBytes); memcpy(h+8, "WAVEfmt ", 8);
  put32(h+16, 16); put16(h+20, 1); put16(h+22, 1); put32(h+24, VoicePins::MIC_SAMPLE_RATE);
  put32(h+28, VoicePins::MIC_SAMPLE_RATE*2); put16(h+32, 2); put16(h+34, 16);
  memcpy(h+36, "data", 4); put32(h+40, dataBytes);
}

inline bool begin() {
#if !ENABLE_VOICE_ASSISTANT
  return false;
#else
  pinMode(VoicePins::PUSH_TO_TALK, INPUT_PULLUP);
  pinMode(VoicePins::AMP_SD_MODE, OUTPUT);
  digitalWrite(VoicePins::AMP_SD_MODE, LOW);
  microphoneI2S.setPins(VoicePins::MIC_SCK, VoicePins::MIC_WS, -1, VoicePins::MIC_SD);
  if (!microphoneI2S.begin(I2S_MODE_STD, VoicePins::MIC_SAMPLE_RATE,
                           I2S_DATA_BIT_WIDTH_32BIT, I2S_SLOT_MODE_STEREO)) return false;
  speakerI2S.setPins(VoicePins::SPEAKER_BCLK, VoicePins::SPEAKER_LRCLK,
                     VoicePins::SPEAKER_DIN, -1);
  if (!speakerI2S.begin(I2S_MODE_STD, VoicePins::SPEAKER_SAMPLE_RATE,
                        I2S_DATA_BIT_WIDTH_32BIT, I2S_SLOT_MODE_STEREO)) {
    microphoneI2S.end(); return false;
  }
  ready = true;
  return true;
#endif
}

inline bool speakResponse(HTTPClient &http, uint8_t *scratch, size_t scratchSize) {
  int code = http.POST(scratch, scratchSize);
  if (code != HTTP_CODE_OK) { http.end(); return false; }
  WiFiClient *stream = http.getStreamPtr();
  int bodySize = http.getSize();
  if (!stream || bodySize < 44 || bodySize > 350000) { http.end(); return false; }
  uint8_t wavHeader[44];
  if (stream->readBytes(wavHeader, sizeof(wavHeader)) != sizeof(wavHeader) ||
      memcmp(wavHeader, "RIFF", 4) || memcmp(wavHeader+8, "WAVE", 4) ||
      get16(wavHeader+20) != 1 || get16(wavHeader+22) != 1 ||
      get16(wavHeader+34) != 16 || get32(wavHeader+24) != VoicePins::SPEAKER_SAMPLE_RATE) {
    http.end(); return false;
  }
  uint32_t dataBytes = get32(wavHeader+40);
  if (dataBytes > (uint32_t)bodySize-44 || (dataBytes & 1)) { http.end(); return false; }
  statusLine = "Speaking"; setMood(Mood::Speaking); drawUi();
  digitalWrite(VoicePins::AMP_SD_MODE, HIGH);
  int16_t pcm[256]; int32_t tx[512]; uint32_t remaining = dataBytes;
  while (remaining && http.connected()) {
    size_t want = min((uint32_t)sizeof(pcm), remaining);
    size_t got = stream->readBytes((uint8_t*)pcm, want);
    if (!got || (got & 1)) break;
    size_t count = got/2;
    for (size_t i=0; i<count; ++i) {
      int32_t sample = (int32_t)pcm[i] * 65536;
      tx[2*i] = sample; tx[2*i+1] = sample;
    }
    size_t written = 0;
    written = speakerI2S.write(tx, count*2*sizeof(int32_t));
    if (written != count*2*sizeof(int32_t)) break;
    remaining -= got;
  }
  digitalWrite(VoicePins::AMP_SD_MODE, LOW);
  http.end();
  return remaining == 0;
}

inline void runTurn() {
  if (!ready || WiFi.status() != WL_CONNECTED || String(VOICE_RELAY_URL).length() == 0) return;
  if (ESP.getMaxAllocHeap() < MAX_WAV_BYTES + 48*1024) return;
  uint8_t *wav = (uint8_t*)malloc(MAX_WAV_BYTES);
  if (!wav) return;
  statusLine = "Listening - release button"; setMood(Mood::Listening); drawUi();
  size_t samples = 0;
  int32_t input[RX_FRAMES*2];
  size_t bytesRead = 0;
  const uint32_t start = millis();
  // Button is held to record. M1 L/R is strapped low (left slot); choose slot 0.
  while (digitalRead(VoicePins::PUSH_TO_TALK) == LOW && samples < MAX_PCM_SAMPLES && millis()-start < MAX_SECONDS*1000UL) {
    bytesRead = microphoneI2S.readBytes((char*)input, sizeof(input));
    if (bytesRead < 8) continue;
    size_t frames = bytesRead / (2*sizeof(int32_t));
    for (size_t i=0; i<frames && samples<MAX_PCM_SAMPLES; ++i) {
      // INMP441 emits 24-bit signed data in a 32-bit I²S slot; retain the upper 16 bits.
      uint16_t sample = (uint16_t)((uint32_t)input[2*i] >> 16);
      wav[WAV_HEADER_BYTES + samples*2] = (uint8_t)(sample & 0xff);
      wav[WAV_HEADER_BYTES + samples*2 + 1] = (uint8_t)(sample >> 8);
      samples++;
    }
  }
  if (samples < VoicePins::MIC_SAMPLE_RATE/4) { free(wav); return; }
  statusLine = "Thinking"; setMood(Mood::Thinking); drawUi();
  uint32_t dataBytes = samples*2;
  writeWavHeader(wav, dataBytes);
  HTTPClient http;
  if (!http.begin(VOICE_RELAY_URL)) { free(wav); return; }
  http.setTimeout(45000);
  http.addHeader("Content-Type", "audio/wav");
  if (strlen(VOICE_DEVICE_TOKEN)) http.addHeader("X-Device-Token", VOICE_DEVICE_TOKEN);
  // upload buffer contains header followed by captured PCM; stream response directly into I²S.
  speakResponse(http, wav, WAV_HEADER_BYTES+dataBytes);
  free(wav);
  statusLine = "Ready"; setMood(Mood::Happy); drawUi();
}

inline void handleButton() {
  if (!ready) return;
  bool pressed = digitalRead(VoicePins::PUSH_TO_TALK) == LOW;
  if (pressed && !previousPressed) {
    delay(25);
    if (digitalRead(VoicePins::PUSH_TO_TALK) == LOW) runTurn();
  }
  previousPressed = digitalRead(VoicePins::PUSH_TO_TALK) == LOW;
}
}
