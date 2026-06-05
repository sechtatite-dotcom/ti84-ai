#pragma once

#include <Arduino.h>
#include <ArduinoJson.h>
#include <HTTPClient.h>
#include <WiFiClientSecure.h>

#include "config.h"
#include "wifi_manager.h"

namespace Gemini {

namespace {

constexpr uint16_t kMaxOutputTokens = 512;
constexpr float kRequestTemperature = 0.3f;
constexpr unsigned long kWifiReconnectDelayMs = 250;
constexpr unsigned long kTransportRetryDelayMs = 300;
constexpr unsigned long kWifiReconnectTimeoutMs = 10000;
constexpr uint16_t kHttpConnectTimeoutMs = 15000;
constexpr uint32_t kHttpRequestTimeoutMs = 60000;

String conversationHistory = "";

bool ensureGeminiHostResolves() {
    IPAddress resolved;
    if (WiFi.hostByName(GEMINI_HOST, resolved)) {
        Serial.printf("DNS OK: %s -> %s\\n", GEMINI_HOST, resolved.toString().c_str());
        return true;
    }
    return false;
}

String buildRequestBody(const String &userMessage, bool isVision, const String &imageBase64) {
    DynamicJsonDocument doc(2048);
    JsonArray contents = doc.createNestedArray("contents");
    JsonObject userContent = contents.createNestedObject();
    userContent["role"] = "user";
    JsonArray userParts = userContent.createNestedArray("parts");
    
    if (isVision) {
        JsonObject textPart = userParts.createNestedObject();
        textPart["text"] = CAMERA_PROMPT;
        JsonObject imagePart = userParts.createNestedObject();
        imagePart["inlineData"]["mimeType"] = "image/jpeg";
        imagePart["inlineData"]["data"] = imageBase64;
    } else {
        JsonObject textPart = userParts.createNestedObject();
        textPart["text"] = SYSTEM_PROMPT + "\\n\\nUser: " + userMessage;
    }
    
    JsonObject generationConfig = doc.createNestedObject("generationConfig");
    generationConfig["temperature"] = kRequestTemperature;
    generationConfig["maxOutputTokens"] = kMaxOutputTokens;

    String body;
    serializeJson(doc, body);
    return body;
}

String extractOutputText(const String &rawResponse) {
    DynamicJsonDocument doc(rawResponse.length() + 4096);
    if (deserializeJson(doc, rawResponse)) {
        return "Error: malformed response";
    }

    JsonArray candidates = doc["candidates"].as<JsonArray>();
    if (candidates.isNull() || candidates.size() == 0) {
        return "Error: no content";
    }

    String result = "";
    for (JsonObject part : candidates[0]["content"]["parts"].as<JsonArray>()) {
        const char *text = part["text"] | "";
        if (text[0] != '\\0') {
            result += text;
        }
    }
    return result.length() > 0 ? result : String("Error: empty response");
}

String makeRequest(const String &body, const String &apiKey) {
    WiFiClientSecure client;
    client.setInsecure();

    HTTPClient http;
    String url = "https://" + String(GEMINI_HOST) + String(GEMINI_PATH) + "?key=" + apiKey;
    
    if (!http.begin(client, url)) {
        return "Connection failed";
    }

    http.setConnectTimeout(kHttpConnectTimeoutMs);
    http.setTimeout(kHttpRequestTimeoutMs);
    http.addHeader("Content-Type", "application/json");

    int httpCode = http.POST(body);
    String response = (httpCode == 200) ? http.getString() : http.errorToString(httpCode);
    http.end();

    Serial.printf("Gemini API: %d\\n", httpCode);
    return (httpCode == 200) ? extractOutputText(response) : ("API error: " + response);
}

}  // namespace

void clearConversation() {
    conversationHistory = "";
    Serial.println("Conversation cleared");
}

String chat(const String &userMessage, const String &imageBase64 = "", bool updateHistory = false) {
    if (!WifiManager::isConnected()) {
        return "Error: WiFi not connected";
    }

    const String apiKey = WifiManager::getAPIKey();
    if (apiKey.length() == 0) {
        return "Error: No API key";
    }

    if (!ensureGeminiHostResolves()) {
        return "DNS ERROR";
    }

    bool isVision = imageBase64.length() > 0;
    const String body = buildRequestBody(userMessage, isVision, imageBase64);
    String response = makeRequest(body, apiKey);
    
    if (updateHistory && !isVision) {
        conversationHistory = response;
    }
    return response;
}

String ask(const String &prompt) {
    clearConversation();
    return chat(prompt, "", true);
}

String reply(const String &prompt) {
    return chat(prompt, "", true);
}

String solveImage(const String &imageBase64) {
    return chat("", imageBase64, false);
}

String conversationResponseId() {
    return conversationHistory;
}

}  // namespace Gemini
