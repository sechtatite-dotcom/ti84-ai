#pragma once

#include <Arduino.h>
#include "config.h"

namespace BatteryManager {

namespace {

unsigned long lastActivityTime = 0;
unsigned long lastLightSleepTime = 0;
bool inLightSleep = false;
bool deepsleepEnabled = DEFAULT_DEEPSLEEP_ENABLED;

}  // namespace

void init() {
    lastActivityTime = millis();
    lastLightSleepTime = millis();
    Serial.println("Battery manager initialized");
}

void recordActivity() {
    lastActivityTime = millis();
    if (inLightSleep) {
        inLightSleep = false;
        Serial.println("Waking from light sleep");
    }
}

void setDeepsleepEnabled(bool enabled) {
    deepsleepEnabled = enabled;
    Serial.printf("Deep sleep: %s\n", enabled ? "ENABLED" : "DISABLED");
}

bool isDeepsleepEnabled() {
    return deepsleepEnabled && ENABLE_DEEPSLEEP;
}

uint32_t getBatteryVoltage() {
    // Read ADC pin for battery voltage
    // ESP32S3 has internal reference - adjust based on your voltage divider circuit
    int rawADC = analogRead(A13);  // Pin D9 on XIAO ESP32S3
    uint32_t batteryMV = (rawADC * 3300) / 4095;  // Convert to mV
    return batteryMV;
}

void handleIdleTimeout() {
    if (!isDeepsleepEnabled()) {
        return;
    }

    unsigned long now = millis();
    unsigned long idleTime = now - lastActivityTime;

    // First enter light sleep
    if (!inLightSleep && idleTime >= LIGHT_SLEEP_TIMEOUT_MS) {
        inLightSleep = true;
        Serial.printf("[%.1fs] Entering light sleep\n", now / 1000.0f);
        // Light sleep: CPU low frequency, WiFi on, can wake on GPIO
        esp_light_sleep_start();
        lastLightSleepTime = millis();
        return;
    }

    // Then deep sleep if timeout extended
    if (idleTime >= DEEPSLEEP_TIMEOUT_MS) {
        uint32_t batteryMV = getBatteryVoltage();
        Serial.printf("[%.1fs] Battery: %u mV\n", now / 1000.0f, batteryMV);

        if (batteryMV >= DEEPSLEEP_MIN_BATTERY_MV) {
            Serial.printf("[%.1fs] Deep sleep triggered (idle %lu ms)\n", now / 1000.0f, idleTime);
            
            // Prepare for deep sleep
            WiFi.disconnect(true);  // Turn off WiFi, keep in memory
            delay(100);
            
            // Deep sleep: RTC keeps running, everything else off
            esp_deep_sleep(DEEPSLEEP_TIMEOUT_MS * 1000);  // Sleep for DEEPSLEEP_TIMEOUT_MS microseconds
            // Code after this won't execute until wake
        } else {
            Serial.printf("[%.1fs] Battery low (%u mV), skipping deep sleep\n", now / 1000.0f, batteryMV);
        }
    }
}

void logStatus() {
    unsigned long now = millis();
    uint32_t batteryMV = getBatteryVoltage();
    unsigned long idleTime = now - lastActivityTime;
    
    Serial.printf("[%.1fs] Battery:%u mV | Idle:%lu ms | DeepSleep:%s | Light:%d\n",
                  now / 1000.0f,
                  batteryMV,
                  idleTime,
                  isDeepsleepEnabled() ? "ON" : "OFF",
                  inLightSleep ? 1 : 0);
}

}  // namespace BatteryManager
