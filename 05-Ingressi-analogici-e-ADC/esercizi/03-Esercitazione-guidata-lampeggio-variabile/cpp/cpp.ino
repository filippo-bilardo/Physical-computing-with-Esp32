#include <Arduino.h>

// Esercitazione guidata: il potenziometro regola la velocita' di lampeggio.
const int ADC_PIN = 34;                 // ADC1 sull'ESP32 classico.
const int LED_PIN = 18;
const unsigned long SAMPLE_MS = 20;     // Lettura del potenziometro.
const unsigned long REPORT_MS = 500;    // Riepilogo sul monitor seriale.
const long SLOW_MS = 1000;              // Semiperiodo con manopola al minimo.
const long FAST_MS = 50;                // Semiperiodo con manopola al massimo.

unsigned long lastSample;
unsigned long lastToggle;
unsigned long lastReport;
long halfPeriod = SLOW_MS;  // Tempo acceso (e tempo spento) in ms.
int raw = 0;
bool ledOn = false;

long halfPeriodFromCode(int code) {
  // Codice 0 -> SLOW_MS, codice 4095 -> FAST_MS, con andamento lineare.
  return SLOW_MS - (long)code * (SLOW_MS - FAST_MS) / 4095;
}

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);
  analogSetPinAttenuation(ADC_PIN, ADC_11db);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);
  Serial.println("codice,semiperiodo_ms,lampeggi_al_minuto");
  lastSample = millis();
  lastToggle = lastSample;
  lastReport = lastSample;
}

void loop() {
  const unsigned long now = millis();

  if (now - lastSample >= SAMPLE_MS) {          // 1. Leggi la manopola.
    lastSample = now;
    raw = analogRead(ADC_PIN);
    halfPeriod = halfPeriodFromCode(raw);
  }

  if (now - lastToggle >= (unsigned long)halfPeriod) {  // 2. Commuta il LED.
    lastToggle = now;
    ledOn = !ledOn;
    digitalWrite(LED_PIN, ledOn ? HIGH : LOW);
  }

  if (now - lastReport >= REPORT_MS) {          // 3. Stampa il riepilogo.
    lastReport = now;
    Serial.print(raw);
    Serial.print(',');
    Serial.print(halfPeriod);
    Serial.print(',');
    Serial.println(60000L / (2 * halfPeriod));
  }
  delay(1);
}
