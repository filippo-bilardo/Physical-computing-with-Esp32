# Sensori e attuatori per sistemi embedded con ESP32

14 dicembre 2026 · Filippo Bilardo

## Introduzione

Un sistema embedded osserva il mondo con i **sensori** e agisce su di esso con gli **attuatori**: il microcontrollore sta in mezzo, legge le grandezze fisiche, decide e comanda. In questo articolo presentiamo 21 dispositivi economici e diffusi, tutti utilizzabili con la scheda **ESP32 DevKit** e programmabili con Arduino IDE o PlatformIO.

### Le interfacce dell'ESP32

Ogni dispositivo comunica con l'ESP32 attraverso una delle interfacce seguenti. Riconoscere l'interfaccia è il primo passo per collegare correttamente un componente.

| Interfaccia | Pin tipici ESP32 | Funzioni Arduino | Esempi di dispositivi |
| --- | --- | --- | --- |
| GPIO digitale | quasi tutti | `digitalRead()`, `digitalWrite()` | PIR, pulsanti, relè, buzzer attivo |
| ADC (analogico, 12 bit) | GPIO 32–39 (ADC1) | `analogRead()` → 0–4095 | LDR, potenziometro, umidità suolo, MQ-2 |
| PWM (LEDC) | quasi tutti | `ledcAttach()`, `ledcWrite()` | LED, servo, motori DC |
| I²C | SDA = GPIO 21, SCL = GPIO 22 | libreria `Wire` | BME280, BH1750, MPU-6050, VL53L0X, OLED |
| SPI | MOSI 23, MISO 19, SCK 18, SS 5 | libreria `SPI` | RFID RC522, display TFT |
| 1-Wire / protocolli proprietari | un GPIO qualsiasi | librerie dedicate | DS18B20, DHT22, WS2812B |

### Tre regole da ricordare

1. **L'ESP32 lavora a 3,3 V e i suoi pin non tollerano 5 V.** Un segnale a 5 V (per esempio l'Echo dell'HC-SR04) va ridotto con un partitore o un level shifter.
2. **Un GPIO eroga al massimo qualche decina di mA** (consigliati ≤ 20 mA). Motori, relè e strisce LED si comandano sempre attraverso un driver, un transistor o un modulo dedicato, con alimentazione separata e **massa in comune**.
3. **Con il Wi-Fi attivo l'ADC2 (GPIO 0, 2, 4, 12–15, 25–27) non è utilizzabile.** Per le letture analogiche usa i pin dell'ADC1: GPIO 32, 33, 34, 35, 36 (VP), 39 (VN). I GPIO 34–39 sono solo ingressi e non hanno pull-up interni.

### Come leggere le schede

Ogni dispositivo è descritto da una scheda con la stessa struttura: immagine del modulo e schema di collegamento, tabella delle caratteristiche, collegamenti all'ESP32, esempio di codice minimo e un consiglio pratico (**Tip**). I numeri di GPIO negli esempi sono una scelta possibile, non un obbligo: puoi cambiarli rispettando le regole sopra.

## Sensori ambientali

Misurano temperatura, umidità, pressione e qualità dell'aria: sono la base di stazioni meteo, serre automatiche e progetti di domotica.

### DHT22 (AM2302) – temperatura e umidità

![DHT22: il modulo e lo schema di collegamento all'ESP32](immagini/01_dht22.png)

Sensore digitale combinato, economico e semplice da usare: un solo filo dati con protocollo proprietario. È lento, ma per una stazione meteo da interno basta e avanza.

| Caratteristica | Valore |
| --- | --- |
| Alimentazione | 3,3–6 V |
| Interfaccia | digitale, 1 filo (protocollo proprietario) |
| Temperatura | −40…+80 °C, ±0,5 °C |
| Umidità | 0…100 % UR, ±2–5 % |
| Frequenza di lettura | 1 lettura ogni 2 s |
| Libreria | DHT sensor library (Adafruit) |

**Collegamento:** VCC → 3V3, GND → GND, DATA → GPIO 4. Il sensore nudo richiede una resistenza di pull-up da 10 kΩ tra DATA e VCC; i moduli su basetta la includono già.

```cpp
#include <DHT.h>
DHT dht(4, DHT22);

void setup() { Serial.begin(115200); dht.begin(); }

void loop() {
  float t = dht.readTemperature();
  float h = dht.readHumidity();
  if (isnan(t) || isnan(h)) { Serial.println("Errore lettura"); }
  else { Serial.printf("T=%.1f C  UR=%.1f %%\n", t, h); }
  delay(2000);   // non leggere piu' spesso di ogni 2 s
}
```

**Tip:** controlla sempre `isnan()`: una lettura fallita restituisce NaN, e un NaN inviato a un database o a un grafico rovina le statistiche. Il DHT11 (blu) è compatibile nel codice, ma è meno preciso (±2 °C) e misura solo 0–50 °C.

### BME280 – temperatura, umidità e pressione

![BME280: il modulo e lo schema di collegamento all'ESP32](immagini/02_bme280.png)

Sensore Bosch su bus I²C (o SPI), molto più preciso e rapido del DHT22. Misurando la pressione permette anche di stimare l'altitudine.

| Caratteristica | Valore |
| --- | --- |
| Alimentazione | 3,3 V (molti moduli accettano 5 V grazie al regolatore) |
| Interfaccia | I²C, indirizzo 0x76 o 0x77 (anche SPI) |
| Temperatura | −40…+85 °C, ±1 °C |
| Umidità | 0…100 % UR, ±3 % |
| Pressione | 300–1100 hPa, ±1 hPa |
| Libreria | Adafruit BME280 |

**Collegamento:** VIN → 3V3, GND → GND, SDA → GPIO 21, SCL → GPIO 22.

```cpp
#include <Wire.h>
#include <Adafruit_BME280.h>
Adafruit_BME280 bme;

void setup() {
  Serial.begin(115200);
  if (!bme.begin(0x76)) { Serial.println("BME280 non trovato"); while (true); }
}

void loop() {
  Serial.printf("T=%.2f C  UR=%.1f %%  P=%.1f hPa\n",
    bme.readTemperature(), bme.readHumidity(), bme.readPressure() / 100.0F);
  delay(1000);
}
```

**Tip:** attenzione ai moduli venduti come “BME/BMP280”: il BMP280 non misura l'umidità. Il chip ID letto all'indirizzo 0xD0 vale 0x60 per il BME280 e 0x58 per il BMP280. Se `begin()` fallisce, prova l'altro indirizzo o lancia uno sketch *I2C scanner*.

### DS18B20 – temperatura su bus 1-Wire

![DS18B20: il modulo e lo schema di collegamento all'ESP32](immagini/03_ds18b20.png)

Sensore digitale di sola temperatura, disponibile anche in versione impermeabile con sonda in acciaio: ideale per acqua, terreno e serbatoi. Ogni sensore ha un indirizzo univoco a 64 bit, quindi se ne possono collegare molti sullo stesso filo.

| Caratteristica | Valore |
| --- | --- |
| Alimentazione | 3,0–5,5 V |
| Interfaccia | 1-Wire (più sensori sullo stesso pin) |
| Intervallo | −55…+125 °C |
| Precisione | ±0,5 °C tra −10 e +85 °C |
| Risoluzione | 9–12 bit (conversione fino a 750 ms a 12 bit) |
| Librerie | OneWire + DallasTemperature |

**Collegamento:** rosso (VDD) → 3V3, nero (GND) → GND, giallo (DATA) → GPIO 4, con pull-up da 4,7 kΩ tra DATA e 3V3.

```cpp
#include <OneWire.h>
#include <DallasTemperature.h>
OneWire bus(4);
DallasTemperature sensori(&bus);

void setup() { Serial.begin(115200); sensori.begin(); }

void loop() {
  sensori.requestTemperatures();
  Serial.printf("Sensori: %d  T0=%.2f C\n",
    sensori.getDeviceCount(), sensori.getTempCByIndex(0));
  delay(1000);
}
```

**Tip:** il valore −127 °C indica un sensore scollegato, mentre 85 °C è il valore di accensione letto prima della prima conversione. Se compaiono, controlla la resistenza di pull-up e i cavi.

### Sensore capacitivo di umidità del suolo

![Sensore capacitivo di umidità del suolo: il modulo e lo schema di collegamento all'ESP32](immagini/04_suolo.png)

Misura l'umidità del terreno come variazione di capacità. A differenza dei vecchi sensori resistivi a forchetta non ha elettrodi esposti, quindi non si corrode.

| Caratteristica | Valore |
| --- | --- |
| Alimentazione | 3,3–5,5 V |
| Interfaccia | uscita analogica (tensione più bassa = terreno più umido) |
| Uscita tipica | circa 1,2–2,5 V |
| Calibrazione | necessaria: valore “asciutto” e valore “in acqua” |

**Collegamento:** VCC → 3V3, GND → GND, AOUT → GPIO 34 (ADC1).

```cpp
const int PIN = 34;
const int SECCO = 3000, BAGNATO = 1300;   // valori misurati in calibrazione

void setup() { Serial.begin(115200); }

void loop() {
  int raw = analogRead(PIN);
  int perc = constrain(map(raw, SECCO, BAGNATO, 0, 100), 0, 100);
  Serial.printf("raw=%d  umidita'=%d %%\n", raw, perc);
  delay(1000);
}
```

**Tip:** non inserire la sonda oltre la linea bianca: l'elettronica in alto non è protetta. Alcuni esemplari della v1.2 montano componenti difformi e restituiscono valori instabili; verifica con un multimetro prima di fidarti della lettura.

### MQ-2 – gas combustibili e fumo

![MQ-2: il modulo e lo schema di collegamento all'ESP32](immagini/05_mq2.png)

Sensore a ossido metallico (SnO₂) riscaldato, sensibile a GPL, propano, metano, idrogeno e fumo. Fornisce una stima, non una misura certificata: va bene per una demo didattica, non come rilevatore di sicurezza.

| Caratteristica | Valore |
| --- | --- |
| Alimentazione | 5 V (riscaldatore, circa 150 mA) |
| Uscite | AO analogica (fino a 5 V) e DO digitale con soglia regolabile (trimmer) |
| Gas rilevati | GPL, propano, metano, H₂, fumo, alcol |
| Preriscaldamento | qualche minuto a ogni accensione; 24–48 h la prima volta |

**Collegamento:** VCC → 5V (VIN), GND → GND, AO → partitore 10 kΩ/20 kΩ → GPIO 35, DO → GPIO 27 (opzionale).

```cpp
const int PIN_AO = 35, PIN_DO = 27;

void setup() { Serial.begin(115200); pinMode(PIN_DO, INPUT); }

void loop() {
  int livello = analogRead(PIN_AO);
  bool allarme = digitalRead(PIN_DO) == LOW;   // DO attivo basso
  Serial.printf("livello=%d  allarme=%s\n", livello, allarme ? "SI" : "no");
  delay(500);
}
```

**Tip:** il riscaldatore consuma troppo per il pin 3V3 della scheda: alimenta l'MQ-2 dal pin 5V (alimentazione USB) o da un alimentatore esterno. Con un partitore 10 kΩ / 20 kΩ, 5 V in ingresso diventano 3,3 V sul pin ADC.

## Sensori di luce, presenza e distanza

Servono a capire se c'è luce, se qualcuno è passato e quanto dista un ostacolo: sono i sensori tipici di robot, antifurti e illuminazione intelligente.

### Fotoresistenza (LDR) – luminosità relativa

![Fotoresistenza GL5528 e partitore: il componente e lo schema di collegamento all'ESP32](immagini/06_ldr.png)

Resistenza che diminuisce quando aumenta la luce (GL5528: circa 10–20 kΩ alla luce ambiente, oltre 1 MΩ al buio). Montata in un partitore di tensione con una resistenza fissa, fornisce una tensione proporzionale alla luminosità.

| Caratteristica | Valore |
| --- | --- |
| Componente tipico | GL5528 (diametro 5 mm) |
| Interfaccia | analogica, tramite partitore |
| Resistenza fissa | 10 kΩ |
| Tempo di risposta | decine di ms (lento rispetto a un fotodiodo) |
| Uso | crepuscolare, "giorno/notte", inseguitori solari |

**Collegamento:** 3V3 → LDR → nodo → 10 kΩ → GND; il nodo va su GPIO 34. Con questa disposizione la tensione cresce con la luce.

```cpp
const int PIN = 34;
const int SOGLIA_BUIO = 800;   // da tarare

void setup() { Serial.begin(115200); pinMode(2, OUTPUT); }

void loop() {
  int luce = analogRead(PIN);              // 0 = buio, 4095 = luce forte
  digitalWrite(2, luce < SOGLIA_BUIO);     // LED di bordo acceso al buio
  Serial.println(luce);
  delay(200);
}
```

**Tip:** per evitare che la luce "sfarfalli" vicino alla soglia, usa l'**isteresi**: due soglie diverse per accendere e spegnere (per esempio < 800 accende, > 1000 spegne).

### BH1750 – sensore di luminosità in lux

![BH1750: il modulo e lo schema di collegamento all'ESP32](immagini/07_bh1750.png)

Sensore digitale I²C che restituisce direttamente l'illuminamento in lux, già calibrato. È la scelta giusta quando serve un valore assoluto e confrontabile.

| Caratteristica | Valore |
| --- | --- |
| Alimentazione | 3–5 V (modulo GY-302) |
| Interfaccia | I²C, indirizzo 0x23 (ADDR a GND) o 0x5C (ADDR a VCC) |
| Intervallo | 1–65535 lux |
| Risoluzione | 1 lux (modalità H-Resolution) |
| Libreria | BH1750 (Christopher Laws) |

**Collegamento:** VCC → 3V3, GND → GND, SDA → GPIO 21, SCL → GPIO 22, ADDR non collegato o a GND.

```cpp
#include <Wire.h>
#include <BH1750.h>
BH1750 luxmetro;

void setup() {
  Serial.begin(115200);
  Wire.begin();
  luxmetro.begin();
}

void loop() {
  Serial.printf("Illuminamento: %.1f lx\n", luxmetro.readLightLevel());
  delay(1000);
}
```

**Tip:** valori di riferimento utili in classe: notte con luna circa 0,1 lx, ufficio 300–500 lx, giornata nuvolosa circa 1000 lx, sole diretto oltre 30.000 lx.

### PIR HC-SR501 – sensore di movimento a infrarossi passivi

![PIR HC-SR501: il modulo e lo schema di collegamento all'ESP32](immagini/08_pir.png)

Rileva le variazioni di radiazione infrarossa prodotte dal corpo umano in movimento. Non misura la distanza: fornisce solo un'uscita digitale "movimento sì/no".

| Caratteristica | Valore |
| --- | --- |
| Alimentazione | 4,5–20 V (regolatore interno a 3,3 V) |
| Uscita | digitale, HIGH = 3,3 V (compatibile con l'ESP32) |
| Portata | fino a circa 7 m, angolo circa 110° |
| Tempo di mantenimento | 3 s – 5 min (trimmer Tx) |
| Modalità | jumper H (riattivabile) o L (singola) |
| Assestamento | circa 1 minuto dopo l'accensione |

**Collegamento:** VCC → 5V (VIN), GND → GND, OUT → GPIO 27.

```cpp
const int PIR = 27;

void setup() { Serial.begin(115200); pinMode(PIR, INPUT); }

void loop() {
  static bool prima = false;
  bool ora = digitalRead(PIR);
  if (ora && !prima) Serial.println("Movimento rilevato!");   // fronte di salita
  prima = ora;
  delay(50);
}
```

**Tip:** il PIR è perfetto per il **deep sleep**: con `esp_sleep_enable_ext0_wakeup(GPIO_NUM_27, 1)` l'ESP32 dorme consumando pochi µA e si sveglia solo quando qualcuno passa. Ricorda di attendere il minuto di assestamento prima di considerare valide le letture.

### HC-SR04 – distanza a ultrasuoni

![HC-SR04: il modulo e lo schema di collegamento all'ESP32](immagini/09_hcsr04.png)

Emette un impulso a 40 kHz e misura il tempo che l'eco impiega a tornare. È il sensore di distanza classico dei robot didattici.

| Caratteristica | Valore |
| --- | --- |
| Alimentazione | 5 V (la versione HC-SR04P funziona anche a 3,3 V) |
| Interfaccia | Trig (ingresso, impulso di 10 µs) ed Echo (uscita a 5 V) |
| Portata | 2–400 cm |
| Risoluzione | circa 3 mm |
| Angolo efficace | circa 15° |

**Collegamento:** VCC → 5V, GND → GND, Trig → GPIO 5, Echo → partitore 1 kΩ / 2 kΩ → GPIO 18.

```cpp
const int TRIG = 5, ECHO = 18;

void setup() {
  Serial.begin(115200);
  pinMode(TRIG, OUTPUT); pinMode(ECHO, INPUT);
}

void loop() {
  digitalWrite(TRIG, LOW);  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH); delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  long us = pulseIn(ECHO, HIGH, 30000);        // timeout 30 ms (circa 5 m)
  float cm = us * 0.0343 / 2;                  // velocita' del suono: 343 m/s
  if (us == 0) Serial.println("Fuori portata");
  else Serial.printf("Distanza: %.1f cm\n", cm);
  delay(100);
}
```

**Tip:** la velocità del suono dipende dalla temperatura (v ≈ 331,3 + 0,606·T m/s). Abbinando un DS18B20 o un BME280 si ottiene una misura compensata, ottimo spunto per un esercizio interdisciplinare. Superfici morbide o inclinate assorbono o deviano l'eco.

### VL53L0X – distanza laser a tempo di volo (ToF)

![VL53L0X: il modulo e lo schema di collegamento all'ESP32](immagini/10_vl53l0x.png)

Misura il tempo di volo di un impulso laser infrarosso a 940 nm (invisibile e sicuro per gli occhi, classe 1). È piccolo, preciso e non risente della forma degli oggetti come gli ultrasuoni.

| Caratteristica | Valore |
| --- | --- |
| Alimentazione | 2,6–5 V (modulo con regolatore) |
| Interfaccia | I²C, indirizzo 0x29 (modificabile via software) |
| Portata | fino a circa 2 m (circa 1,2 m in modalità standard) |
| Precisione | qualche mm–cm a seconda di superficie e luce |
| Libreria | Adafruit\_VL53L0X o Pololu VL53L0X |

**Collegamento:** VIN → 3V3, GND → GND, SDA → GPIO 21, SCL → GPIO 22; XSHUT opzionale su un GPIO.

```cpp
#include <Wire.h>
#include <Adafruit_VL53L0X.h>
Adafruit_VL53L0X tof;

void setup() {
  Serial.begin(115200);
  if (!tof.begin()) { Serial.println("VL53L0X non trovato"); while (true); }
}

void loop() {
  VL53L0X_RangingMeasurementData_t m;
  tof.rangingTest(&m, false);
  if (m.RangeStatus != 4) Serial.printf("Distanza: %d mm\n", m.RangeMilliMeter);
  else Serial.println("Fuori portata");
  delay(100);
}
```

**Tip:** due VL53L0X sullo stesso bus hanno lo stesso indirizzo 0x29. Tieni uno dei due spento con XSHUT, cambia l'indirizzo dell'altro con `setAddress()` e poi riaccendi il primo.

## Sensori di movimento e dispositivi di input

Rilevano orientamento e accelerazioni, oppure raccolgono comandi dall'utente: dai controller per robot ai sistemi di controllo accessi.

### MPU-6050 – accelerometro e giroscopio a 6 assi

![MPU-6050: il modulo e lo schema di collegamento all'ESP32](immagini/11_mpu6050.png)

Unisce un accelerometro e un giroscopio a 3 assi in un solo chip, con convertitori a 16 bit. Serve per misurare inclinazione, vibrazioni, urti e per stabilizzare droni e robot autobilancianti.

| Caratteristica | Valore |
| --- | --- |
| Alimentazione | 3,3–5 V (modulo GY-521 con regolatore) |
| Interfaccia | I²C, indirizzo 0x68 (AD0 a GND) o 0x69 (AD0 a VCC) |
| Accelerometro | ±2 / ±4 / ±8 / ±16 g |
| Giroscopio | ±250 / ±500 / ±1000 / ±2000 °/s |
| Extra | sensore di temperatura interno, uscita INT |
| Libreria | Adafruit MPU6050 |

**Collegamento:** VCC → 3V3, GND → GND, SDA → GPIO 21, SCL → GPIO 22.

```cpp
#include <Adafruit_MPU6050.h>
Adafruit_MPU6050 mpu;

void setup() {
  Serial.begin(115200);
  if (!mpu.begin()) { Serial.println("MPU-6050 non trovato"); while (true); }
  mpu.setAccelerometerRange(MPU6050_RANGE_2_G);
}

void loop() {
  sensors_event_t a, g, t;
  mpu.getEvent(&a, &g, &t);
  float pitch = atan2(a.acceleration.x, a.acceleration.z) * 180 / PI;
  Serial.printf("ax=%.2f ay=%.2f az=%.2f m/s2  pitch=%.1f gradi\n",
    a.acceleration.x, a.acceleration.y, a.acceleration.z, pitch);
  delay(100);
}
```

**Tip:** l'accelerometro è rumoroso, il giroscopio "deriva" nel tempo. Il **filtro complementare** li combina: angolo = 0,98 · (angolo + ω · dt) + 0,02 · angolo\_acc. Il chip originale è fuori produzione: per progetti nuovi valuta MPU-6500, ICM-42688 o BMI160.

### Joystick analogico (KY-023) e potenziometro

![Joystick KY-023: il modulo e lo schema di collegamento all'ESP32](immagini/12_joystick.png)

Il joystick contiene due potenziometri da 10 kΩ (assi X e Y) e un pulsante che si attiva premendo la levetta. Un semplice potenziometro rotativo funziona allo stesso modo, con un solo asse.

| Caratteristica | Valore |
| --- | --- |
| Alimentazione | 3,3 V (non 5 V, per non superare il limite dell'ADC) |
| Interfaccia | 2 uscite analogiche (VRx, VRy) + 1 digitale (SW) |
| Posizione centrale | circa 1800–1900 su 4095 |
| Pulsante | chiude verso GND: serve il pull-up interno |

**Collegamento:** +5V (del modulo) → 3V3, GND → GND, VRx → GPIO 34, VRy → GPIO 35, SW → GPIO 25.

```cpp
const int VRX = 34, VRY = 35, SW = 25;

void setup() { Serial.begin(115200); pinMode(SW, INPUT_PULLUP); }

void loop() {
  int x = map(analogRead(VRX), 0, 4095, -100, 100);
  int y = map(analogRead(VRY), 0, 4095, -100, 100);
  if (abs(x) < 8) x = 0;                 // zona morta
  if (abs(y) < 8) y = 0;
  bool premuto = digitalRead(SW) == LOW;
  Serial.printf("x=%4d  y=%4d  %s\n", x, y, premuto ? "CLICK" : "");
  delay(50);
}
```

**Tip:** il centro meccanico non corrisponde mai esattamente a 2048 e l'ADC dell'ESP32 non è lineare agli estremi. Leggi la posizione di riposo in `setup()`, usala come zero e aggiungi una **zona morta** per eliminare i piccoli movimenti involontari.

### RFID RC522 – lettore di tag a 13,56 MHz

![RFID RC522: il modulo e lo schema di collegamento all'ESP32](immagini/13_rc522.png)

Legge l'identificativo (UID) di tessere e portachiavi MIFARE a pochi centimetri di distanza. È la base di presenze automatiche, serrature elettroniche e distributori.

| Caratteristica | Valore |
| --- | --- |
| Alimentazione | **solo 3,3 V** |
| Interfaccia | SPI (anche I²C e UART, poco usate) |
| Frequenza | 13,56 MHz, ISO 14443A (MIFARE Classic, Ultralight, NTAG) |
| Distanza di lettura | circa 2–5 cm |
| Libreria | MFRC522 (miguelbalboa) |

**Collegamento:** 3.3V → 3V3, GND → GND, SDA (SS) → GPIO 5, SCK → GPIO 18, MOSI → GPIO 23, MISO → GPIO 19, RST → GPIO 27, IRQ non collegato.

```cpp
#include <SPI.h>
#include <MFRC522.h>
MFRC522 rfid(5, 27);   // SS, RST

void setup() { Serial.begin(115200); SPI.begin(); rfid.PCD_Init(); }

void loop() {
  if (!rfid.PICC_IsNewCardPresent() || !rfid.PICC_ReadCardSerial()) return;
  Serial.print("UID:");
  for (byte i = 0; i < rfid.uid.size; i++) Serial.printf(" %02X", rfid.uid.uidByte[i]);
  Serial.println();
  rfid.PICC_HaltA();
}
```

**Tip:** l'UID dei tag MIFARE Classic non è un segreto: esistono tessere "magic" con UID riscrivibile. Va bene per una demo o per le presenze in laboratorio, non per proteggere un accesso reale. È un ottimo spunto per parlare di sicurezza con la classe.

## Attuatori

Gli attuatori trasformano un comando elettrico in luce, suono, movimento o informazione visiva. Quasi tutti richiedono più corrente di quella che un GPIO può dare: il pin fornisce il **segnale di comando**, l'energia arriva da un driver o da un'alimentazione dedicata.

### LED e LED RGB con PWM

![LED e LED RGB: i componenti e lo schema di collegamento all'ESP32](immagini/14_led.png)

Il LED è l'attuatore più semplice: con il PWM se ne regola la luminosità, con tre canali PWM si miscelano i colori di un LED RGB. L'ESP32 ha 16 canali PWM hardware (periferica LEDC).

| Caratteristica | Valore |
| --- | --- |
| Tensione di soglia | rosso circa 1,8–2 V; verde, blu e bianco circa 3–3,2 V |
| Corrente consigliata | 5–10 mA dal GPIO |
| Resistenza serie | R = (3,3 − Vf) / I, per esempio 220–330 Ω per un LED rosso |
| PWM (LEDC) | frequenza e risoluzione configurabili, per esempio 5 kHz a 8 bit |

**Collegamento:** GPIO 16 → resistenza 220 Ω → anodo (gamba lunga); catodo → GND. Per un RGB a catodo comune usa tre GPIO (per esempio 16, 17, 4) con tre resistenze.

```cpp
const int LED = 16;

void setup() {
  ledcAttach(LED, 5000, 8);        // core ESP32 3.x: pin, frequenza, bit
}

void loop() {
  for (int d = 0; d <= 255; d++) { ledcWrite(LED, d); delay(5); }   // fade in
  for (int d = 255; d >= 0; d--) { ledcWrite(LED, d); delay(5); }   // fade out
}
```

**Tip:** l'occhio percepisce la luminosità in modo logaritmico, quindi un fade lineare sembra "saltare" all'inizio. Applica una correzione gamma: `duty = 255 * pow(x / 255.0, 2.2)`. Con il core ESP32 2.x le funzioni sono diverse (`ledcSetup()` + `ledcAttachPin()`): verifica la versione installata.

### Striscia LED indirizzabile WS2812B (NeoPixel)

![Striscia WS2812B: il modulo e lo schema di collegamento all'ESP32](immagini/15_ws2812b.png)

Ogni LED contiene un piccolo controller: con un solo filo dati si comanda colore e luminosità di centinaia di LED in cascata.

| Caratteristica | Valore |
| --- | --- |
| Alimentazione | 5 V |
| Interfaccia | 1 filo dati, 800 kHz (DIN → DOUT in cascata) |
| Consumo | fino a circa 60 mA per LED (bianco al massimo) |
| Colori | 24 bit (8 bit per R, G, B) |
| Librerie | Adafruit NeoPixel o FastLED |

**Collegamento:** 5V → alimentatore 5 V, GND → GND alimentatore e GND ESP32 (in comune), DIN → resistenza 330 Ω → GPIO 13. Condensatore da 1000 µF tra 5V e GND all'ingresso della striscia.

```cpp
#include <Adafruit_NeoPixel.h>
Adafruit_NeoPixel strip(8, 13, NEO_GRB + NEO_KHZ800);

void setup() { strip.begin(); strip.setBrightness(50); }

void loop() {
  for (int i = 0; i < strip.numPixels(); i++) {
    strip.clear();
    strip.setPixelColor(i, strip.Color(0, 120, 255));   // azzurro
    strip.show();
    delay(80);
  }
}
```

**Tip:** fai sempre il conto della corrente: 60 LED × 60 mA = 3,6 A, troppi per la porta USB. Limita la luminosità via software con `setBrightness()` e dimensiona l'alimentatore. Se i colori sono sbagliati o casuali, il livello logico a 3,3 V è al limite: inserisci un level shifter 74AHCT125.

### Buzzer attivo e passivo

![Buzzer attivo e passivo: i componenti e lo schema di collegamento all'ESP32](immagini/16_buzzer.png)

Il buzzer **attivo** ha un oscillatore interno: basta dargli tensione e suona a frequenza fissa. Il buzzer **passivo** è un piccolo altoparlante: serve un'onda quadra, e cambiando frequenza si suonano le note.

| Caratteristica | Attivo | Passivo |
| --- | --- | --- |
| Comando | `digitalWrite()` | `tone()` o PWM |
| Suono | una sola nota (circa 2–2,5 kHz) | note e melodie |
| Come riconoscerlo | sigillato sul retro, più alto | circuito verde visibile sul retro |
| Corrente tipica | 20–30 mA | 20–30 mA |

**Collegamento:** GPIO 26 → resistenza 1 kΩ → base di un transistor NPN (2N2222 o BC547); buzzer tra 3V3 (o 5V) e collettore; emettitore → GND. Piccoli buzzer piezo si possono collegare direttamente al GPIO.

```cpp
const int BUZ = 26;
int note[] = {262, 294, 330, 349, 392, 440, 494, 523};   // do4 ... do5

void setup() {
  for (int f : note) { tone(BUZ, f, 200); delay(250); }  // scala (passivo)
  noTone(BUZ);
}

void loop() {}
```

**Tip:** per riconoscerli senza datasheet collega brevemente il buzzer a 3,3 V: se emette un suono continuo è attivo, se fa solo un "clic" è passivo.

### Modulo relè

![Modulo relè: il modulo e lo schema di collegamento all'ESP32](immagini/17_rele.png)

Il relè è un interruttore comandato elettricamente: con un segnale a bassa tensione apre o chiude un circuito separato, come una pompa a 12 V o una lampada. I moduli includono transistor, diodo di ricircolo e spesso un optoisolatore.

| Caratteristica | Valore |
| --- | --- |
| Alimentazione bobina | 5 V (circa 70 mA) o versioni a 3,3 V |
| Ingresso IN | molti moduli sono attivi bassi (LOW = relè eccitato) |
| Contatti | COM, NO (normalmente aperto), NC (normalmente chiuso) |
| Portata contatti | tipicamente 10 A 250 V AC / 10 A 30 V DC (vedi marcatura) |

**Collegamento:** VCC → 5V, GND → GND, IN → GPIO 23. Carico: alimentazione + → COM, NO → carico → alimentazione −.

```cpp
const int RELE = 23;
const bool ATTIVO = LOW;   // modulo attivo basso

void setup() {
  digitalWrite(RELE, !ATTIVO);   // imposta il livello PRIMA di pinMode: niente scatti all'avvio
  pinMode(RELE, OUTPUT);
}

void loop() {
  digitalWrite(RELE, ATTIVO);  delay(2000);   // ON
  digitalWrite(RELE, !ATTIVO); delay(2000);   // OFF
}
```

**Tip:** non tutti i moduli a 5 V commutano con 3,3 V sull'ingresso: scegli moduli dichiarati "3.3V trigger" o con optoisolatore. In laboratorio con gli studenti usa carichi a bassa tensione (12 V): i 230 V richiedono competenze, contenitori e protezioni adeguate.

### Servomotore SG90

![Servo SG90: il servomotore e lo schema di collegamento all'ESP32](immagini/18_servo.png)

Micro servo con riduttore e controllo di posizione interno: riceve un impulso ogni 20 ms e la durata dell'impulso stabilisce l'angolo. Muove timoni, sbarre, bracci robotici e lancette.

| Caratteristica | Valore |
| --- | --- |
| Alimentazione | 4,8–6 V (picchi di qualche centinaio di mA) |
| Segnale | PWM a 50 Hz; circa 0,5 ms = 0°, circa 2,4 ms = 180° |
| Rotazione | circa 180° |
| Coppia | circa 1,8 kg·cm |
| Fili | marrone GND, rosso V+, arancione segnale |
| Libreria | ESP32Servo |

**Collegamento:** marrone → GND, rosso → 5V (meglio alimentazione esterna), arancione → GPIO 18.

```cpp
#include <ESP32Servo.h>
Servo servo;

void setup() { servo.attach(18, 500, 2400); }   // pin, impulso min e max in us

void loop() {
  for (int a = 0; a <= 180; a += 2) { servo.write(a); delay(15); }
  for (int a = 180; a >= 0; a -= 2) { servo.write(a); delay(15); }
}
```

**Tip:** i picchi di corrente del servo possono provocare cali di tensione e reset dell'ESP32 (*brownout*). Alimenta il servo separatamente, metti in comune le masse e aggiungi un condensatore da 100–470 µF vicino al servo. Il modello MG90S ha ingranaggi in metallo e regge carichi maggiori.

### Motore DC con driver L298N (o TB6612FNG)

![Driver L298N e motore DC: i moduli e lo schema di collegamento all'ESP32](immagini/19_l298n.png)

Un motore a corrente continua richiede ampere, non milliampere, e per invertire il verso serve un **ponte H**. Il driver riceve dall'ESP32 i segnali di direzione (IN1, IN2) e di velocità (PWM su ENA).

| Caratteristica | L298N | TB6612FNG |
| --- | --- | --- |
| Tensione motori | 5–35 V | 4,5–13,5 V |
| Corrente per canale | 2 A | 1,2 A (3,2 A di picco) |
| Caduta di tensione | circa 2 V (transistor bipolari) | molto bassa (MOSFET) |
| Canali | 2 motori DC o 1 passo-passo | 2 motori DC o 1 passo-passo |

**Collegamento (L298N):** +12V → batteria/alimentatore, GND → GND alimentatore e GND ESP32, ENA → GPIO 14 (togli il jumper), IN1 → GPIO 26, IN2 → GPIO 27, OUT1/OUT2 → motore.

| IN1 | IN2 | Effetto |
| --- | --- | --- |
| HIGH | LOW | avanti |
| LOW | HIGH | indietro |
| LOW | LOW | arresto libero |
| HIGH | HIGH | frenata |

```cpp
const int ENA = 14, IN1 = 26, IN2 = 27;

void motore(int v) {             // v da -255 a +255
  digitalWrite(IN1, v > 0);
  digitalWrite(IN2, v < 0);
  ledcWrite(ENA, abs(v));
}

void setup() {
  pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT);
  ledcAttach(ENA, 20000, 8);     // 20 kHz: fuori dalla banda udibile
}

void loop() {
  motore(200); delay(2000);
  motore(0);   delay(500);
  motore(-200); delay(2000);
  motore(0);   delay(500);
}
```

**Tip:** il L298N è robusto ma inefficiente: con 6 V di batteria al motore ne arrivano circa 4. Per robot a batteria preferisci TB6612FNG o DRV8833. Non collegare mai un motore direttamente a un GPIO, nemmeno uno piccolo.

### Motore passo-passo 28BYJ-48 con driver ULN2003

![Stepper 28BYJ-48 e driver ULN2003: i moduli e lo schema di collegamento all'ESP32](immagini/20_stepper.png)

Motore unipolare a 5 V con riduttore: avanza di passi discreti, quindi si posiziona con precisione senza sensori di posizione. Ideale per orologi, tapparelle in miniatura, dosatori.

| Caratteristica | Valore |
| --- | --- |
| Alimentazione | 5 V (circa 200–250 mA) |
| Driver | scheda ULN2003 (4 Darlington con LED di stato) |
| Passi per giro | circa 2048 in full-step (rapporto di riduzione circa 1:64) |
| Velocità massima | circa 10–15 giri/min |
| Libreria | Stepper (inclusa nell'IDE) o AccelStepper |

**Collegamento:** IN1 → GPIO 19, IN2 → GPIO 18, IN3 → GPIO 5, IN4 → GPIO 17; + → 5V, − → GND; connettore bianco al motore.

```cpp
#include <Stepper.h>
const int PASSI_GIRO = 2048;
// ordine dei pin: IN1, IN3, IN2, IN4
Stepper motore(PASSI_GIRO, 19, 5, 18, 17);

void setup() { motore.setSpeed(10); }   // giri/min

void loop() {
  motore.step(PASSI_GIRO);      // un giro in senso orario
  delay(1000);
  motore.step(-PASSI_GIRO / 2); // mezzo giro indietro
  delay(1000);
}
```

**Tip:** se il motore vibra senza girare, l'ordine dei pin è sbagliato: con la libreria Stepper va passato IN1, IN3, IN2, IN4. A motore fermo metti a LOW tutti e quattro gli ingressi, altrimenti le bobine restano alimentate e scaldano.

### Display OLED SSD1306 0,96" (128×64)

![OLED SSD1306: il display e lo schema di collegamento all'ESP32](immagini/21_oled.png)

Non muove nulla, ma è un dispositivo di uscita fondamentale: mostra misure, menu e stato del sistema senza bisogno del PC. Ogni pixel emette luce propria, quindi ha ottimo contrasto e consumi ridotti.

| Caratteristica | Valore |
| --- | --- |
| Alimentazione | 3,3–5 V |
| Interfaccia | I²C, indirizzo 0x3C (a volte 0x3D); esiste anche la versione SPI |
| Risoluzione | 128×64 pixel, monocromatico |
| Consumo | circa 10–20 mA (dipende dai pixel accesi) |
| Librerie | Adafruit SSD1306 + Adafruit GFX, oppure U8g2 |

**Collegamento:** VCC → 3V3, GND → GND, SDA → GPIO 21, SCL → GPIO 22.

```cpp
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
Adafruit_SSD1306 oled(128, 64, &Wire, -1);

void setup() {
  oled.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  oled.clearDisplay();
  oled.setTextColor(SSD1306_WHITE);
  oled.setTextSize(2);
  oled.setCursor(0, 0);
  oled.println("ESP32");
  oled.setTextSize(1);
  oled.println("T = 21.5 C");
  oled.display();               // senza display() non compare nulla
}

void loop() {}
```

**Tip:** la libreria disegna in un buffer in RAM e solo `display()` lo trasferisce allo schermo: aggiorna lo schermo una volta per ciclo, non dopo ogni istruzione. Più dispositivi I²C (BME280, BH1750, OLED) possono condividere gli stessi due fili purché abbiano indirizzi diversi.

## Riepilogo, best practice e tips & tricks

### Tabella riassuntiva

| Dispositivo | Tipo | Interfaccia | Alimentazione | GPIO negli esempi | Libreria |
| --- | --- | --- | --- | --- | --- |
| DHT22 | sensore | digitale 1 filo | 3,3 V | 4 | DHT sensor library |
| BME280 | sensore | I²C 0x76/0x77 | 3,3 V | 21, 22 | Adafruit BME280 |
| DS18B20 | sensore | 1-Wire | 3,3 V | 4 (+ 4,7 kΩ) | OneWire, DallasTemperature |
| Umidità suolo capacitivo | sensore | analogica | 3,3 V | 34 | — |
| MQ-2 | sensore | analogica + digitale | 5 V | 35 (partitore), 27 | — |
| LDR GL5528 | sensore | analogica (partitore) | 3,3 V | 34 | — |
| BH1750 | sensore | I²C 0x23/0x5C | 3,3 V | 21, 22 | BH1750 |
| PIR HC-SR501 | sensore | digitale | 5 V | 27 | — |
| HC-SR04 | sensore | digitale (Trig/Echo) | 5 V | 5, 18 (partitore) | — |
| VL53L0X | sensore | I²C 0x29 | 3,3 V | 21, 22 | Adafruit\_VL53L0X |
| MPU-6050 | sensore | I²C 0x68/0x69 | 3,3 V | 21, 22 | Adafruit MPU6050 |
| Joystick KY-023 | input | 2 analogiche + digitale | 3,3 V | 34, 35, 25 | — |
| RFID RC522 | input | SPI | 3,3 V | 5, 18, 19, 23, 27 | MFRC522 |
| LED / LED RGB | attuatore | PWM | da GPIO | 16 | — (LEDC) |
| WS2812B | attuatore | 1 filo dati | 5 V esterni | 13 | Adafruit NeoPixel |
| Buzzer | attuatore | digitale / PWM | 3,3–5 V | 26 | — (`tone()`) |
| Modulo relè | attuatore | digitale | 5 V | 23 | — |
| Servo SG90 | attuatore | PWM 50 Hz | 5 V esterni | 18 | ESP32Servo |
| Motore DC + L298N | attuatore | PWM + 2 digitali | 6–12 V esterni | 14, 26, 27 | — (LEDC) |
| 28BYJ-48 + ULN2003 | attuatore | 4 digitali | 5 V | 19, 18, 5, 17 | Stepper |
| OLED SSD1306 | uscita | I²C 0x3C | 3,3 V | 21, 22 | Adafruit SSD1306 |

### Best practice

- **Pin da evitare o da usare con cautela.** GPIO 6–11 sono collegati alla flash interna: non usarli mai. GPIO 0, 2, 5, 12 e 15 sono pin di *strapping* e influenzano l'avvio: un sensore che li porta al livello sbagliato all'accensione può impedire il boot. GPIO 1 e 3 sono la seriale USB.
- **Massa comune sempre.** Quando un attuatore ha un'alimentazione separata, il GND dell'alimentatore va collegato al GND dell'ESP32, altrimenti il segnale di comando non ha un riferimento.
- **Diodo di ricircolo sui carichi induttivi.** Motori, relè ed elettrovalvole generano sovratensioni allo spegnimento. I moduli lo includono; se costruisci il circuito da zero, metti un 1N4007 in antiparallelo al carico.
- **Un bus I²C, molti dispositivi.** Prima di scrivere codice lancia uno sketch *I2C scanner*: verifichi collegamenti e indirizzi in 10 secondi. Due dispositivi con lo stesso indirizzo vanno separati con un multiplexer TCA9548A o riconfigurati.
- **Niente `delay()` lunghi nei progetti reali.** Usa `millis()` per temporizzare le letture: il programma resta reattivo e il Wi-Fi funziona meglio.
- **Valida ogni lettura.** NaN, −127, 0 e 4095 sono spesso sintomi di errore, non misure. Scarta i valori fuori dall'intervallo fisico del sensore.

### Tips & tricks

- **Media mobile contro il rumore.** L'ADC dell'ESP32 è rumoroso: fai 16–64 letture e calcola la media, oppure usa un filtro esponenziale `y = 0.9 * y + 0.1 * x`.
- **`analogReadMilliVolts()`** restituisce la tensione in mV usando la calibrazione di fabbrica del chip: è più precisa del calcolo manuale `raw * 3.3 / 4095`.
- **Attenuazione dell'ADC.** Con `analogSetAttenuation(ADC_11db)` (impostazione predefinita) il campo utile arriva a circa 3,1 V; l'ADC è poco lineare sotto 0,15 V e sopra 3 V.
- **Pull-up interni.** Per pulsanti e uscite open-collector usa `INPUT_PULLUP` invece di una resistenza esterna, ma ricorda che sui GPIO 34–39 non esiste.
- **Un attuatore alla volta.** Collauda ogni componente con uno sketch minimo prima di integrarlo nel progetto: quando qualcosa non funziona sai già dove cercare.
- **Simula prima di montare.** [Wokwi](https://wokwi.com) simula l'ESP32 con molti dei sensori di questo articolo (DHT22, HC-SR04, MPU-6050, servo, OLED, WS2812B): utile per preparare le esercitazioni o lavorare a casa.

## Esercizi proposti

Gli esercizi sono in ordine di difficoltà crescente. Ciascuno combina almeno un sensore e un attuatore.

1. **Crepuscolare con isteresi** (LDR + LED). Accendi un LED quando la luce scende sotto una soglia e spegnilo quando supera una seconda soglia più alta. Stampa sul monitor seriale lo stato e il valore letto. *Estensione:* rendi le soglie regolabili con un potenziometro.
2. **Termometro con allarme** (DS18B20 + buzzer + LED RGB). Mostra il colore blu sotto 18 °C, verde tra 18 e 26 °C, rosso sopra 26 °C. Sopra 30 °C suona un allarme intermittente. Gestisci il caso del sensore scollegato (−127 °C).
3. **Sensore di parcheggio** (HC-SR04 + buzzer). La frequenza dei bip aumenta avvicinandosi all'ostacolo; sotto 10 cm il suono è continuo. Scrivi il programma **senza `delay()`**, usando `millis()`.
4. **Mini stazione meteo** (BME280 + OLED). Visualizza temperatura, umidità e pressione su tre righe e un indicatore di tendenza della pressione (in salita / stabile / in discesa) calcolato sulle ultime 3 ore.
5. **Serra automatica** (umidità suolo + relè + pompa 12 V). Calibra il sensore, poi attiva la pompa per 5 s quando l'umidità scende sotto il 30 %. Impedisci due irrigazioni a meno di 10 minuti di distanza. Disegna lo schema elettrico completo con l'alimentazione separata della pompa.
6. **Inclinometro a bolla** (MPU-6050 + WS2812B). Su una striscia di 8 LED accendi il LED che corrisponde all'inclinazione sull'asse X, come una livella. Confronta il risultato con e senza filtro complementare.
7. **Sbarra con badge** (RC522 + servo + OLED). Solo gli UID presenti in una lista autorizzata alzano la sbarra per 3 s; sullo schermo compare "Accesso consentito" o "Negato". *Estensione:* memorizza gli UID nella flash con la libreria `Preferences`.
8. **Robot evita-ostacoli** (VL53L0X + 2 motori DC + driver). Il robot avanza; sotto 20 cm si ferma, ruota a destra di circa 90° e riparte. Implementa il comportamento come **macchina a stati** (AVANTI, STOP, RUOTA).
9. **Allarme a basso consumo** (PIR + deep sleep + Wi-Fi). L'ESP32 dorme e si sveglia al movimento, invia una notifica HTTP (per esempio a un server o a un bot Telegram) e torna a dormire. Misura il consumo nei due stati con un multimetro.
10. **Progetto di sintesi.** Scegli tre dispositivi di questo articolo (almeno un sensore I²C e un attuatore con alimentazione separata) e progetta un sistema completo: requisiti, schema elettrico, tabella dei pin, codice commentato e relazione di collaudo.

## Domande di autovalutazione

Una sola risposta è corretta per ogni domanda. Le soluzioni sono alla fine del paragrafo.

**1.** Quale tensione massima può ricevere in sicurezza un GPIO dell'ESP32?

- a) 5 V
- b) 3,3 V
- c) 12 V
- d) 1,8 V

**2.** Con il Wi-Fi attivo, quale gruppo di pin conviene usare per le letture analogiche?

- a) GPIO 12–15 (ADC2)
- b) GPIO 6–11
- c) GPIO 32–39 (ADC1)
- d) GPIO 0 e 2

**3.** Quale resistenza di pull-up richiede il bus dati del DS18B20?

- a) 220 Ω
- b) 1 kΩ
- c) 4,7 kΩ
- d) Nessuna

**4.** Perché tra il pin Echo dell'HC-SR04 e l'ESP32 si inserisce un partitore di tensione?

- a) Per aumentare la portata del sensore
- b) Perché il segnale Echo è a 5 V e il GPIO tollera solo 3,3 V
- c) Per filtrare il rumore a 40 kHz
- d) Perché il pin Echo è analogico

**5.** L'HC-SR04 misura un impulso Echo di 1166 µs. Qual è la distanza approssimativa dell'ostacolo?

- a) 40 cm
- b) 10 cm
- c) 1 m
- d) 20 cm

**6.** Quale differenza c'è tra buzzer attivo e passivo?

- a) Il passivo non richiede alimentazione
- b) L'attivo ha un oscillatore interno e suona con un livello costante; il passivo richiede un'onda quadra
- c) L'attivo funziona solo a 12 V
- d) Il passivo può riprodurre una sola frequenza

**7.** Che cosa determina l'angolo di un servomotore SG90?

- a) La tensione di alimentazione
- b) La frequenza del segnale PWM
- c) La durata dell'impulso, ripetuto ogni 20 ms
- d) Il numero di impulsi inviati

**8.** Quale funzione svolge il ponte H in un driver come il L298N?

- a) Aumenta la tensione della batteria
- b) Permette di invertire il verso di rotazione del motore
- c) Converte il segnale da analogico a digitale
- d) Misura la velocità del motore

**9.** Una striscia di 30 LED WS2812B accesi in bianco alla massima luminosità assorbe circa:

- a) 180 mA
- b) 600 mA
- c) 1,8 A
- d) 6 A

**10.** Due sensori I²C con lo stesso indirizzo sono collegati allo stesso bus. Che cosa succede?

- a) Funzionano entrambi senza problemi
- b) Il bus si danneggia in modo permanente
- c) Le comunicazioni entrano in conflitto: bisogna cambiare indirizzo o usare un multiplexer
- d) L'ESP32 assegna automaticamente un nuovo indirizzo

**11.** Un modulo relè "attivo basso" si eccita quando il pin IN è:

- a) a livello HIGH
- b) a livello LOW
- c) scollegato
- d) comandato in PWM

**12.** Quale sensore fornisce direttamente un valore di illuminamento in lux?

- a) Fotoresistenza GL5528
- b) BH1750
- c) PIR HC-SR501
- d) VL53L0X

### Soluzioni

1. **b) 3,3 V.** I GPIO dell'ESP32 non tollerano 5 V: i segnali a tensione maggiore vanno ridotti con un partitore o un level shifter.
2. **c) GPIO 32–39 (ADC1).** L'ADC2 è condiviso con il modulo radio e non è disponibile quando il Wi-Fi è attivo.
3. **c) 4,7 kΩ.** È il valore standard per il bus 1-Wire; con cavi lunghi si può scendere fino a 2,2 kΩ.
4. **b) Il segnale Echo è a 5 V e il GPIO tollera solo 3,3 V.** Un partitore 1 kΩ / 2 kΩ porta 5 V a circa 3,3 V.
5. **d) 20 cm.** d = 1166 µs × 0,0343 cm/µs / 2 ≈ 20 cm: si divide per 2 perché il suono percorre andata e ritorno.
6. **b) L'attivo ha un oscillatore interno e suona con un livello costante; il passivo richiede un'onda quadra.** Per questo solo il passivo può suonare note diverse con `tone()`.
7. **c) La durata dell'impulso, ripetuto ogni 20 ms.** Circa 0,5 ms corrispondono a 0° e circa 2,4 ms a 180°; la frequenza resta fissa a 50 Hz.
8. **b) Permette di invertire il verso di rotazione del motore.** I quattro interruttori del ponte H invertono la polarità applicata ai morsetti del motore.
9. **c) 1,8 A.** 30 LED × 60 mA = 1800 mA: serve un alimentatore dedicato a 5 V.
10. **c) Le comunicazioni entrano in conflitto: bisogna cambiare indirizzo o usare un multiplexer.** Si risolve con il pin di indirizzo (ADDR, AD0), via software (VL53L0X) o con un TCA9548A.
11. **b) a livello LOW.** Per evitare scatti all'avvio, nel codice si scrive HIGH sul pin prima di configurarlo come uscita.
12. **b) BH1750.** È un sensore digitale già calibrato; la fotoresistenza dà solo un valore relativo che andrebbe tarato.
