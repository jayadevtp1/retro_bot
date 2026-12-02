#pragma once
// Fill locally. Never commit Wi-Fi credentials or API keys.
#define WIFI_SSID ""
#define WIFI_PASSWORD ""
#define OTA_PASSWORD ""

// Voice runs only after the PCB ECO documented in VOICE_ASSISTANT_HARDWARE.md.
// The backend URL must be a trusted host on the same LAN, e.g. http://192.168.1.20:8765/voice
#define ENABLE_VOICE_ASSISTANT 0
#define VOICE_RELAY_URL ""
#define VOICE_DEVICE_TOKEN ""
