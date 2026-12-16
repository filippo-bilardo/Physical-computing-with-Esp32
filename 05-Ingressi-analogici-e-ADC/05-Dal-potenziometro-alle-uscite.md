# Dal potenziometro alle uscite

> La guida usa il codice ADC per comandare le uscite: mappatura lineare, barra di tre LED divisa in zone con isteresi su più soglie, lampeggio a velocità variabile senza bloccare il programma. Si chiude confrontando la mappatura lineare nel tempo e nella frequenza e mostrando un primo uso del PWM per regolare la luminosità del LED.

## Obiettivi e prerequisiti

**Prerequisiti:** guide [01](01-Potenziometro-e-ADC.md)–[04](04-Soglia-regolabile-e-isteresi.md); LED e resistenze del capitolo 02; temporizzazioni indipendenti del capitolo 04.

Al termine di questa guida saprai:

- trasformare un codice ADC in un'altra grandezza con una mappatura lineare;
- dividere la scala in zone e accendere uno, due o tre LED;
- applicare l'isteresi a più soglie;
- regolare con una manopola la velocità di lampeggio di un LED senza bloccare il programma;
- scegliere fra una mappatura lineare nel tempo e una lineare nella frequenza.

## Teoria e collegamento con l'architettura

### Dal sensore all'attuatore

Finora il codice dell'ADC è servito solo a essere letto e stampato. In questa guida il programma chiude il giro descritto nella [guida 00](00-ADC-DAC-e-mondo-reale.md): il potenziometro fa da sensore, il programma trasforma il codice in una decisione e i LED fanno da attuatori. DAC e PWM saranno approfonditi nel [capitolo 06](../06-Output-analogici-e-DAC/01-Uscite-analogiche-PWM-e-DAC.md).

### Mappatura lineare

Un codice da 0 a 4095 diventa utile quando lo si trasforma nella grandezza che interessa: un numero di LED, un tempo, una frequenza. La trasformazione più comune è la **mappatura lineare**, che fa corrispondere un intervallo d'ingresso a uno d'uscita:

```text
uscita = outMin + (ingresso − inMin) · (outMax − outMin) / (inMax − inMin)
```

Per un codice dell'ADC, con `inMin = 0` e `inMax = 4095`, si semplifica:

```cpp
long out = outMin + (long)code * (outMax - outMin) / 4095;
```

Arduino offre la funzione `map(valore, inMin, inMax, outMin, outMax)`, che calcola la stessa formula con interi `long`. Conviene conoscerne due limiti:

- **non limita il risultato:** se l'ingresso esce dall'intervallo, anche l'uscita ne esce;
- **tronca:** i risultati vengono arrotondati sempre verso zero.

MicroPython non ha `map()`: si scrive la formula, usando `//` per la divisione intera. Negli esempi del corso la formula è scritta per esteso in entrambi i linguaggi, così il calcolo resta visibile e identico.

### Barra di LED: dividere la scala in zone

Una **barra di LED** (*bar graph*) mostra un valore accendendo più LED quanto più il valore è alto, come l'indicatore di livello di un impianto audio. Con tre LED la scala si divide in quattro zone, separate da tre soglie:

| Codice | Livello | LED accesi |
| --- | --- | --- |
| 0 – 1023 | 0 | nessuno |
| 1024 – 2047 | 1 | verde |
| 2048 – 3071 | 2 | verde e giallo |
| 3072 – 4095 | 3 | verde, giallo e rosso |

![Le quattro zone della scala e i LED accesi in ciascuna, con le bande di isteresi](img/05-05-zone-della-barra.svg)

*Figura 1 – zone della barra di tre LED; le bande arancioni sono le isteresi attorno alle soglie.*

Ogni LED ha la propria resistenza da 220 Ω, come nel capitolo 02. Con tre LED accesi la corrente totale resta di poche decine di milliampere, ben dentro i limiti della scheda.

![Schema con il potenziometro su D34 e tre LED su D18, D19 e D21](img/05-05-collegamento-tre-led.svg)

*Figura 2 – collegamento della barra: verde su D18, giallo su D19, rosso su D21.*

### Isteresi su più soglie

Ogni soglia ha lo stesso problema della guida 04: se la manopola è ferma vicino a 1024, il rumore fa tremolare il LED verde. La soluzione è un'isteresi per ogni soglia, applicata a una variabile `level` che ricorda quanti LED sono accesi:

```cpp
while (level < LED_COUNT && code >= THRESHOLDS[level] + H) {
  level++;                     // sali di un livello
}
while (level > 0 && code <= THRESHOLDS[level - 1] - H) {
  level--;                     // scendi di un livello
}
```

- Per **salire** dal livello `level` serve superare la soglia successiva **più** H.
- Per **scendere** serve passare sotto la soglia precedente **meno** H.

Si usano due `while` e non due `if`: se la manopola viene girata di colpo da 0 a 3500, il programma sale di tre livelli nello stesso campione, senza mostrare per un attimo i livelli intermedi.

L'accensione dei LED si ricava dal livello con un ciclo:

```cpp
for (int i = 0; i < LED_COUNT; i++) {
  digitalWrite(LED_PINS[i], i < level ? HIGH : LOW);
}
```

Tenere i pin e le soglie in due **array** rende il programma facile da estendere: per passare a quattro o cinque LED si cambiano solo le tabelle. È ciò che chiede l'[esercizio 02](esercizi/02-Barra-di-LED-con-modalita/README.md).

### Lampeggio a velocità variabile

Il secondo uso tipico di una manopola è regolare un **tempo**: la velocità di un lampeggio, la durata di un timer, il ritmo di una sequenza.

![Schema con il potenziometro su D34 e un LED su D18](img/05-05-collegamento-un-led.svg)

*Figura 3 – per il lampeggio basta un LED su D18 con la sua resistenza.*

Un LED che lampeggia con frequenza f resta acceso per mezzo periodo e spento per l'altro mezzo. Il **semiperiodo** vale:

```text
semiperiodo = 1000 ms / (2 · f)
```

La prima idea che viene in mente è usare `delay()`:

```cpp
digitalWrite(LED_PIN, HIGH);
delay(halfPeriodMs);
digitalWrite(LED_PIN, LOW);
delay(halfPeriodMs);
```

Funziona, ma ha due difetti. Mentre il programma è fermo nel `delay()` non legge la manopola, quindi a velocità bassa la risposta arriva fino a 2 s dopo. E non può fare nient'altro, per esempio stampare o leggere un pulsante.

La soluzione è il programma a **tre attività indipendenti** del capitolo 04, ciascuna con il proprio riferimento temporale:

![Tre attività sulla stessa linea del tempo: lettura ogni 20 ms, commutazione del LED, stampa ogni 500 ms](img/05-05-tre-attivita.svg)

*Figura 4 – lettura, commutazione del LED e stampa convivono nello stesso `loop()`.*

```cpp
if (now - lastSample >= SAMPLE_MS) { /* 1. leggi e calcola il semiperiodo */ }
if (now - lastToggle >= halfPeriodMs) { /* 2. commuta il LED */ }
if (now - lastReport >= REPORT_MS) { /* 3. stampa */ }
```

Il semiperiodo viene ricalcolato ogni 20 ms, e il controllo del LED usa sempre il valore più recente: la nuova velocità ha effetto entro un campione.

### Lineare nel tempo o nella frequenza?

Ci sono due modi naturali di mappare la manopola:

1. **Lineare nel semiperiodo:** `half = 1000 − code · 950 / 4095`, da 1000 a 50 ms.
2. **Lineare nella frequenza:** `f = 0,50 + code · 9,50 / 4095` Hz, da 0,5 a 10 Hz, e poi `half = 500 / f`.

Gli estremi sono gli stessi, ma il comportamento lungo la corsa è molto diverso:

![Frequenza di lampeggio in funzione del codice per le due mappature](img/05-05-due-mappature.svg)

*Figura 5 – con il semiperiodo lineare quasi tutto l'aumento di velocità è concentrato nell'ultimo quarto della corsa.*

| Codice | Semiperiodo lineare | Frequenza lineare |
| --- | --- | --- |
| 0 | 1000 ms → 0,50 Hz | 1000 ms → 0,50 Hz |
| 1024 | 763 ms → 0,66 Hz | 174 ms → 2,87 Hz |
| 2048 | 525 ms → 0,95 Hz | 95 ms → 5,25 Hz |
| 3072 | 288 ms → 1,74 Hz | 65 ms → 7,62 Hz |
| 4095 | 50 ms → 10,00 Hz | 50 ms → 10,00 Hz |

L'occhio percepisce la velocità di un lampeggio come frequenza, non come durata. La mappatura lineare nella frequenza, usata nell'esempio 05_02, dà quindi una manopola più "naturale". La stessa scelta si presenta con il volume (in decibel) e la luminosità: per i sensi umani la risposta lineare raramente è quella giusta.

Per evitare i decimali la frequenza si esprime in **centesimi di hertz** (cHz): 0,50 Hz = 50 cHz, 10,00 Hz = 1000 cHz. Il semiperiodo diventa:

```cpp
halfPeriodMs = 50000L / frequencyChz;   // 1000 ms / (2 · f), con f in cHz
```

> **Attenzione.** Luci che lampeggiano fra 3 e 30 volte al secondo possono provocare crisi in persone con epilessia fotosensibile. Un piccolo LED è un rischio basso, ma non puntarlo negli occhi e avvisa chi è vicino prima di provare le frequenze più alte.

### Oltre i 50 Hz: verso il PWM

Se il semiperiodo scende a pochi millisecondi, l'occhio non distingue più i singoli lampi: il LED sembra acceso fisso, con luminosità ridotta. È la **persistenza della visione**, e la sfrutta il **PWM** (*Pulse Width Modulation*) per regolare la luminosità, come vedrai nel [capitolo 06](../06-Output-analogici-e-DAC/README.md). L'[esempio 05_03](esempi/05_03-Luminosita-con-potenziometro/README.md) ne dà un primo assaggio: la manopola regola la luminosità del LED. Puoi provarlo nell'[esercizio 03](esercizi/03-Lampeggiatore-con-due-manopole/README.md), che regola anche il rapporto fra tempo acceso e periodo, il *duty cycle*.

## Esempi commentati

L'[esempio 05_01](esempi/05_01-Barra-di-tre-LED/README.md) realizza la barra di tre LED con isteresi di 40 codici e stampa una riga `codice,livello` solo quando il livello cambia. Una sequenza tipica, girando la manopola:

```text
codice,livello
0,0
1080,1
3500,3
3000,2
0,0
```

Da 1080 a 3500 il livello salta direttamente da 1 a 3, grazie ai cicli `while`.

L'[esempio 05_02](esempi/05_02-Lampeggio-a-velocita-variabile/README.md) regola il lampeggio da 0,50 a 10,00 Hz. Ogni 500 ms stampa codice, frequenza e semiperiodo:

```text
codice,frequenza_Hz,semiperiodo_ms
2048,5.25,95
```

La frequenza è stampata con il punto decimale, come si usa nei file CSV e nei programmi di calcolo.

In MicroPython il nucleo del lampeggio è:

```python
if ticks_diff(now, last_toggle) >= half_period_ms:
    last_toggle = now
    led_on = not led_on
    led.value(1 if led_on else 0)
```

L'[esempio 05_03](esempi/05_03-Luminosita-con-potenziometro/README.md) usa lo stesso circuito per regolare la **luminosità** del LED. Il codice viene riscalato su 8 bit e affidato alla periferica PWM, che commuta il pin 5000 volte al secondo anche durante `delay()`:

```cpp
const int duty = (long)code * 255 / 4095;  // Da 0..4095 a 0..255.
ledcWrite(LED_PIN, duty);
```

```text
codice,duty,percentuale
2048,127,49
```

## Buone pratiche e debug

- **Tabelle invece di costanti sparse:** pin e soglie negli array rendono la barra estendibile.
- **Calcolo e azione separati:** prima si calcola `level` o `halfPeriodMs`, poi si aggiornano i LED.
- **Stampa solo i cambiamenti:** per la barra una riga a ogni campione riempirebbe il monitor seriale.
- **Il LED non lampeggia?** Controlla la polarità: anodo, la gamba lunga, verso la resistenza e il GPIO; catodo verso GND.
- **La velocità cambia solo dopo un po'?** Probabilmente c'è un `delay()` che blocca la lettura.
- **Una divisione per zero?** Se una mappatura può dare frequenza 0, il calcolo del semiperiodo fallisce: tieni la frequenza minima sopra lo zero.

## Autovalutazione

1. **Con tre LED e soglie 1024, 2048 e 3072 (senza isteresi), quanti LED sono accesi con il codice 2500?**

   - A. Nessuno.
   - B. Uno.
   - C. Due.
   - D. Tre.

2. **Perché l'esempio 05_01 usa `while` invece di `if` per aggiornare il livello?**

   - A. Perché è più veloce.
   - B. Per poter salire o scendere di più livelli nello stesso campione.
   - C. Perché `if` non funziona con gli array.
   - D. Per aggiungere un ritardo.

3. **Un LED deve lampeggiare a 2 Hz. Quanto vale il semiperiodo?**

   - A. 2 ms.
   - B. 250 ms.
   - C. 500 ms.
   - D. 1000 ms.

4. **Qual è il difetto principale del lampeggio con `delay()`?**

   - A. Il LED si consuma di più.
   - B. Durante l'attesa il programma non legge la manopola.
   - C. `delay()` non esiste sull'ESP32.
   - D. Il LED lampeggia a frequenza doppia.

5. **Che cosa restituisce `map(5000, 0, 4095, 0, 100)` in Arduino?**

   - A. 100.
   - B. Un valore maggiore di 100, perché `map()` non limita il risultato.
   - C. 0.
   - D. Un errore.

6. **Perché la mappatura lineare nella frequenza sembra più naturale?**

   - A. Perché è più facile da calcolare.
   - B. Perché l'occhio percepisce la velocità del lampeggio come frequenza.
   - C. Perché consuma meno energia.
   - D. Perché evita l'isteresi.

7. **La barra di tre LED è al livello 1, con isteresi H = 40. La manopola porta il codice a 2070. Quanti LED sono accesi?**

   - A. Due, verde e giallo.
   - B. Uno, il verde.
   - C. Nessuno.
   - D. Tre.

8. **La frequenza vale 5,00 Hz, cioè 500 cHz. Quanto vale `50000L / frequencyChz`?**

   - A. 10 ms.
   - B. 250 ms.
   - C. 100 ms.
   - D. 1000 ms.

9. **Con la mappatura lineare nel semiperiodo, da 1000 a 50 ms, a quale frequenza lampeggia il LED a metà corsa (codice 2048)?**

   - A. Circa 0,95 Hz.
   - B. Circa 5,25 Hz.
   - C. 5 Hz.
   - D. 10 Hz.

10. **Il semiperiodo scende a pochi millisecondi. Che cosa vedi?**

    - A. Lampi rapidissimi ma ben distinti.
    - B. Il LED spento.
    - C. Il LED più luminoso di quando è acceso fisso.
    - D. Il LED acceso fisso, con luminosità ridotta.

## Esercizi pratici

1. **Barra al contrario.** Modifica l'esempio 05_01 perché i LED si accendano partendo dal rosso. Basta cambiare l'array dei pin?
2. **Cinque livelli.** Estendi la barra a quattro LED con soglie 819, 1638, 2457 e 3276. Quali righe del programma devi modificare?
3. **Confronto delle mappature.** Aggiungi all'esempio 05_02 una costante `LINEAR_FREQUENCY` che permetta di passare alla mappatura lineare nel semiperiodo. Gira la manopola lentamente nei due casi e descrivi la differenza.
4. **Il limite della vista.** Porta la frequenza massima a 50 Hz (5000 cHz). A quale frequenza smetti di vedere i lampi? Che cosa noti sulla luminosità?

## Soluzioni dell'autovalutazione

1. **C.** 2500 è fra 2048 e 3072: livello 2, verde e giallo accesi.
2. **B.** Con un salto rapido della manopola il livello si aggiorna subito di più passi.
3. **B.** 1000 / (2 · 2) = 250 ms acceso e 250 ms spento.
4. **B.** Il programma è fermo nell'attesa e reagisce alla manopola solo alla fine.
5. **B.** `map()` estende la retta oltre gli estremi: 5000 · 100 / 4095 = 122.
6. **B.** Raddoppiare la frequenza dà la sensazione di "due volte più veloce" in ogni punto della corsa.
7. **B.** Per salire al livello 2 serve almeno 2048 + 40 = 2088: con 2070 il livello resta 1.
8. **C.** 50 000 / 500 = 100 ms di semiperiodo: 100 ms acceso e 100 ms spento, cioè 5 lampi al secondo.
9. **A.** Il semiperiodo vale 525 ms, quindi f = 1000 / (2 · 525) ≈ 0,95 Hz: la metà della corsa dà meno di un decimo della frequenza massima.
10. **D.** È la persistenza della visione, il principio su cui si basa il PWM del capitolo 06.

## Riferimenti

- [Arduino, funzione `map()`](https://docs.arduino.cc/language-reference/en/functions/math/map/)
- [Arduino, esempio Blink Without Delay](https://docs.arduino.cc/built-in-examples/digital/BlinkWithoutDelay/)
- [Epilepsy Foundation, epilessia fotosensibile](https://www.epilepsy.com/what-is-epilepsy/seizure-triggers/photosensitivity)

## Navigazione del corso

- [📑 Indice generale](../README.md)
- [📂 Indice dell'esercitazione](README.md)
- [⬅️ Guida precedente](04-Soglia-regolabile-e-isteresi.md)
- [➡️ Guida successiva](../06-Output-analogici-e-DAC/01-Uscite-analogiche-PWM-e-DAC.md)
