#include <Arduino.h>

// La manopola regola la luminosità del LED con il PWM.
const int POT_PIN = 34;             // GPIO 34, canale dell'ADC1.
const int LED_PIN = 18;             // GPIO 18, uscita PWM.
const uint32_t PWM_FREQ_HZ = 5000;  // 5 kHz: nessuno sfarfallio visibile.
const uint8_t PWM_BITS = 8;         // Duty cycle da 0 a 255.
const int DUTY_MAX = 255;
const unsigned long SAMPLE_MS = 100;

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);         // Codici da 0 a 4095.
  if (!ledcAttach(LED_PIN, PWM_FREQ_HZ, PWM_BITS)) {  // API Arduino-ESP32 3.x.
    Serial.println("ERR PWM");
    while (true) {
      delay(1000);                  // Senza PWM il programma si ferma qui.
    }
  }
  Serial.println("codice,duty,percentuale");
}

void loop() {
  const int code = analogRead(POT_PIN);
  const int duty = (long)code * DUTY_MAX / 4095;   // Da 0..4095 a 0..255.
  ledcWrite(LED_PIN, duty);
  Serial.print(code);
  Serial.print(',');
  Serial.print(duty);
  Serial.print(',');
  Serial.println(duty * 100 / DUTY_MAX);
  delay(SAMPLE_MS);                 // Il PWM continua anche durante l'attesa.
}
