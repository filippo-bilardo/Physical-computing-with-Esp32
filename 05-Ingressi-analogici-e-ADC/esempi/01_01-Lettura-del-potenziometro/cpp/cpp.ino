#include <Arduino.h>

// Lettura del potenziometro: un codice ADC ogni 200 ms.
const int POT_PIN = 34;               // GPIO 34, canale dell'ADC1.
const unsigned long SAMPLE_MS = 200;
unsigned long lastSample;

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);           // Codici da 0 a 4095.
  Serial.println("codice");
  lastSample = millis();
}

void loop() {
  const unsigned long now = millis();
  if (now - lastSample >= SAMPLE_MS) {
    lastSample = now;
    const int code = analogRead(POT_PIN);
    Serial.println(code);
  }
  delay(1);
}
