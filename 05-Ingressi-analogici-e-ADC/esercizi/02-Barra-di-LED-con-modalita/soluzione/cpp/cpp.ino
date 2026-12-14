#include <Arduino.h>

// Barra di quattro LED con modalita' "barra" o "punto" scelta dal pulsante.
const int POT_PIN = 34;
const int BUTTON_PIN = 23;                // Pulsante verso GND, pull-up interno.
const int LED_COUNT = 4;
const int LED_PINS[LED_COUNT] = {18, 19, 21, 22};
const int THRESHOLDS[LED_COUNT] = {819, 1638, 2457, 3276};
const int H = 40;                         // Isteresi su ogni soglia.
const unsigned long SAMPLE_MS = 20;
const unsigned long DEBOUNCE_MS = 30;

unsigned long lastSample;
unsigned long lastButtonChange;
int level = 0;
bool dotMode = false;                     // false = barra, true = punto.
int stableButton = HIGH;
int lastButtonReading = HIGH;

void showLevel() {
  for (int i = 0; i < LED_COUNT; i++) {
    const bool on = dotMode ? (i == level - 1) : (i < level);
    digitalWrite(LED_PINS[i], on ? HIGH : LOW);
  }
}

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  for (int i = 0; i < LED_COUNT; i++) {
    pinMode(LED_PINS[i], OUTPUT);
    digitalWrite(LED_PINS[i], LOW);
  }
  Serial.println("evento,codice,livello,modalita");
  lastSample = millis();
  lastButtonChange = lastSample;
}

void loop() {
  const unsigned long now = millis();

  // Pulsante: debounce e fronte di pressione (HIGH -> LOW).
  const int reading = digitalRead(BUTTON_PIN);
  if (reading != lastButtonReading) {
    lastButtonReading = reading;
    lastButtonChange = now;
  }
  if (now - lastButtonChange >= DEBOUNCE_MS && reading != stableButton) {
    stableButton = reading;
    if (stableButton == LOW) {
      dotMode = !dotMode;
      showLevel();
      Serial.print("modalita,-,");
      Serial.print(level);
      Serial.println(dotMode ? ",punto" : ",barra");
    }
  }

  if (now - lastSample >= SAMPLE_MS) {
    lastSample = now;
    const int code = analogRead(POT_PIN);
    const int previous = level;
    while (level < LED_COUNT && code >= THRESHOLDS[level] + H) {
      level++;
    }
    while (level > 0 && code <= THRESHOLDS[level - 1] - H) {
      level--;
    }
    if (level != previous) {
      showLevel();
      Serial.print("livello,");
      Serial.print(code);
      Serial.print(',');
      Serial.print(level);
      Serial.println(dotMode ? ",punto" : ",barra");
    }
  }
  delay(1);
}
