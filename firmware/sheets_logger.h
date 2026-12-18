#ifndef SHEETS_LOGGER_H
#define SHEETS_LOGGER_H

#include <HTTPClient.h>
#include <WiFiClientSecure.h>
#include "config.h"
#include "wifi_manager.h"

bool logAttendanceToSheets(const String& uid) {
  if (!ensureWiFiConnected()) {
    return false;
  }

  WiFiClientSecure client;
  client.setInsecure(); // Allow HTTPS connection to Google Apps Script

  HTTPClient http;
  String url = String(GOOGLE_SCRIPT_URL) + "?uid=" + uid;

  for (int attempt = 1; attempt <= 3; attempt++) {
    if (DEBUG_MODE) {
      Serial.printf("[Sheets] Upload attempt %d for UID: %s\n", attempt, uid.c_str());
    }

    http.begin(client, url);
    http.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS);
    int httpCode = http.GET();
    http.end();

    if (httpCode == HTTP_CODE_OK || httpCode == HTTP_CODE_FOUND) {
      if (DEBUG_MODE) {
        Serial.printf("[Sheets] Success! HTTP code: %d\n", httpCode);
      }
      return true;
    }

    if (DEBUG_MODE) {
      Serial.printf("[Sheets] Failed with HTTP code: %d\n", httpCode);
    }
    delay(500);
  }

  return false;
}

#endif // SHEETS_LOGGER_H
