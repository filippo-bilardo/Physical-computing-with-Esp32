# Campionamento, rumore e filtri

> Ogni lettura analogica è una fotografia del segnale. La guida tratta il campionamento a intervalli regolari e la scelta del periodo, l’origine del rumore e tre filtri numerici (media a blocchi, media mobile, filtro esponenziale), confrontati per quanto riducono il rumore e per quanto ritardano la risposta.

## Obiettivi e prerequisiti

**Prerequisiti:** guide [01](01-Potenziometro-e-ADC.md) e [02](02-Risoluzione-attenuazione-e-misura.md); temporizzazioni non bloccanti del capitolo 04.

Al termine di questa guida saprai:

- campionare un segnale a intervalli regolari e capire quando basta `delay()` e quando serve `millis()`;
- scegliere un periodo di campionamento adeguato;
- riconoscere le cause del rumore nelle letture analogiche;
- realizzare in C++ e MicroPython la media a blocchi, la media mobile e il filtro esponenziale;
- confrontare i filtri secondo due criteri: quanto riducono il rumore e quanto ritardano la risposta.

## Teoria e collegamento con l'architettura

### Campionare: fotografie del segnale

L'ADC non osserva il segnale in modo continuo: ne scatta una "fotografia" ogni volta che il programma chiama `analogRead()` o `read_u16()`. Ogni fotografia è un **campione**. L'intervallo fra due campioni è il **periodo di campionamento** T; il suo inverso è la **frequenza di campionamento** f = 1/T.

![Segnale continuo e campioni presi ogni 20 ms](img/05-03-campionamento.svg)

*Figura 1 – il programma conosce solo i punti blu: tutto ciò che accade fra due campioni gli sfugge.*

Con T = 20 ms si ottengono 50 campioni al secondo. Per una manopola girata a mano sono più che sufficienti: anche un movimento rapido dura qualche decimo di secondo.

### Quanto spesso campionare

Il **teorema del campionamento** (Nyquist-Shannon) stabilisce che, per non perdere informazioni, bisogna campionare a una frequenza **più che doppia** della componente più veloce del segnale. Se si campiona troppo lentamente, una variazione rapida può apparire come una variazione lenta che non esiste: è l'**aliasing**.

Nella pratica:

| Segnale | Variazioni tipiche | Periodo di campionamento ragionevole |
| --- | --- | --- |
| Manopola girata a mano | pochi hertz | 10 – 50 ms |
| Temperatura di una stanza | minuti | 1 – 10 s |
| Suono (voce) | migliaia di hertz | decine di microsecondi: serve un'acquisizione hardware |

Campionare molto più del necessario non è gratis: consuma tempo di CPU e produce dati che qualcuno deve elaborare. Un buon compromesso è 5–10 volte la frequenza più alta che interessa.

### Campionare a intervalli regolari

Se il programma deve solo leggere ed elaborare i campioni, il modo più semplice è un'attesa alla fine del ciclo:

```cpp
const unsigned long SAMPLE_MS = 20;

void loop() {
  int raw = analogRead(POT_PIN);
  // ... elabora e stampa il campione ...
  delay(SAMPLE_MS);
}
```

Il periodo reale è `SAMPLE_MS` più il tempo di lettura, calcolo e stampa: qualche frazione di millisecondo in più per ogni giro. Per una manopola non conta, ed è la soluzione usata negli esempi da 01_01 a 05_01.

`delay()` diventa un problema quando il programma deve fare **più cose con ritmi diversi**, per esempio campionare ogni 20 ms e far lampeggiare un LED con un periodo che cambia. In quel caso si usa lo schema del capitolo 04, con `millis()`:

```cpp
if (now - lastSample >= SAMPLE_MS) {
  lastSample = now;
  int raw = analogRead(POT_PIN);
  // ... elabora il campione ...
}
```

Lo vedrai nell'esempio del lampeggio della [guida 05](05-Dal-potenziometro-alle-uscite.md).

### Da dove viene il rumore

Sulla scheda reale, a manopola ferma, il codice oscilla. Le cause principali sono:

- **rumore interno del convertitore**, in particolare sull'ESP32;
- **disturbi dell'alimentazione:** la tensione a 3,3 V ha piccole ondulazioni dovute al regolatore e all'USB;
- **attività della radio:** quando il Wi-Fi trasmette, assorbe picchi di corrente;
- **fili lunghi e breadboard,** che fanno da antenne e captano, tra l'altro, i 50 Hz della rete elettrica.

In Wokwi il rumore non c'è: l'ADC simulato è ideale. Per questo l'esempio di questa guida ha un'opzione che aggiunge un **rumore di prova** pseudocasuale.

![Campioni rumorosi attorno a 2000 e la loro media mobile](img/05-03-rumore-e-media.svg)

*Figura 2 – campioni con rumore di ±40 codici (dati simulati) e la loro media mobile di 8 campioni.*

### L'idea della media

Il rumore è in parte casuale: a volte spinge il valore in su, a volte in giù. Facendo la media di N campioni le oscillazioni si compensano. Se il rumore dei campioni è indipendente, la sua ampiezza tipica (deviazione standard) si riduce di un fattore **√N**:

| N | Riduzione del rumore |
| --- | --- |
| 4 | 2 volte |
| 8 | circa 2,8 volte |
| 16 | 4 volte |
| 64 | 8 volte |

Raddoppiare N migliora sempre meno, e aumenta il ritardo. Inoltre la media non corregge gli errori sistematici della guida 02: l'offset resta offset.

### Filtro 1: media a blocchi

Si sommano N campioni e, quando il blocco è completo, si stampa la media e si riparte da zero:

```cpp
total += analogRead(POT_PIN);
count++;
if (count == SAMPLES) {
  long average = total / SAMPLES;
  total = 0;
  count = 0;
  // usa average
}
```

È il filtro più semplice e produce **un risultato ogni N campioni**: con 16 campioni ogni 10 ms, un valore ogni 160 ms. È adatto quando serve un numero stabile da leggere o registrare, come nel voltmetro dell'[esercizio 01](esercizi/01-Voltmetro-con-taratura/README.md).

### Filtro 2: media mobile

La **media mobile** produce un risultato a **ogni** campione: la media degli ultimi N. Gli ultimi campioni stanno in un **buffer circolare**, un array in cui l'indice torna a zero dopo l'ultima posizione.

![Buffer circolare di 8 campioni con l'indice del campione più vecchio](img/05-03-buffer-circolare.svg)

*Figura 3 – il campione nuovo prende il posto del più vecchio; la somma si aggiorna con due operazioni.*

```cpp
sum += raw - window[slot];     // aggiungi il nuovo, togli il vecchio
window[slot] = raw;
slot = (slot + 1) % N;         // l'indice gira: 0, 1, ..., 7, 0, 1, ...
int average = sum / N;
```

Non serve risommare tutto il buffer: la somma corrente si aggiorna aggiungendo il campione che entra e togliendo quello che esce.

All'avvio il buffer è vuoto. Gli esempi lo riempiono con il primo campione, così la prima media è già sensata; se partisse da zeri, le prime medie salirebbero lentamente da 0.

### Filtro 3: filtro esponenziale

Il **filtro esponenziale** (EMA, *Exponential Moving Average*) ricorda un solo valore, `y`, e a ogni campione `x` lo avvicina un po' al nuovo dato:

```text
y = y + α · (x − y)        con 0 < α ≤ 1
```

Con α = 1/8 ogni campione corregge `y` di un ottavo della differenza. Non serve un buffer, e un α piccolo filtra di più ma risponde più lentamente.

Per evitare i numeri decimali, gli esempi conservano `y` moltiplicato per 8 in un **accumulatore** e usano gli spostamenti di bit (`>> 3` divide per 8):

```cpp
acc += raw - (acc >> 3);   // acc vale circa 8 · y
int filtered = acc >> 3;
```

Senza l'accumulatore, con soli interi, `y` si fermerebbe sempre un po' prima del valore vero, perché le correzioni più piccole di 1 verrebbero troncate a zero.

### Confronto: rumore contro ritardo

Ogni filtro paga la riduzione del rumore con un **ritardo**. Per vederlo si applica un **gradino**: la manopola passa di colpo da un valore a un altro.

![Risposta di media mobile ed esponenziale a un gradino da 1000 a 3000](img/05-03-risposta-al-gradino.svg)

*Figura 4 – risposta al gradino calcolata simulando l'esempio 03_01, con un campione ogni 20 ms.*

- La **media mobile** sale in linea retta e arriva al valore nuovo dopo esattamente N campioni: 8 × 20 ms = 160 ms.
- L'**esponenziale** reagisce subito ma si avvicina al valore finale sempre più lentamente: dopo 8 campioni ha percorso circa due terzi del salto (2313 su 3000, partendo da 1000).

Nella stessa simulazione, con un rumore di prova di ±40 codici, la dispersione dei campioni (deviazione standard) è scesa da circa 20 codici a circa 5 con entrambi i filtri.

| Filtro | Memoria | Risultati | Comportamento |
| --- | --- | --- | --- |
| Media a blocchi | 2 variabili | uno ogni N campioni | semplice, valore stabile da leggere |
| Media mobile | N campioni + somma | uno per campione | ritardo fisso di N campioni |
| Esponenziale | 1 accumulatore | uno per campione | leggerissimo, si regola con α |

### Osservare i filtri con un grafico

L'esempio stampa righe nel formato `nome:valore,nome:valore`, che il **Serial Plotter** di Arduino IDE 2 (menu *Strumenti*) riconosce: ogni nome diventa una linea colorata. In Thonny il menu *Visualizza → Plotter* mostra i numeri di ogni riga come curve. Su un grafico i filtri si capiscono meglio che su una colonna di numeri.

## Esempi commentati

L'[esempio 03_01](esempi/03_01-Media-mobile-ed-esponenziale/README.md) applica i due filtri agli stessi campioni, presi ogni 20 ms, e stampa:

```text
grezzo:3000,media_mobile:1500,esponenziale:1468
```

La costante `TEST_NOISE` aggiunge un rumore pseudocasuale di ±40 codici. In Wokwi mettila a `true` (`True` in MicroPython): senza rumore i tre valori coincidono a manopola ferma e il confronto non mostra nulla. Sulla scheda reale lasciala a `false`, perché il rumore c'è già.

Un dettaglio C++ da notare:

```cpp
const int noisy = raw + testNoise();   // una sola chiamata
raw = constrain(noisy, 0, 4095);
```

In Arduino `constrain` è una **macro** che può valutare il primo argomento più volte. Scrivendo `constrain(raw + testNoise(), 0, 4095)` la funzione verrebbe chiamata due o tre volte, con numeri diversi. Calcolare prima il valore evita il problema.

## Buone pratiche e debug

- **Stampa meno spesso di quanto campioni,** se serve: con un contatore puoi stampare un campione su 10.
- **Non stampare a ogni campione** se non serve: a 115200 baud una riga di 50 caratteri richiede circa 4 ms.
- **Inizializza i filtri** con il primo campione, non con zero.
- **Controlla le dimensioni:** la somma di 8 campioni arriva a 8 × 4095 = 32 760; in C++ usa `long` per sicurezza.
- **Prova con un gradino:** gira la manopola di colpo e osserva quanti campioni servono al filtro per seguire il cambiamento.
- **Ricorda il ritardo:** un filtro troppo forte rende l'interfaccia "molle"; per una manopola 8 campioni a 20 ms sono un buon punto di partenza.

## Autovalutazione

1. **Il programma campiona ogni 20 ms. Qual è la frequenza di campionamento?**

   - A. 20 Hz.
   - B. 50 Hz.
   - C. 200 Hz.
   - D. 0,02 Hz.

2. **Per ridurre di 4 volte il rumore casuale con una media, quanti campioni servono?**

   - A. 4.
   - B. 8.
   - C. 16.
   - D. 64.

3. **Con la media mobile di 8 campioni presi ogni 20 ms, dopo quanto tempo la media raggiunge il nuovo valore di un gradino?**

   - A. 20 ms.
   - B. 80 ms.
   - C. 160 ms.
   - D. Mai del tutto.

4. **Quale filtro non richiede un array?**

   - A. La media mobile.
   - B. Il filtro esponenziale.
   - C. Entrambi richiedono un array.
   - D. Nessuno dei due.

5. **Perché in Wokwi l'esempio 03_01 offre un rumore di prova?**

   - A. Perché il simulatore ha un ADC ideale, senza rumore.
   - B. Perché Wokwi non supporta l'ADC.
   - C. Perché il filtro funziona solo con il rumore.
   - D. Perché il rumore aumenta la precisione.

6. **Una media riduce l'errore di offset dell'ADC?**

   - A. Sì, sempre.
   - B. Sì, se N è maggiore di 16.
   - C. No: l'offset è un errore sistematico, uguale in tutti i campioni.
   - D. Solo con il filtro esponenziale.

7. **La componente più veloce di un segnale varia a 10 Hz. Secondo il teorema del campionamento, quale frequenza di campionamento serve?**

   - A. Esattamente 10 Hz.
   - B. Almeno 5 Hz.
   - C. Più di 20 Hz.
   - D. Qualsiasi, se poi si filtra con una media.

8. **Una media a blocchi usa 16 campioni presi ogni 10 ms. Ogni quanto produce un risultato?**

   - A. Ogni 10 ms.
   - B. Ogni 160 ms.
   - C. Ogni 16 ms.
   - D. Ogni 1,6 s.

9. **Nel filtro esponenziale con soli interi, perché gli esempi conservano `y` moltiplicato per 8 nell'accumulatore `acc`?**

   - A. Per memorizzare gli ultimi 8 campioni.
   - B. Per evitare l'overflow della somma.
   - C. Per rendere α più grande.
   - D. Perché senza, le correzioni più piccole di 1 verrebbero troncate a zero e `y` si fermerebbe prima del valore vero.

10. **Perché l'esempio 03_01 calcola `noisy = raw + testNoise()` prima di chiamare `constrain()`?**

    - A. `constrain` è una macro che può valutare l'argomento più volte, chiamando `testNoise()` con risultati diversi.
    - B. `constrain` non accetta espressioni come argomento.
    - C. Così il programma è più veloce.
    - D. In MicroPython `constrain` non esiste.

## Esercizi pratici

1. **Cambia N.** Porta la media mobile a 16 campioni. Con il rumore di prova attivo, osserva nel plotter quanto si riduce l'oscillazione e quanto aumenta il ritardo dopo un gradino.
2. **Cambia α.** Porta `SHIFT` a 2 (α = 1/4) e poi a 4 (α = 1/16). Descrivi l'effetto su rumore e reattività.
3. **Media a blocchi.** Aggiungi all'esempio una terza colonna `blocchi` che stampi la media di 16 campioni. Quante volte al secondo cambia il valore?
4. **Misura il rumore reale.** Sulla scheda reale, a manopola ferma, annota per 50 righe il minimo e il massimo dei tre valori. Calcola l'escursione di ciascuno e confronta con le previsioni della regola √N.

## Soluzioni dell'autovalutazione

1. **B.** f = 1 / 0,020 s = 50 Hz.
2. **C.** La riduzione è √N: √16 = 4.
3. **C.** La media mobile esce dal transitorio dopo N campioni: 8 × 20 ms.
4. **B.** L'esponenziale conserva un solo valore, l'accumulatore.
5. **A.** Senza rumore i tre valori coinciderebbero e il confronto non mostrerebbe nulla.
6. **C.** La media riduce solo la parte casuale; per l'offset serve la taratura della guida 02.
7. **C.** Serve una frequenza più che doppia della componente più veloce; in pratica conviene 5–10 volte, cioè 50–100 Hz.
8. **B.** Un risultato ogni blocco completo: 16 × 10 ms = 160 ms.
9. **D.** L'accumulatore conserva le frazioni che la divisione intera perderebbe.
10. **A.** Calcolando prima il valore, `testNoise()` viene chiamata una sola volta.

## Riferimenti

- [Arduino, uso del Serial Plotter in Arduino IDE 2](https://docs.arduino.cc/software/ide-v2/tutorials/ide-v2-serial-plotter/)
- [Espressif, ESP-IDF: rumore dell'ADC e tecniche di riduzione](https://docs.espressif.com/projects/esp-idf/en/stable/esp32/api-reference/peripherals/adc_calibration.html)
- [Thonny, ambiente MicroPython con plotter](https://thonny.org/)

## Navigazione del corso

- [📑 Indice generale](../README.md)
- [📂 Indice dell'esercitazione](README.md)
- [⬅️ Guida precedente](02-Risoluzione-attenuazione-e-misura.md)
- [➡️ Guida successiva](04-Soglia-regolabile-e-isteresi.md)
