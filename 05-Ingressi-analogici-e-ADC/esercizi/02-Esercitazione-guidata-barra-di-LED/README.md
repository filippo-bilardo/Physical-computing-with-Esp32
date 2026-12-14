# Esercitazione guidata · Indicatore di livello a tre LED

Ruotando il potenziometro si accendono **uno, due o tre LED**, come in un indicatore di volume o del livello di un serbatoio. Partirai da soglie semplici e vedrai che ai bordi fra due livelli i LED possono sfarfallare. Poi applicherai l'**isteresi** della [guida 04](../../04-Soglia-regolabile-e-isteresi.md) a ciascuna soglia, per ottenere un indicatore stabile.

![Le sei fasi dell'esercitazione](img/fasi-esercitazione.svg)

*Figura 1 – Il percorso dell'esercitazione.*

## Obiettivi e prerequisiti

**Prerequisiti:** guide [01](../../01-Potenziometro-e-ADC.md), [02](../../02-Risoluzione-attenuazione-e-misura.md) e [04](../../04-Soglia-regolabile-e-isteresi.md) del capitolo 05; uscite digitali e resistenza del LED dell'[esercitazione 02](../../../02-Uscite-digitali-e-LED/README.md).

Al termine saprai:

- dividere la scala dell'ADC in più zone e associare a ciascuna un'uscita;
- pilotare un gruppo di LED con un array di pin e un ciclo;
- riconoscere lo sfarfallio ai bordi di una soglia e spiegarne la causa;
- estendere l'isteresi da una soglia a più soglie, scegliendo una semibanda compatibile con la distanza fra le soglie;
- collaudare il programma registrando i codici a cui cambia il livello.

**Tempo indicativo:** due ore di laboratorio.

## Materiali

| Quantità | Componente | Note |
| --- | --- | --- |
| 1 | DOIT ESP32 DEVKIT V1 (ESP32-WROOM-32) | o scheda ESP32 classica equivalente |
| 1 | Potenziometro lineare da 10 kΩ | |
| 3 | LED: verde, giallo, rosso | 5 mm a foro passante |
| 3 | Resistenze da 220 Ω | una per ogni LED |
| 1 | Breadboard, cavetti, cavo USB dati | |

Programmi forniti: [C++](cpp/cpp.ino) con il [circuito Wokwi](cpp/diagram.json), [MicroPython](micropython/main.py) con il [circuito Wokwi](micropython/diagram.json).

> **Sicurezza elettrica.** Potenziometro alimentato solo da **3V3**. Ogni LED ha la **sua** resistenza in serie: una resistenza condivisa fra più LED distribuisce male la corrente. Monta a scheda scollegata.

---

## Fase 1 · Montaggio

| Da | A |
| --- | --- |
| Estremo del potenziometro (`VCC`) | 3V3 |
| Altro estremo (`GND`) | GND |
| Cursore (`SIG`) | GPIO 34 |
| GPIO 18 → resistenza 220 Ω | anodo del LED 1 (verde) |
| GPIO 19 → resistenza 220 Ω | anodo del LED 2 (giallo) |
| GPIO 21 → resistenza 220 Ω | anodo del LED 3 (rosso) |
| Catodo di ciascun LED | GND |

![Collegamento di potenziometro e tre LED](img/collegamento-tre-led.svg)

*Figura 2 – Il potenziometro sul GPIO 34 e i tre LED sui GPIO 18, 19 e 21, ciascuno con la propria resistenza. I catodi confluiscono su GND.*

**Riconoscere i terminali del LED:** l'anodo è il terminale **più lungo**; il catodo è quello corto, dal lato in cui il bordo del contenitore è **appiattito**. Con la resistenza da 220 Ω e una tensione diretta di circa 2 V (LED rosso) la corrente vale circa `(3,3 V − 2,0 V) / 220 Ω ≈ 6 mA`, ben dentro i limiti di un GPIO. I LED verdi o blu ad alta luminosità hanno tensioni dirette maggiori: con la stessa resistenza ricevono meno corrente e possono apparire più deboli.

---

## Fase 2 · Primo avvio e prova dei LED

1. Carica il programma fornito (C++ in Arduino IDE, oppure `main.py` sulla scheda con Thonny) e apri il monitor seriale a **115200 baud**.
2. Porta la manopola al **minimo**: tutti i LED spenti, la console mostra `…,0`.
3. Ruotala lentamente fino al **massimo**: si accendono in ordine verde, giallo e rosso.

Il programma stampa una riga **solo quando cambia il livello**, nel formato `codice,livello`:

```text
codice,livello
12,0
1081,1
2101,2
3130,3
```

*(valori di esempio)*

✅ **Checkpoint A** – Agli estremi della corsa ottieni 0 e 3 LED accesi. Se un LED non si accende mai, controlla la polarità e la resistenza prima di sospettare il programma.

---

## Fase 3 · Soglie semplici

Le tre soglie dividono la scala 0–4095 in quattro zone uguali:

![Zone del codice ADC e LED accesi](img/zone-e-livelli.svg)

*Figura 3 – Ogni zona corrisponde a un numero di LED accesi. Le bande viola serviranno nella fase 4.*

| Codice | LED accesi | GPIO 18 | GPIO 19 | GPIO 21 |
| --- | --- | --- | --- | --- |
| 0 – 1023 | 0 | spento | spento | spento |
| 1024 – 2047 | 1 | acceso | spento | spento |
| 2048 – 3071 | 2 | acceso | acceso | spento |
| 3072 – 4095 | 3 | acceso | acceso | acceso |

Nel programma imposta `USE_HYSTERESIS = false` (in MicroPython `USE_HYSTERESIS = False`) e ricarica. Il livello è calcolato contando le soglie superate:

```cpp
int levelWithoutHysteresis(int code) {
  int result = 0;
  while (result < LED_COUNT && code >= THRESHOLDS[result]) {
    result++;
  }
  return result;
}
```

Con soglie equidistanti lo stesso risultato si ottiene con una divisione intera, `codice / 1024`, perché `4095 / 1024 = 3`. Il ciclo però funziona anche con soglie **non** uniformi.

I LED si accendono con un secondo ciclo: il LED di indice `i` è acceso se `i < livello`.

```cpp
void showLevel() {
  for (int i = 0; i < LED_COUNT; i++) {
    digitalWrite(LED_PINS[i], i < level ? HIGH : LOW);
  }
}
```

```python
def show_level(n):
    for i, led in enumerate(leds):
        led.value(1 if i < n else 0)
```

**Prova ai bordi.** Porta lentamente la manopola sul confine fra 0 e 1 LED e lasciala ferma lì. Sulla scheda reale il rumore della lettura (guida 03) fa oscillare il codice attorno a 1024: il LED verde può **sfarfallare** e la console si riempie di righe alternate `…,0` e `…,1`. In Wokwi il segnale è ideale e l'effetto può non comparire.

| Confine | Il LED sfarfalla? | Righe stampate in 10 s a manopola ferma |
| --- | --- | --- |
| 0 ↔ 1 LED (1024) | | |
| 1 ↔ 2 LED (2048) | | |
| 2 ↔ 3 LED (3072) | | |

---

## Fase 4 · Soglie con isteresi

Rimetti `USE_HYSTERESIS = true` (`True` in MicroPython). Ogni soglia diventa una **banda** larga `2H`: per salire di livello il codice deve superare `soglia + H`, per scendere deve arrivare a `soglia − H`. Dentro la banda il livello resta quello precedente.

![Livelli con isteresi in salita e in discesa](img/livelli-con-isteresi.svg)

*Figura 4 – Con H = 50 la manopola che sale cambia livello a 1074, 2098 e 3122; quella che scende a 3022, 1998 e 974. Il percorso dipende dal verso.*

```cpp
void updateLevelWithHysteresis(int code) {
  while (level < LED_COUNT && code >= THRESHOLDS[level] + H) {
    level++;   // sale di un livello per ogni soglia superata
  }
  while (level > 0 && code <= THRESHOLDS[level - 1] - H) {
    level--;   // scende di un livello per ogni soglia ripassata
  }
}
```

```python
def level_with_hysteresis(current, code):
    while current < len(THRESHOLDS) and code >= THRESHOLDS[current] + H:
        current += 1
    while current > 0 and code <= THRESHOLDS[current - 1] - H:
        current -= 1
    return current
```

Due dettagli importanti:

- si usa `while` e non `if`: se fra due letture la manopola passa da 0 a 4095, il livello sale da 0 a 3 **in una sola lettura**;
- il livello è una **variabile di stato** che sopravvive fra un giro e l'altro: è la memoria che rende possibile l'isteresi.

Il ciclo principale, nel complesso:

```mermaid
flowchart TD
    A([giro di loop]) --> B{"Trascorsi 20 ms<br/>dall'ultima lettura?"}
    B -- no --> Z["pausa di 1 ms"]
    B -- sì --> C["leggi il codice 0…4095"]
    C --> D{"USE_HYSTERESIS?"}
    D -- sì --> E["aggiorna il livello<br/>con soglia ± H"]
    D -- no --> F["livello = soglie superate"]
    E --> G["accendi i primi 'livello' LED"]
    F --> G
    G --> H{"livello cambiato?"}
    H -- sì --> I["stampa codice,livello"]
    H -- no --> Z
    I --> Z
    Z --> A
```

Ripeti la prova ai bordi della fase 3: il LED non deve più sfarfallare, a meno che il rumore non superi la banda.

---

## Fase 5 · Misure

Ruota la manopola **lentamente** dal minimo al massimo, poi dal massimo al minimo. Annota i codici stampati quando cambia il livello.

| Cambio | Codice atteso con H = 50 | Codice stampato | Differenza |
| --- | --- | --- | --- |
| 0 → 1 (salita) | ≥ 1074 | | |
| 1 → 2 (salita) | ≥ 2098 | | |
| 2 → 3 (salita) | ≥ 3122 | | |
| 3 → 2 (discesa) | ≤ 3022 | | |
| 2 → 1 (discesa) | ≤ 1998 | | |
| 1 → 0 (discesa) | ≤ 974 | | |

Il codice stampato è il primo letto **oltre** il limite: con una rotazione rapida può essere anche molto più lontano. Ripeti con `H = 20` e `H = 150` e confronta la stabilità ai bordi.

**Domande:**

1. Con codice 2500 e senza isteresi, quanti LED sono accesi?
2. Con H = 50, il livello vale 1 e il codice scende a 1000. Che cosa succede?
3. Perché nel programma H deve essere minore di 512?
4. Che cosa accadrebbe sostituendo i due `while` con due `if` e ruotando di scatto la manopola da un estremo all'altro?
5. Il tuo valore di H è sufficiente? Confrontalo con l'escursione misurata a manopola ferma nella fase 3 dell'[esercitazione 01](../01-Esercitazione-guidata-ADC/README.md).

---

## Fase 6 · Relazione e varianti

Consegna: schema dei collegamenti, tabelle delle fasi 3 e 5 compilate, risposte alle domande, una variante realizzata e verificata.

**Varianti** (sceglierne almeno una):

- **Punto invece di barra:** accendi **solo** il LED del livello corrente (`i == livello − 1`), come un selettore a tre posizioni.
- **Soglie non uniformi:** usa `{500, 1500, 3500}` e verifica che il programma funzioni senza modificare altro.
- **Quattro LED:** aggiungi un LED su GPIO 22 e dividi la scala in cinque zone; ricalcola il massimo valore ammesso di H.
- **Livello medio:** calcola il livello sulla media di 8 campioni (guida 03) e confronta stabilità e prontezza.

### Griglia di valutazione

| Criterio | Punti |
| --- | --- |
| Montaggio corretto, polarità e resistenze verificate | 2 |
| Tabelle delle fasi 3 e 5 complete e coerenti | 3 |
| Spiegazione dello sfarfallio e dell'effetto dell'isteresi | 2 |
| Risposte motivate alle domande | 2 |
| Variante realizzata e collaudata | 1 |
| **Totale** | **10** |

## Risposte alle domande

1. Due: 2500 è nella zona 2048–3071.
2. Resta 1: per scendere serve un codice ≤ 974. 1000 è dentro la banda 974–1074.
3. Le bande di due soglie adiacenti, distanti 1024 codici, non devono sovrapporsi: serve `2H < 1024`.
4. Il livello cambierebbe di **un solo** passo per lettura: servirebbero tre letture (60 ms) per arrivare a 3 LED. Il risultato finale sarebbe corretto, ma con un ritardo e passaggi intermedi visibili.
5. Serve `2H` maggiore dell'escursione del rumore, con un margine (guida 04).

## Stato delle prove

Programmi e circuiti Wokwi sono disponibili nei due linguaggi. Sul computer è stata controllata soltanto la logica, con ADC e GPIO sostituiti da un modello. Su un segnale che oscilla di ±30 codici attorno a 1024, la versione senza isteresi ha cambiato lo stato del LED 1 **20 volte in 400 ms**, quella con H = 50 **nessuna**. Un salto da 1054 a 3500 porta il livello da 0 a 3 in una sola lettura. C++ e MicroPython hanno prodotto le stesse uscite, e g++ compila lo sketch senza avvisi. **Compilazione con core ESP32, prova in Wokwi e collaudo su hardware: da eseguire.**

| Data | Linguaggio | Ambiente, scheda e versioni | Prova | Osservato | Esito |
| --- | --- | --- | --- | --- | --- |
| Da compilare | C++ | — | Fasi 2–5 | — | Da verificare |
| Da compilare | MicroPython | — | Fasi 2–5 | — | Da verificare |

## Navigazione del corso

- [📑 Indice generale](../../../README.md)
- [📂 Indice dell'esercitazione 05](../../README.md)
- [📝 Esercizi del capitolo](../README.md)
