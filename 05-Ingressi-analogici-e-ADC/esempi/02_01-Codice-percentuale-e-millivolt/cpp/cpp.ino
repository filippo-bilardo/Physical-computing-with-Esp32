#include <Arduino.h>

// Lo stesso campione espresso come codice, percentuale e tensione.
const int POT_PIN = 34;
const unsigned long REPORT_MS = 500;
unsigned long lastReport;

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);
  Serial.println("codice,percentuale,mV_ideali,mV_calibrati");
  lastReport = millis();
}

void loop() {
  const unsigned long now = millis();
  if (now - lastReport >= REPORT_MS) {
    lastReport = now;
    const int code = analogRead(POT_PIN);
    const long percent = (long)code * 100 / 4095;      // Percentuale della scala.
    const long idealMv = (long)code * 3300 / 4095;     // Ipotesi: 4095 = 3300 mV.
    const uint32_t calibratedMv = analogReadMilliVolts(POT_PIN);  // Seconda conversione.
    Serial.print(code);
    Serial.print(',');
    Serial.print(percent);
    Serial.print(',');
    Serial.print(idealMv);
    Serial.print(',');
    Serial.println(calibratedMv);
  }
  delay(1);
}
