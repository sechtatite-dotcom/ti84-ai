#pragma once

#include <stdint.h>

// Link port pins (2.5mm jack)
#define PIN_TIP   D0
#define PIN_RING  D1

// Authentication
#define PASSWORD  69420

// Display and pagination
#define SCREEN_WIDTH  16

// Camera
#define CAM_XCLK_FREQ      20000000
#define CAM_JPEG_QUALITY   7
#define CAM_FRAMESIZE      FRAMESIZE_SXGA
#define CAM_PROFILE_LOW       0
#define CAM_PROFILE_BALANCED  1
#define CAM_PROFILE_HIGH      2
#define CAM_PROFILE_DEFAULT   CAM_PROFILE_BALANCED

// AI API Configuration - GEMINI (FREE!)
#define USE_GEMINI         1
#define GEMINI_HOST        "generativelanguage.googleapis.com"
#define GEMINI_PATH        "/v1beta/models/gemini-1.5-flash:generateContent"
#define GEMINI_MODEL       "gemini-1.5-flash"

// WiFi AP portals
#define AP_SSID        "TI84AI"
#define AP_PASS        "12345678"
#define AP_IP          IPAddress(192, 168, 4, 1)

#define DEBUG_AP_SSID  "TI84CAM"
#define DEBUG_AP_PASS  "12345678"
#define DEBUG_AP_IP    IPAddress(192, 168, 8, 1)

// NVS storage keys
#define NVS_NAMESPACE  "ti84cfg"
#define NVS_KEY_SSID   "wifi_ssid"
#define NVS_KEY_PASS   "wifi_pass"
#define NVS_KEY_APIKEY "api_key"
#define NVS_KEY_DEBUGAP "debug_ap"
#define NVS_KEY_CAMPROF "cam_prof"
#define NVS_KEY_EAP_IDENTITY "eap_id"
#define NVS_KEY_PHOTORECAP "photo_recap"
#define NVS_KEY_DEEPSLEEP "deep_sleep"
#define DEFAULT_DEBUG_AP_ENABLED true
#define DEFAULT_PHOTO_RECAP_ENABLED false
#define DEFAULT_DEEPSLEEP_ENABLED true

// Deep Sleep Configuration (Battery saving!)
#define ENABLE_DEEPSLEEP           1
#define DEEPSLEEP_TIMEOUT_MS       300000    // 5 minutes of inactivity
#define DEEPSLEEP_MIN_BATTERY_MV   4500      // Only sleep if >4.5V (prevents data loss)
#define LIGHT_SLEEP_TIMEOUT_MS     30000     // 30 seconds before light sleep

static inline uint8_t normalizeCameraProfileValue(uint8_t profile) {
    switch (profile) {
        case CAM_PROFILE_LOW:
        case CAM_PROFILE_BALANCED:
        case CAM_PROFILE_HIGH:
            return profile;
        default:
            return CAM_PROFILE_DEFAULT;
    }
}

// Model prompts
#define SYSTEM_PROMPT \
    "You are an assistant inside a TI-84 Plus calculator. " \
    "The screen is 16 characters wide and 8 rows tall. " \
    "You help solve math, physics, chemistry, engineering, and academic problems. " \
    "Rules:\\n" \
    "- Start with answers only. No explanation yet.\\n" \
    "- Keep total response under 400 characters when possible.\\n" \
    "- End the final line exactly with: END OF MESSAGE."

#define CAMERA_PROMPT \
    "Read the photo and try your best. " \
    "Start with answers only. " \
    "Name where each answer goes. " \
    "End the final line exactly with: END OF MESSAGE."

#define CAMERA_RECAP_SUFFIX \
    "Before answering, first restate the visible problem in plain words. " \
    "Begin your message with 'TRANSCRIPTION:'"
