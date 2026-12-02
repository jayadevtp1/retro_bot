#pragma once
// Pin assignments in the latest schematic PDF (2026-12-02).
namespace VoicePins {
constexpr int MIC_SCK = 16;        // latest schematic label says GPI016; correct typo to GPIO16
constexpr int MIC_WS = 7;
constexpr int MIC_SD = 8;
constexpr int SPEAKER_BCLK = 4;
constexpr int SPEAKER_LRCLK = 5;
constexpr int SPEAKER_DIN = 6;
constexpr int AMP_SD_MODE = 1;     // proposed addition; use GPIO1 rather than strap GPIO3
constexpr int PUSH_TO_TALK = 2;    // proposed addition: button to GND, INPUT_PULLUP
constexpr uint32_t MIC_SAMPLE_RATE = 16000;
constexpr uint32_t SPEAKER_SAMPLE_RATE = 32000;
}
