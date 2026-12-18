#ifndef FEEDBACK_H
#define FEEDBACK_H

#include <Arduino.h>
#include "config.h"

void initFeedback() {
  pinMode(STATUS_LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(STATUS_LED_PIN, LOW);
}

void beepSuccess() {
  for (int i = 0; i < 2; i++) {
    digitalWrite(STATUS_LED_PIN, HIGH);
    tone(BUZZER_PIN, 2000, 100);
    delay(120);
    digitalWrite(STATUS_LED_PIN, LOW);
    delay(80);
  }
}

void beepError() {
  digitalWrite(STATUS_LED_PIN, HIGH);
  tone(BUZZER_PIN, 400, 400);
  delay(420);
  digitalWrite(STATUS_LED_PIN, LOW);
}

#endif // FEEDBACK_H
