#include <Arduino.h>

// Allarme con soglia regolabile e isteresi.
const int SIGNAL_PIN = 34;        // P1: segnale da controllare.
const int SETTING_PIN = 35;       // P2: regolazione della soglia.
const int LED_PIN = 18;           // LED di allarme.
const int H = 100;                // Semibanda di isteresi, in codici (1..2047).
const unsigned long SAMPLE_MS = 20;
const unsigned long REPORT_MS = 500;

unsigned long lastSample;
unsigned long lastReport;
bool alarmOn = false;
int signalCode = 0;
int threshold = 0;

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);
  Serial.println("segnale,soglia,bassa,alta,allarme");
  lastSample = millis();
  lastReport = lastSample;
}

void loop() {
  const unsigned long now = millis();
  if (now - lastSample >= SAMPLE_MS) {
    lastSample = now;
    signalCode = analogRead(SIGNAL_PIN);
    const int setting = analogRead(SETTING_PIN);
    // Centro fra H e 4095 - H: i due limiti restano sempre nella scala.
    threshold = H + (long)setting * (4095 - 2 * H) / 4095;
    if (!alarmOn && signalCode >= threshold + H) {
      alarmOn = true;
    } else if (alarmOn && signalCode <= threshold - H) {
      alarmOn = false;
    }
    digitalWrite(LED_PIN, alarmOn ? HIGH : LOW);
  }
  if (now - lastReport >= REPORT_MS) {
    lastReport = now;
    Serial.print(signalCode);
    Serial.print(',');
    Serial.print(threshold);
    Serial.print(',');
    Serial.print(threshold - H);
    Serial.print(',');
    Serial.print(threshold + H);
    Serial.print(',');
    Serial.println(alarmOn ? 1 : 0);
  }
  delay(1);
}
