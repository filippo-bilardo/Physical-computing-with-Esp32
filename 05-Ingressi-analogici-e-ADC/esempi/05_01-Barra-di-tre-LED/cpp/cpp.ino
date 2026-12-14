#include <Arduino.h>

// Il potenziometro accende uno, due o tre LED.
const int POT_PIN = 34;
const int LED_COUNT = 3;
const int LED_PINS[LED_COUNT] = {18, 19, 21};          // Verde, giallo, rosso.
const int THRESHOLDS[LED_COUNT] = {1024, 2048, 3072};  // Ingresso nei livelli 1, 2, 3.
const int H = 40;                                      // Isteresi su ogni soglia (1..511).
const unsigned long SAMPLE_MS = 20;

unsigned long lastSample;
int level = 0;            // LED accesi, da 0 a 3.
int printedLevel = -1;    // Forza la prima stampa.

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);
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
    const int code = analogRead(POT_PIN);
    // while e non if: una rotazione rapida puo' superare piu' soglie.
    while (level < LED_COUNT && code >= THRESHOLDS[level] + H) {
      level++;
    }
    while (level > 0 && code <= THRESHOLDS[level - 1] - H) {
      level--;
    }
    for (int i = 0; i < LED_COUNT; i++) {
      digitalWrite(LED_PINS[i], i < level ? HIGH : LOW);
    }
    if (level != printedLevel) {   // Stampa solo i cambi di livello.
      Serial.print(code);
      Serial.print(',');
      Serial.println(level);
      printedLevel = level;
    }
  }
  delay(1);
}
