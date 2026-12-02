#pragma once

#include <TFT_eSPI.h>
#pragma push_macro("DEFAULT")
#undef DEFAULT
namespace ZeroEyes {
#include "Zero_RoboEyes.h"
}
#pragma pop_macro("DEFAULT")
#undef N
#undef NE
#undef E
#undef SE
#undef S
#undef SW
#undef W
#undef NW
#undef ON
#undef OFF
#undef CU
#undef CUE
#undef LEFT
#undef RIGHT

// RoboEyes was written for Adafruit_GFX style monochrome displays. This thin
// adapter maps its 0/1 palette to TFT_eSPI RGB565 and places the eye canvas
// below the status bar without changing the upstream animation implementation.
class RoboEyesTftCanvas {
 public:
  explicit RoboEyesTftCanvas(TFT_eSPI& screen) : tft(screen) {}
  void clearDisplay() { tft.fillRect(0, Y_OFFSET, WIDTH, HEIGHT, TFT_BLACK); }
  void display() {}
  void fillRect(int x, int y, int w, int h, uint8_t c) { tft.fillRect(x, y + Y_OFFSET, w, h, color(c)); }
  void drawRect(int x, int y, int w, int h, uint8_t c) { tft.drawRect(x, y + Y_OFFSET, w, h, color(c)); }
  void fillRoundRect(int x, int y, int w, int h, int r, uint8_t c) { tft.fillRoundRect(x, y + Y_OFFSET, w, h, r, color(c)); }
  void drawRoundRect(int x, int y, int w, int h, int r, uint8_t c) { tft.drawRoundRect(x, y + Y_OFFSET, w, h, r, color(c)); }
  void drawLine(int x0, int y0, int x1, int y1, uint8_t c) { tft.drawLine(x0, y0 + Y_OFFSET, x1, y1 + Y_OFFSET, color(c)); }
  void fillTriangle(int x0, int y0, int x1, int y1, int x2, int y2, uint8_t c) {
    tft.fillTriangle(x0, y0 + Y_OFFSET, x1, y1 + Y_OFFSET, x2, y2 + Y_OFFSET, color(c));
  }
  void drawCircle(int x, int y, int r, uint8_t c) { tft.drawCircle(x, y + Y_OFFSET, r, color(c)); }
  void fillCircle(int x, int y, int r, uint8_t c) { tft.fillCircle(x, y + Y_OFFSET, r, color(c)); }

  static constexpr int WIDTH = 240;
  static constexpr int HEIGHT = 185;
  static constexpr int Y_OFFSET = 42;

 private:
  TFT_eSPI& tft;
  uint16_t color(uint8_t index) const { return index == 0 ? TFT_BLACK : TFT_CYAN; }
};

using RetroRoboEyes = ZeroEyes::RoboEyes<RoboEyesTftCanvas>;

