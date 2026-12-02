#pragma once
// Pins observed in ../retro-bot.kicad_pcb. Do not treat suggested alternate pins as routed.
namespace Pins {
constexpr int I2C_SDA = 18, I2C_SCL = 17, MPU_INT = 15;
constexpr int TFT_PIN_SCLK = 12, TFT_PIN_MOSI = 11, TFT_PIN_DC = 9, TFT_PIN_RST = 14, TFT_PIN_CS = 10;
constexpr int AMP_DIN = 17, AMP_BCLK = 4, AMP_LRCLK = 4; // board shorts BCLK and LRCLK
constexpr int MIC_SCK = 16, MIC_WS = 5, MIC_SD = 4;
constexpr int RGB_R = 41, RGB_G = 40, RGB_B = 21;
constexpr int BATTERY_ADC = -1; // No MCU ADC input is routed from the divider in this PCB revision.
}
