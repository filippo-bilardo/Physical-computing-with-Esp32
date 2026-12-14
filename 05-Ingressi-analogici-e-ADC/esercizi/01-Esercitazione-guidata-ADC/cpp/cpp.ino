#include <Arduino.h>

// Esercitazione guidata ADC: statistica di blocco, tensione calibrata e barra.
const int ADC_PIN = 34;               // ADC1 sull'ESP32 classico.
const int SAMPLES = 16;               // Campioni per blocco.
const unsigned long SAMPLE_MS = 10;   // Un campione ogni 10 ms nominali.
const int FULL_SCALE = 4095;          // Codice massimo a 12 bit.
const int BAR_WIDTH = 20;             // Caratteri della barra.

unsigned long lastSample;
long total = 0;
int count = 0;
int minimum;
int maximum;

void printBar(int code) {
  const int filled = (long)code * BAR_WIDTH / FULL_SCALE;
  Serial.print('[');
  for (int i = 0; i < BAR_WIDTH; i++) {
    Serial.print(i < filled ? '#' : '.');
  }
  Serial.println(']');
}

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);
  analogSetPinAttenuation(ADC_PIN, ADC_11db);
  Serial.println("media,minimo,massimo,escursione,percentuale,mV,barra");
  lastSample = millis();
}

void loop() {
  const unsigned long now = millis();
  if (now - lastSample >= SAMPLE_MS) {
    lastSample = now;
    const int raw = analogRead(ADC_PIN);
    if (count == 0) {
      minimum = raw;
      maximum = raw;
    }
    if (raw < minimum) minimum = raw;
    if (raw > maximum) maximum = raw;
    total += raw;
    count++;

    if (count == SAMPLES) {
      const int average = total / SAMPLES;
      const int spread = maximum - minimum;
      const int percent = (long)average * 100 / FULL_SCALE;
      // Conversione aggiuntiva e separata: usa la calibrazione della piattaforma.
      const uint32_t millivolts = analogReadMilliVolts(ADC_PIN);

      Serial.print(average);
      Serial.print(',');
      Serial.print(minimum);
      Serial.print(',');
      Serial.print(maximum);
      Serial.print(',');
      Serial.print(spread);
      Serial.print(',');
      Serial.print(percent);
      Serial.print(',');
      Serial.print(millivolts);
      Serial.print(',');
      printBar(average);

      total = 0;
      count = 0;  // Il blocco successivo riparte da zero campioni.
    }
  }
  delay(1);
}
