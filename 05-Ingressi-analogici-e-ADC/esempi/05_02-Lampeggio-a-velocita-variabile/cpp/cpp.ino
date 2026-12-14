#include <Arduino.h>

// La manopola regola la frequenza di lampeggio da 0,50 a 10,00 Hz.
const int POT_PIN = 34;
const int LED_PIN = 18;
const long F_MIN_CHZ = 50;        // 0,50 Hz, in centesimi di hertz.
const long F_MAX_CHZ = 1000;      // 10,00 Hz.
const unsigned long SAMPLE_MS = 20;
const unsigned long REPORT_MS = 500;

unsigned long lastSample;
unsigned long lastToggle;
unsigned long lastReport;
int code = 0;
long frequencyChz = F_MIN_CHZ;
long halfPeriodMs = 1000;         // Tempo acceso e tempo spento.
bool ledOn = false;

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);
  Serial.println("codice,frequenza_Hz,semiperiodo_ms");
  lastSample = millis();
  lastToggle = lastSample;
  lastReport = lastSample;
}

void loop() {
  const unsigned long now = millis();
  if (now - lastSample >= SAMPLE_MS) {            // 1. Leggi la manopola.
    lastSample = now;
    code = analogRead(POT_PIN);
    frequencyChz = F_MIN_CHZ + (long)code * (F_MAX_CHZ - F_MIN_CHZ) / 4095;
    halfPeriodMs = 50000L / frequencyChz;         // 1000 ms / (2 f), con f in cHz.
  }
  if (now - lastToggle >= (unsigned long)halfPeriodMs) {  // 2. Commuta il LED.
    lastToggle = now;
    ledOn = !ledOn;
    digitalWrite(LED_PIN, ledOn ? HIGH : LOW);
  }
  if (now - lastReport >= REPORT_MS) {            // 3. Stampa il riepilogo.
    lastReport = now;
    Serial.print(code);
    Serial.print(',');
    Serial.print(frequencyChz / 100);
    Serial.print('.');
    if (frequencyChz % 100 < 10) {
      Serial.print('0');
    }
    Serial.print(frequencyChz % 100);
    Serial.print(',');
    Serial.println(halfPeriodMs);
  }
  delay(1);
}
