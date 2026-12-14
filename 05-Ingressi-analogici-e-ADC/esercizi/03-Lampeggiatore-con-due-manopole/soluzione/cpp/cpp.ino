#include <Arduino.h>

// P1 regola la frequenza (1..10 Hz), P2 il duty cycle (10..90 %).
const int FREQ_PIN = 34;
const int DUTY_PIN = 35;
const int LED_PIN = 18;
const unsigned long SAMPLE_MS = 20;
const unsigned long REPORT_MS = 500;

unsigned long lastSample;
unsigned long lastReport;
unsigned long phaseStart;
long periodMs = 1000;
long onMs = 500;
long frequencyDhz = 10;           // Frequenza in decimi di hertz.
long dutyPercent = 50;
bool ledOn = false;

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);
  Serial.println("frequenza_Hz,duty_%,acceso_ms,spento_ms");
  lastSample = millis();
  lastReport = lastSample;
  phaseStart = lastSample;
}

void loop() {
  const unsigned long now = millis();
  if (now - lastSample >= SAMPLE_MS) {
    lastSample = now;
    frequencyDhz = 10 + (long)analogRead(FREQ_PIN) * 90 / 4095;   // 1,0..10,0 Hz
    dutyPercent = 10 + (long)analogRead(DUTY_PIN) * 80 / 4095;    // 10..90 %
    periodMs = 10000L / frequencyDhz;                              // 1000 / f
    onMs = periodMs * dutyPercent / 100;
  }
  // Due fasi: acceso per onMs, spento per il resto del periodo.
  const long phaseMs = ledOn ? onMs : periodMs - onMs;
  if (now - phaseStart >= (unsigned long)phaseMs) {
    phaseStart = now;
    ledOn = !ledOn;
    digitalWrite(LED_PIN, ledOn ? HIGH : LOW);
  }
  if (now - lastReport >= REPORT_MS) {
    lastReport = now;
    Serial.print(frequencyDhz / 10);
    Serial.print('.');
    Serial.print(frequencyDhz % 10);
    Serial.print(',');
    Serial.print(dutyPercent);
    Serial.print(',');
    Serial.print(onMs);
    Serial.print(',');
    Serial.println(periodMs - onMs);
  }
  delay(1);
}
