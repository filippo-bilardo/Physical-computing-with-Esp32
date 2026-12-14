#include <Arduino.h>

// Allarme a tre stati: NORMALE, PREALLARME, ALLARME.
const int POT_PIN = 34;                 // Simula un sensore di livello.
const int GREEN_PIN = 19;
const int RED_PIN = 18;
const int PRE_ON = 2500, PRE_OFF = 2400;      // Isteresi del preallarme.
const int ALARM_ON = 3500, ALARM_OFF = 3400;  // Isteresi dell'allarme.
const unsigned long CONFIRM_MS = 1000;        // Permanenza per confermare l'allarme.
const unsigned long BLINK_MS = 250;           // Lampeggio del rosso in preallarme.
const unsigned long SAMPLE_MS = 20;

enum State { NORMAL, PRE_ALARM, ALARM };
State state = NORMAL;
unsigned long lastSample;
unsigned long lastBlink;
unsigned long aboveSince;      // Inizio della permanenza sopra ALARM_ON.
bool above = false;
bool redBlink = false;

const char* stateName(State s) {
  if (s == NORMAL) return "NORMALE";
  if (s == PRE_ALARM) return "PREALLARME";
  return "ALLARME";
}

void changeState(State next, int code, unsigned long now) {
  state = next;
  Serial.print(now);
  Serial.print(',');
  Serial.print(code);
  Serial.print(',');
  Serial.println(stateName(state));
}

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);
  pinMode(GREEN_PIN, OUTPUT);
  pinMode(RED_PIN, OUTPUT);
  Serial.println("tempo_ms,codice,stato");
  lastSample = millis();
  lastBlink = lastSample;
}

void loop() {
  const unsigned long now = millis();
  if (now - lastSample >= SAMPLE_MS) {
    lastSample = now;
    const int code = analogRead(POT_PIN);
    if (code >= ALARM_ON) {                   // Misura da quanto tempo e' alto.
      if (!above) {
        above = true;
        aboveSince = now;
      }
    } else {
      above = false;
    }
    switch (state) {
      case NORMAL:
        if (code >= PRE_ON) changeState(PRE_ALARM, code, now);
        break;
      case PRE_ALARM:
        if (above && now - aboveSince >= CONFIRM_MS) changeState(ALARM, code, now);
        else if (code <= PRE_OFF) changeState(NORMAL, code, now);
        break;
      case ALARM:
        if (code <= ALARM_OFF) changeState(PRE_ALARM, code, now);
        break;
    }
  }
  if (now - lastBlink >= BLINK_MS) {
    lastBlink = now;
    redBlink = !redBlink;
  }
  digitalWrite(GREEN_PIN, state == NORMAL ? HIGH : LOW);
  digitalWrite(RED_PIN, state == ALARM || (state == PRE_ALARM && redBlink) ? HIGH : LOW);
  delay(1);
}
