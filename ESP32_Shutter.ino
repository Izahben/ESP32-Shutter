#include <BleKeyboard.h>

BleKeyboard bleKeyboard("ESP32 Shutter", "ESP32", 100);

#define BUTTON_PIN 0
#define LED_PIN 2

bool lastButtonState = HIGH;

void setup() {
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(LED_PIN, OUTPUT);

  bleKeyboard.begin();
}

void loop() {
  // ===== CONNECTION STATUS LED =====
  if (bleKeyboard.isConnected()) {
    digitalWrite(LED_PIN, HIGH); // solid ON
  } else {
    // blink when not connected
    digitalWrite(LED_PIN, HIGH);
    delay(200);
    digitalWrite(LED_PIN, LOW);
    delay(200);
    return; // skip rest if not connected
  }

  // ===== BUTTON LOGIC =====
  bool currentButtonState = digitalRead(BUTTON_PIN);

  // detect press (HIGH → LOW)
  if (lastButtonState == HIGH && currentButtonState == LOW) {
    // send volume up
    bleKeyboard.write(KEY_MEDIA_VOLUME_UP);
  }

  lastButtonState = currentButtonState;

  delay(10); // small debounce
}
