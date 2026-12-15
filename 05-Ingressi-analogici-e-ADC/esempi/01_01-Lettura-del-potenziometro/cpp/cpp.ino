#include <Arduino.h>

// Lettura del potenziometro: un codice ADC ogni 200 ms.
const int POT_PIN = 34;             // GPIO 34, canale dell'ADC1.
const unsigned long SAMPLE_MS = 200;
const int ADC_RESOLUTION = 12;      // Risoluzione ADC: 12 bit (0-4095).

void setup() {
  Serial.begin(115200);
  analogReadResolution(ADC_RESOLUTION); // Codici da 0 a 4095.
  Serial.println("codice");
}

void loop() {
  const int code = analogRead(POT_PIN);
  Serial.println(code);
  delay(SAMPLE_MS);                 // Attende il campione successivo.
}
