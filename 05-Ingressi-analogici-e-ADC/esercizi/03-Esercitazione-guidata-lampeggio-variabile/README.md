# Esercitazione guidata · Velocità di lampeggio regolata dal potenziometro

Il potenziometro diventa una **manopola di velocità**: al minimo il LED lampeggia lentamente, una volta ogni due secondi, mentre al massimo lampeggia 10 volte al secondo. Costruirai prima una versione intuitiva con `delay()` e ne misurerai il difetto: reagisce in ritardo alla manopola. Poi userai il programma fornito, basato su `millis()`, che legge la manopola e fa lampeggiare il LED **contemporaneamente**.

![Le sei fasi dell'esercitazione](img/fasi-esercitazione.svg)

*Figura 1 – Il percorso dell'esercitazione.*

## Obiettivi e prerequisiti

**Prerequisiti:** guide [01](../../01-Potenziometro-e-ADC.md) e [02](../../02-Risoluzione-attenuazione-e-misura.md) del capitolo 05; temporizzazioni con `millis()` / `ticks_ms()` dell'[esercitazione 04](../../../04-Tempo-e-macchine-a-stati/README.md).

Al termine saprai:

- trasformare un codice ADC in un intervallo di tempo con una mappatura lineare;
- spiegare perché un programma con `delay()` reagisce in ritardo agli ingressi;
- organizzare il ciclo principale in **compiti indipendenti** con tempi diversi (lettura, lampeggio, stampa);
- distinguere periodo, semiperiodo e frequenza, e valutare se una mappatura “sembra” lineare a chi usa la manopola;
- collegare il lampeggio molto rapido alla modulazione PWM del capitolo successivo.

**Tempo indicativo:** due ore di laboratorio.

## Materiali

| Quantità | Componente | Note |
| --- | --- | --- |
| 1 | DOIT ESP32 DEVKIT V1 (ESP32-WROOM-32) | o scheda ESP32 classica equivalente |
| 1 | Potenziometro lineare da 10 kΩ | |
| 1 | LED rosso e resistenza da 220 Ω | |
| 1 | Breadboard, cavetti, cavo USB dati | |
| — | Cronometro (anche quello del telefono) | per la fase 5 |

Programmi forniti: [C++](cpp/cpp.ino) con il [circuito Wokwi](cpp/diagram.json), [MicroPython](micropython/main.py) con il [circuito Wokwi](micropython/diagram.json).

> **Attenzione alle luci lampeggianti.** Un lampeggio rapido può dare fastidio, e nelle persone con epilessia fotosensibile i lampeggi fra circa 3 e 30 al secondo possono scatenare crisi. Se qualcuno nel gruppo è sensibile, osservate il LED di sbieco o coprendolo parzialmente, e limitate `FAST_MS` (per esempio a 200 ms).

---

## Fase 1 · Montaggio

| Da | A |
| --- | --- |
| Estremo del potenziometro (`VCC`) | 3V3 |
| Altro estremo (`GND`) | GND |
| Cursore (`SIG`) | GPIO 34 |
| GPIO 18 → resistenza 220 Ω | anodo del LED (terminale lungo) |
| Catodo del LED | GND |

![Collegamento di potenziometro e LED](img/collegamento-led.svg)

*Figura 2 – Potenziometro sul GPIO 34, LED con resistenza da 220 Ω sul GPIO 18.*

---

## Fase 2 · Prima versione, con `delay()`

Parti dall'idea più diretta: leggi la manopola, calcola il semiperiodo, accendi, aspetta, spegni, aspetta. Crea un nuovo sketch (o un nuovo `main.py`) con questo codice:

```cpp
#include <Arduino.h>

const int ADC_PIN = 34;
const int LED_PIN = 18;

void setup() {
  analogReadResolution(12);
  analogSetPinAttenuation(ADC_PIN, ADC_11db);
  pinMode(LED_PIN, OUTPUT);
}

void loop() {
  const int raw = analogRead(ADC_PIN);
  const long half = 1000 - (long)raw * 950 / 4095;  // da 1000 a 50 ms
  digitalWrite(LED_PIN, HIGH);
  delay(half);   // durante l'attesa la manopola non viene letta
  digitalWrite(LED_PIN, LOW);
  delay(half);
}
```

```python
from machine import ADC, Pin
from time import sleep_ms

adc = ADC(Pin(34), atten=ADC.ATTN_11DB)
adc.width(ADC.WIDTH_12BIT)
led = Pin(18, Pin.OUT, value=0)

while True:
    raw = adc.read_u16() // 16
    half = 1000 - raw * 950 // 4095   # da 1000 a 50 ms
    led.value(1)
    sleep_ms(half)   # durante l'attesa la manopola non viene letta
    led.value(0)
    sleep_ms(half)
```

**Prova:** lascia la manopola al minimo per qualche secondo, poi ruotala di scatto verso il massimo **subito dopo** che il LED si è acceso. Quanto tempo passa prima che il lampeggio acceleri?

Il programma legge la manopola **una sola volta per ciclo**. Con la manopola al minimo un ciclo dura 2 s, quindi la nuova posizione può essere ignorata fino a 2 s. È il limite di ogni programma che “aspetta” con `delay()`: mentre aspetta non fa nient'altro.

---

## Fase 3 · Il programma fornito, con `millis()`

Carica il programma fornito. Il ciclo principale non si ferma mai: a ogni giro controlla il tempo trascorso ed esegue solo i compiti “scaduti”.

| Compito | Ogni quanto | Che cosa fa |
| --- | --- | --- |
| 1. Lettura | 20 ms | legge la manopola e ricalcola il semiperiodo |
| 2. Lampeggio | un semiperiodo (50–1000 ms) | commuta il LED |
| 3. Stampa | 500 ms | stampa `codice,semiperiodo_ms,lampeggi_al_minuto` |

```cpp
void loop() {
  const unsigned long now = millis();

  if (now - lastSample >= SAMPLE_MS) {                  // 1. Leggi la manopola.
    lastSample = now;
    raw = analogRead(ADC_PIN);
    halfPeriod = halfPeriodFromCode(raw);
  }

  if (now - lastToggle >= (unsigned long)halfPeriod) {  // 2. Commuta il LED.
    lastToggle = now;
    ledOn = !ledOn;
    digitalWrite(LED_PIN, ledOn ? HIGH : LOW);
  }
  // 3. Stampa ogni 500 ms (vedi il programma completo).
  delay(1);
}
```

```mermaid
flowchart TD
    A([giro di loop]) --> B{"20 ms dall'ultima lettura?"}
    B -- sì --> C["leggi il codice<br/>ricalcola il semiperiodo"]
    B -- no --> D
    C --> D{"semiperiodo trascorso<br/>dall'ultima commutazione?"}
    D -- sì --> E["commuta il LED"]
    D -- no --> F
    E --> F{"500 ms dall'ultima stampa?"}
    F -- sì --> G["stampa il riepilogo"]
    F -- no --> Z["pausa di 1 ms"]
    G --> Z
    Z --> A
```

Il nuovo semiperiodo agisce **subito**, anche sulla fase in corso. Se il LED è acceso da 300 ms e il nuovo semiperiodo vale 189 ms, il confronto `now - lastToggle >= halfPeriod` è già vero e il LED commuta alla lettura successiva.

![Confronto fra la versione con delay() e quella con millis()](img/delay-e-millis.svg)

*Figura 3 – Stessa rotazione della manopola a 300 ms. La versione con `delay()` cambia velocità solo a 2000 ms, al ciclo successivo; quella con `millis()` cambia velocità già a 300 ms.*

✅ **Checkpoint B** – Ruotando la manopola la velocità cambia senza ritardi percepibili, e la console stampa due righe al secondo.

---

## Fase 4 · La mappatura: semiperiodo e frequenza

Il programma converte il codice in semiperiodo con una retta:

```cpp
long halfPeriodFromCode(int code) {
  return SLOW_MS - (long)code * (SLOW_MS - FAST_MS) / 4095;   // 1000 → 50 ms
}
```

Un ciclo completo (acceso + spento) dura due semiperiodi, quindi la frequenza vale `f = 1000 / (2 × semiperiodo)` Hz e i lampeggi al minuto sono `60000 / (2 × semiperiodo)`.

| Codice | Semiperiodo | Lampeggi al minuto | Frequenza |
| --- | --- | --- | --- |
| 0 | 1000 ms | 30 | 0,50 Hz |
| 1024 | 763 ms | 39 | 0,66 Hz |
| 2048 | 525 ms | 57 | 0,95 Hz |
| 3072 | 288 ms | 104 | 1,74 Hz |
| 4095 | 50 ms | 600 | 10,0 Hz |

![Semiperiodo e frequenza in funzione del codice](img/mappatura-codice-velocita.svg)

*Figura 4 – Il semiperiodo scende in modo lineare, ma la frequenza no: a metà corsa il LED lampeggia ancora meno di una volta al secondo.*

Chi usa la manopola percepisce la **velocità**, cioè la frequenza. Per questo la mappatura lineare nel semiperiodo dà una regolazione “sbilanciata”: per tre quarti della corsa la velocità cambia poco, e quasi tutto l'aumento si concentra nell'ultimo quarto. Nella relazione proverai una mappatura lineare nella frequenza (estensioni).

---

## Fase 5 · Misure con il cronometro

Per tre posizioni della manopola conta i lampeggi (accensioni) in 30 secondi e confronta il risultato con il valore stampato.

| Posizione | Codice stampato | Lampeggi/min stampati | Accensioni contate in 30 s | Lampeggi/min misurati (× 2) | Differenza |
| --- | --- | --- | --- | --- | --- |
| Minimo | | | | | |
| Circa metà | | | | | |
| Circa 3/4 | | | | | |

**Domande:**

1. Con la versione `delay()` e la manopola al minimo, qual è il ritardo massimo con cui il programma si accorge di una rotazione?
2. Nel programma fornito, perché la lettura avviene ogni 20 ms e non a ogni giro del ciclo?
3. Con codice 3500 quanto vale il semiperiodo? E i lampeggi al minuto?
4. Perché la differenza fra valore stampato e misurato è più grande ad alta velocità quando conti a occhio?
5. La terza colonna della stampa usa `60000 / (2 × semiperiodo)` con divisione intera. Quale errore massimo introduce il troncamento?

---

## Fase 6 · Oltre i 25 Hz: verso il PWM

Porta `FAST_MS` a **5** (frequenza massima 100 Hz) e ricarica. Ruota la manopola verso il massimo e osserva:

- a frequenze basse vedi chiaramente acceso e spento;
- oltre qualche decina di hertz l'occhio non distingue più i singoli lampeggi: il LED sembra **acceso fisso**, con luminosità minore che a piena accensione.

Il LED è acceso metà del tempo, e l'occhio ne percepisce la **media**. Accendere e spegnere rapidamente un'uscita, variando la frazione di tempo in cui resta accesa, è proprio la tecnica **PWM** che regola la luminosità nel [capitolo 06](../../../06-Output-analogici-e-DAC/README.md). Riporta `FAST_MS` a 50 al termine.

---

## Consegna

1. Schema dei collegamenti.
2. Ritardo osservato con la versione `delay()` e spiegazione con la figura 3.
3. Tabelle delle fasi 4 e 5 compilate.
4. Risposte alle domande.
5. Una delle estensioni, con codice e prova.

### Griglia di valutazione

| Criterio | Punti |
| --- | --- |
| Montaggio e programma funzionanti (checkpoint B) | 2 |
| Confronto `delay()` / `millis()` misurato e spiegato | 2 |
| Tabelle complete, con unità | 2 |
| Risposte motivate | 2 |
| Estensione realizzata e collaudata | 2 |
| **Totale** | **10** |

## Estensioni facoltative

**Frequenza lineare.** Fai variare linearmente la frequenza da 0,50 a 10,00 Hz, espressa in centesimi di hertz per restare con gli interi:

```cpp
const long F_MIN_CHZ = 50;     // 0,50 Hz
const long F_MAX_CHZ = 1000;   // 10,00 Hz

long halfPeriodFromCode(int code) {
  const long fChz = F_MIN_CHZ + (long)code * (F_MAX_CHZ - F_MIN_CHZ) / 4095;
  return 50000L / fChz;        // semiperiodo in ms = 1000 / (2 f)
}
```

```python
F_MIN_CHZ = 50
F_MAX_CHZ = 1000

def half_period_from_code(code):
    f_chz = F_MIN_CHZ + code * (F_MAX_CHZ - F_MIN_CHZ) // 4095
    return 50000 // f_chz
```

Con questa mappatura metà corsa (codice 2048) dà circa 5,26 Hz, cioè 95 ms di semiperiodo. Confronta la sensazione di regolazione con quella della fase 4.

**Duty cycle regolabile.** Usa un secondo potenziometro su GPIO 35 per variare la frazione di tempo in cui il LED è acceso, lasciando invariato il periodo.

**Pausa a manopola al minimo.** Sotto il 3 % della corsa tieni il LED sempre spento; usa una piccola isteresi (guida 04) perché non sfarfalli al confine.

## Risposte alle domande

1. Fino a un ciclo completo, cioè 2 × 1000 ms = 2 s.
2. La manopola si muove lentamente: 50 letture al secondo bastano e lasciano il ciclo libero per gli altri compiti. Leggere a ogni giro aggiungerebbe conversioni inutili, senza migliorare la reattività percepita.
3. `1000 − 3500 × 950 // 4095 = 1000 − 811 = 189 ms`; `60000 // 378 = 158` lampeggi al minuto.
4. Ad alta velocità i lampeggi sono tanti e ravvicinati: è facile perderne qualcuno contando. Conviene contare per più tempo, oppure filmare il LED e contare al rallentatore.
5. Meno di un lampeggio al minuto, perché il troncamento elimina solo la parte frazionaria.

## Stato delle prove

Programmi e circuiti Wokwi sono disponibili nei due linguaggi. Sul computer è stata controllata soltanto la logica, con ADC e GPIO sostituiti da un modello. Con la manopola portata al massimo a 300 ms, la versione con `millis()` ha commutato il LED a 300 ms e poi ogni 50 ms; il riepilogo stampa `4095,50,600`. C++ e MicroPython hanno prodotto le stesse uscite, e g++ compila lo sketch senza avvisi. La versione con `delay()` della fase 2 non è stata eseguita: il ritardo di 1700 ms della figura 3 è calcolato con un modello del programma. **Compilazione con core ESP32, prova in Wokwi e collaudo su hardware: da eseguire.**

| Data | Linguaggio | Ambiente, scheda e versioni | Prova | Osservato | Esito |
| --- | --- | --- | --- | --- | --- |
| Da compilare | C++ | — | Fasi 2–6 | — | Da verificare |
| Da compilare | MicroPython | — | Fasi 2–6 | — | Da verificare |

## Navigazione del corso

- [📑 Indice generale](../../../README.md)
- [📂 Indice dell'esercitazione 05](../../README.md)
- [📝 Esercizi del capitolo](../README.md)
