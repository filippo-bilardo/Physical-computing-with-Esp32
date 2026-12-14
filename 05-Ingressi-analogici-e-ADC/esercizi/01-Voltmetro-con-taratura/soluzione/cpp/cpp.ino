#include <Arduino.h>

// Voltmetro didattico: media di 16 campioni e taratura a due punti.
const int POT_PIN = 34;
const unsigned long SAMPLE_MS = 10;
const int SAMPLES = 16;
// Punti di taratura: sostituisci con le TUE misure (codice medio, mV del multimetro).
const long C1 = 560,  MV1 = 500;
const long C2 = 2420, MV2 = 2000;

unsigned long lastSample;
long total = 0;
int count = 0;

long calibratedMv(long code) {
  return MV1 + (code - C1) * (MV2 - MV1) / (C2 - C1);
}

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);
  Serial.println("codice_medio,mV_taratura,mV_piattaforma,zona");
  lastSample = millis();
}

void loop() {
  const unsigned long now = millis();
  if (now - lastSample >= SAMPLE_MS) {
    lastSample = now;
    total += analogRead(POT_PIN);
    count++;
    if (count == SAMPLES) {
      const long average = total / SAMPLES;
      total = 0;
      count = 0;
      Serial.print(average);
      Serial.print(',');
      Serial.print(calibratedMv(average));
      Serial.print(',');
      Serial.print(analogReadMilliVolts(POT_PIN));
      Serial.print(',');
      // La retta e' verificata solo fra i due punti di taratura.
      Serial.println(average >= C1 && average <= C2 ? "tarata" : "fuori");
    }
  }
  delay(1);
}
