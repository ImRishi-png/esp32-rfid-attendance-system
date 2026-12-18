#ifndef WIFI_MANAGER_H
#define WIFI_MANAGER_H

#include <WiFi.h>
#include "config.h"

bool connectWiFi() {
  if (WiFi.status() == WL_CONNECTED) {
    return true;
  }

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  if (DEBUG_MODE) {
    Serial.print("[WiFi] Connecting to ");
    Serial.println(WIFI_SSID);
  }

  unsigned long startAttempt = millis();
  while (WiFi.status() != WL_CONNECTED && (millis() - startAttempt) < WIFI_TIMEOUT_MS) {
    delay(250);
    if (DEBUG_MODE) {
      Serial.print(".");
    }
  }

  if (WiFi.status() == WL_CONNECTED) {
    if (DEBUG_MODE) {
      Serial.println("\n[WiFi] Connected! IP: " + WiFi.localIP().toString());
    }
    return true;
  }

  if (DEBUG_MODE) {
    Serial.println("\n[WiFi] Connection timeout.");
  }
  return false;
}

bool ensureWiFiConnected() {
  if (WiFi.status() == WL_CONNECTED) {
    return true;
  }
  if (DEBUG_MODE) {
    Serial.println("[WiFi] Disconnected — attempting reconnect...");
  }
  return connectWiFi();
}

#endif // WIFI_MANAGER_H
