#include <Arduino.h>

// Esercitazione guidata: il potenziometro accende uno, due o tre LED.
const int ADC_PIN = 34;                        // ADC1 sull'ESP32 classico.
const int LED_COUNT = 3;
const int LED_PINS[LED_COUNT] = {18, 19, 21};  // Livello 1, 2 e 3.
const int THRESHOLDS[LED_COUNT] = {1024, 2048, 3072};
const bool USE_HYSTERESIS = true;              // false: confronto con soglie semplici.
const int H = 50;                              // Semibanda: usare valori da 1 a 511.
const unsigned long SAMPLE_MS = 20;

unsigned long lastSample;
int level = 0;           // Numero di LED accesi, da 0 a 3.
int previousLevel = -1;  // Forza la stampa del primo livello.

int levelWithoutHysteresis(int code) {
  int result = 0;
  while (result < LED_COUNT && code >= THRESHOLDS[result]) {
    result++;
  }
  return result;
}

void updateLevelWithHysteresis(int code) {
  // Sale o scende anche di piu' livelli in una sola lettura.
  while (level < LED_COUNT && code >= THRESHOLDS[level] + H) {
    level++;
  }
  while (level > 0 && code <= THRESHOLDS[level - 1] - H) {
    level--;
  }
}

void showLevel() {
  for (int i = 0; i < LED_COUNT; i++) {
    digitalWrite(LED_PINS[i], i < level ? HIGH : LOW);
  }
}

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);
  analogSetPinAttenuation(ADC_PIN, ADC_11db);
  for (int i = 0; i < LED_COUNT; i++) {
    pinMode(LED_PINS[i], OUTPUT);
    digitalWrite(LED_PINS[i], LOW);
  }
  Serial.println("codice,livello");
  lastSample = millis();
}

void loop() {
  const unsigned long now = millis();
  if (now - lastSample >= SAMPLE_MS) {
    lastSample = now;
    const int raw = analogRead(ADC_PIN);
    if (USE_HYSTERESIS) {
      updateLevelWithHysteresis(raw);
    } else {
      level = levelWithoutHysteresis(raw);
    }
    showLevel();

    if (level != previousLevel) {  // Stampa solo i cambi di livello.
      Serial.print(raw);
      Serial.print(',');
      Serial.println(level);
      previousLevel = level;
    }
  }
  delay(1);
}
