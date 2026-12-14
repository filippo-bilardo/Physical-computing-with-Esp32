#include <Arduino.h>

// Media mobile e filtro esponenziale applicati agli stessi campioni.
const int POT_PIN = 34;
const unsigned long SAMPLE_MS = 20;
const int N = 8;                 // Campioni della media mobile.
const int SHIFT = 3;             // Filtro esponenziale con alfa = 1/8.
const bool TEST_NOISE = false;   // true: aggiunge rumore di prova (utile in Wokwi).
const int NOISE = 40;            // Ampiezza massima del rumore di prova.

unsigned long lastSample;
int window[N];                   // Ultimi N campioni (buffer circolare).
int slot = 0;                    // Posizione del campione piu' vecchio.
long sum = 0;                    // Somma dei campioni nel buffer.
long acc = 0;                    // Filtro esponenziale moltiplicato per 8.
bool started = false;
uint32_t seed = 12345;

int testNoise() {
  seed = seed * 1103515245UL + 12345UL;   // Generatore pseudocasuale semplice.
  return (int)((seed >> 16) % (2 * NOISE + 1)) - NOISE;
}

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);
  lastSample = millis();
}

void loop() {
  const unsigned long now = millis();
  if (now - lastSample >= SAMPLE_MS) {
    lastSample = now;
    int raw = analogRead(POT_PIN);
    if (TEST_NOISE) {
      const int noisy = raw + testNoise();  // Una sola chiamata: constrain e' una macro.
      raw = constrain(noisy, 0, 4095);
    }
    if (!started) {               // Il primo campione riempie i filtri.
      for (int i = 0; i < N; i++) {
        window[i] = raw;
      }
      sum = (long)raw * N;
      acc = (long)raw << SHIFT;
      started = true;
    }
    sum += raw - window[slot];    // Entra il nuovo, esce il piu' vecchio.
    window[slot] = raw;
    slot = (slot + 1) % N;
    acc += raw - (acc >> SHIFT);  // y = y + (x - y) / 8, con soli interi.

    Serial.print("grezzo:");
    Serial.print(raw);
    Serial.print(",media_mobile:");
    Serial.print(sum / N);
    Serial.print(",esponenziale:");
    Serial.println(acc >> SHIFT);
  }
  delay(1);
}
