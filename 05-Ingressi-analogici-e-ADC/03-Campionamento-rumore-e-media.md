# Campionamento, rumore e media

## Obiettivi e prerequisiti

Prerequisiti: guide 01–02, somma, divisione intera e temporizzazioni dell'esercitazione 04. Imparerai a definire un intervallo di campionamento, osservare la variabilità e calcolare una media senza inserire un'attesa per ciascun campione dentro un ciclo bloccante.

## Teoria e collegamento con l'architettura

### Un segnale continuo, letture a istanti separati

Il potenziometro può cambiare tensione in qualunque istante; il programma acquisisce soltanto alcuni valori. Con intervallo nominale `T = 20 ms`, la frequenza nominale è `f = 1 / 0,020 s = 50 campioni/s`, cioè 50 Hz. Con 200 ms era 5 Hz.

![Segnale continuo e campioni letti ogni 20 ms](img/05-03-campionamento.svg)

*Figura 1 – il segnale esiste in ogni istante, ma il programma ne conosce solo i valori nei punti campionati. Ciò che accade fra due campioni non viene osservato.*

Sono frequenze di campionamento, non la frequenza del segnale analogico e neppure quella della CPU. Le conversioni, le stampe e le altre operazioni hanno un costo. Il programma aggiorna il riferimento con il tempo osservato: un ritardo sposta i campioni successivi e non genera una raffica di letture per recuperare quelle perse.

L'ADC converte, la CPU accumula i risultati, la RAM conserva somma, conteggio, minimo e massimo. L'esempio non usa un buffer di tutti i campioni e non acquisisce in parallelo tramite DMA.

### Perché il valore non è perfettamente fermo?

Con la manopola immobile, letture reali possono variare per rumore elettrico, alimentazione, contatti e quantizzazione. Una componente variabile può essere ridotta da una media, mentre un errore sistematico resta: se tutte le letture sono troppo alte, anche la media lo sarà.

Non è necessario osservare rumore nel simulatore. Wokwi può offrire un segnale molto stabile: questo permette di provare l'algoritmo, ma non dimostra l'assenza di rumore su hardware.

### Media a blocchi di otto letture

Nell'[esempio completo](esempi/03_01-Media-di-otto-campioni/README.md) si acquisisce un campione ogni 20 ms. Dopo otto letture si stampa la media intera e si ricomincia con un blocco nuovo. È una **media a blocchi non sovrapposti**, non una media mobile aggiornata a ogni campione.

```text
Campioni:   1990 2010 1990 2010 1990 2010 1990 2010
Somma:      16000
Media:      2000
Minimo:     1990
Massimo:    2010
Ultimo:     2010
```

![Otto campioni alternati fra 1990 e 2010 con media, minimo e massimo](img/05-03-rumore-e-media.svg)

*Figura 2 – i campioni del blocco di esempio. La media (2000) sta fra minimo e massimo; l'escursione `massimo − minimo` misura quanto il valore oscilla a manopola ferma.*

L'ultimo valore e la media descrivono informazioni diverse. La prima riga arriva nominalmente a 160 ms dall'avvio: campioni a 20, 40, 60, 80, 100, 120, 140 e 160 ms. Le righe successive arrivano ogni 160 ms nominali, circa 6,25 righe/s. Fra primo e ultimo campione dello stesso blocco passano 140 ms.

![Linea del tempo dei blocchi di otto campioni e delle stampe](img/05-03-media-a-blocchi.svg)

*Figura 3 – blocchi consecutivi senza sovrapposizione: ogni media usa otto campioni nuovi e arriva a 160, 320, 480 ms…*

## Esempi commentati

L'accumulo centrale, eseguito soltanto quando scade il campionamento:

Il flusso del ciclo principale:

```mermaid
flowchart TD
    A([inizio del giro di loop]) --> B{"Trascorsi almeno 20 ms<br/>dall'ultimo campione?"}
    B -- no --> Z["pausa di 1 ms"]
    B -- sì --> C["leggi il campione<br/>aggiorna somma, minimo, massimo"]
    C --> D{"count == 8?"}
    D -- no --> Z
    D -- sì --> E["media = somma / 8<br/>stampa la riga"]
    E --> F["azzera somma e count"]
    F --> Z
    Z --> A
```


```cpp
total += raw;  // total e' long.
count++;
if (count == SAMPLES) {
  const int average = total / SAMPLES;
  // Nel programma completo stampa anche ultimo, minimo e massimo.
  total = 0;
  count = 0;
}
```

```python
total += raw
count += 1
if count == SAMPLES:
    average = total // SAMPLES
    total = 0
    count = 0
```

Il programma completo inizializza minimo e massimo con il **primo campione del blocco**, non con zero. La somma massima per otto codici a 12 bit è `8 × 4095 = 32760`. In C++ usiamo comunque `long` per rendere più ampio l'accumulatore; se cambi numero di campioni o risoluzione, ricontrolla il prodotto massimo.

### Compromesso tra stabilità e ritardo

Una media più lunga può ridurre fluttuazioni casuali ma rallenta la risposta e mescola valori prima e dopo una variazione. Nell'esempio, un singolo impulso può essere attenuato anziché segnalato subito. Non usare la media come protezione universale per eventi rapidi.

Campionare ogni 20 ms è adeguato alla lenta regolazione manuale proposta. Per ricostruire un segnale variabile serve invece una scelta della frequenza in base alla sua banda: il criterio ideale richiede più del doppio della massima frequenza da rappresentare. Componenti oltre metà della frequenza di campionamento possono apparire come frequenze diverse, fenomeno detto **aliasing**. Una media software dopo l'acquisizione non elimina l'aliasing già avvenuto; servono anche condizioni e filtraggio analogico appropriati.

![Aliasing: segnale a 9 Hz campionato a 10 Hz che appare come 1 Hz](img/05-03-aliasing.svg)

*Figura 4 – un segnale a 9 Hz campionato 10 volte al secondo produce gli stessi campioni di un segnale a 1 Hz. Dopo il campionamento i due casi non si distinguono più.*

### Quanto migliora una media? La regola della radice

Se il rumore è **casuale** e i campioni sono **indipendenti** fra loro, la dispersione della media di N campioni si riduce di un fattore `√N` rispetto a quella del singolo campione:

| Campioni N | Riduzione della dispersione | Intervallo fra due medie con T = 20 ms |
| --- | --- | --- |
| 1 | 1 (nessuna) | 20 ms |
| 4 | ÷ 2 | 80 ms |
| 8 | ÷ 2,8 circa | 160 ms |
| 16 | ÷ 4 | 320 ms |
| 64 | ÷ 8 | 1280 ms |

Per **dimezzare** il rumore servono quindi **quattro volte** più campioni, e il tempo di risposta cresce nella stessa proporzione. La regola non vale per disturbi lenti o correlati, come una deriva termica o un'interferenza sincrona con il campionamento. Non vale nemmeno quando il rumore è molto più piccolo di un codice: se tutte le letture sono identiche, la media non aggiunge informazione.

### Tre modi di filtrare: a blocchi, media mobile, esponenziale

La media a blocchi dell'esempio non è l'unica scelta. La figura confronta tre filtri sullo stesso segnale: un **gradino** da 1000 a 3000 codici fra 180 e 200 ms, campionato ogni 20 ms.

![Risposta a un gradino di tre filtri](img/05-03-risposta-dei-filtri.svg)

*Figura 5 – stessi campioni, tre filtri. La media a blocchi aggiorna l'uscita ogni 160 ms; la media mobile la aggiorna a ogni campione e raggiunge il nuovo livello dopo otto campioni; il filtro esponenziale si avvicina al nuovo livello gradualmente.*

Leggendo i valori calcolati per la figura:

- **media a blocchi:** a 320 ms vale 2750, perché il blocco contiene un campione prima del gradino e sette dopo; a 480 ms vale 3000;
- **media mobile di 8:** sale di 250 codici a ogni campione e arriva a 3000 a 340 ms, l'ottavo campione dopo il gradino;
- **filtro esponenziale con α = 1/8:** a 340 ms è a 2313, circa due terzi del salto; a 640 ms è ancora a 2907.

| Filtro | Memoria richiesta | Uscita | Risposta a un gradino |
| --- | --- | --- | --- |
| Media a blocchi di N | somma e contatore | ogni N campioni | dipende da dove cade il gradino nel blocco |
| Media mobile di N | gli ultimi N campioni | a ogni campione | rampa di N campioni |
| Esponenziale (α = 1/2^k) | un solo accumulatore | a ogni campione | avvicinamento graduale, senza un istante di arrivo preciso |

**Media mobile con buffer circolare.** Si conserva la somma degli ultimi N campioni: a ogni nuova lettura si aggiunge il nuovo valore e si toglie quello più vecchio.

```cpp
const int N = 8;
int buffer[N];      // all'avvio: riempilo con la prima lettura
int index = 0;
long sum;           // all'avvio: N volte la prima lettura

// A ogni nuovo campione raw:
sum += raw - buffer[index];
buffer[index] = raw;
index = (index + 1) % N;
const int movingAverage = sum / N;
```

```python
N = 8
buffer = [first] * N      # first: prima lettura
total = first * N
index = 0

# A ogni nuovo campione raw:
total += raw - buffer[index]
buffer[index] = raw
index = (index + 1) % N
moving_average = total // N
```

**Filtro esponenziale con soli interi.** Ogni nuova uscita sposta la precedente di una frazione α della differenza: `y ← y + α × (x − y)`. Con `α = 1/8` si evita la virgola mobile conservando un accumulatore che vale **otto volte** l'uscita:

```cpp
const int SHIFT = 3;   // alfa = 1/8
long acc;              // all'avvio: acc = (long)prima_lettura << SHIFT;

// A ogni nuovo campione raw:
acc += raw - (acc >> SHIFT);
const int filtered = acc >> SHIFT;
```

```python
SHIFT = 3              # alfa = 1/8
acc = first << SHIFT   # first: prima lettura

# A ogni nuovo campione raw:
acc += raw - (acc >> SHIFT)
filtered = acc >> SHIFT
```

L'accumulatore scalato evita un difetto della versione ingenua `y += (x - y) / 8`. Con la divisione intera, quella versione smette di muoversi quando la differenza scende sotto 8 codici e resta lontana dal valore vero. I codici e l'accumulatore sono sempre non negativi, quindi lo scorrimento a destra coincide con una divisione per 8. Una regola utile: il filtro impiega circa `1/α` campioni (qui 8, cioè 160 ms) per coprire due terzi di un salto.

### Il filtro mediano per gli impulsi isolati

Una media “spalma” un singolo valore anomalo sui risultati vicini. La **mediana** di tre campioni consecutivi lo scarta: ordina i tre valori e prende quello centrale.

```cpp
int median3(int a, int b, int c) {
  return max(min(a, b), min(max(a, b), c));
}
```

```python
def median3(a, b, c):
    return sorted((a, b, c))[1]
```

Sulla sequenza `2000, 2000, 3500, 2000, 2000` la mediana su tre campioni restituisce sempre 2000, mentre la media degli stessi tre valori sale a 2500. Il filtro mediano non riduce però il rumore piccolo e continuo come una media: spesso si usa prima della media.

### Tempi regolari: `lastSample = now` oppure `lastSample += SAMPLE_MS`?

Gli esempi aggiornano il riferimento con il tempo osservato (`lastSample = now`). Esiste un'alternativa: avanzare il riferimento di un periodo esatto (`lastSample += SAMPLE_MS`). Supponi che il ciclo resti bloccato 75 ms subito dopo il campione di 100 ms:

| Strategia | Campioni successivi | Effetto |
| --- | --- | --- |
| `lastSample = now` | 175, 195, 215… ms | la griglia si sposta, nessuna raffica; nel lungo periodo si perdono campioni |
| `lastSample += SAMPLE_MS` | 175, 176, 177, poi 180, 200… ms | recupera i campioni persi con una raffica, poi torna sulla griglia originale |

La prima strategia è più semplice e prevedibile; la seconda mantiene esatto il numero medio di campioni al secondo, utile per esempio quando si contano eventi nel tempo. Nessuna delle due recupera **i valori** del segnale nel periodo di blocco: quelli sono persi.

### Il disturbo della rete elettrica a 50 Hz

I cavi lunghi e il corpo umano raccolgono facilmente il disturbo della rete a 50 Hz, cioè con periodo di 20 ms. Campionando **proprio ogni 20 ms**, ogni lettura cade sempre nella stessa fase del disturbo: la sinusoide si trasforma in un **offset costante**, invisibile come rumore ma presente come errore. È un caso particolare di aliasing, con il disturbo ricondotto a 0 Hz.

Al contrario, una media che copre **un periodo intero** di rete con campioni equidistanti (per esempio otto campioni ogni 2,5 ms) somma una sinusoide a 50 Hz su fasi distribuite uniformemente e la annulla. Nella realtà temporizzazioni imprecise e armoniche limitano questo effetto, che rimane comunque un buon criterio per scegliere la durata di una media.

### Dimensionare l'accumulatore

La somma di N codici a 12 bit raggiunge `N × 4095`. Sull'ESP32 un `int` è a 32 bit e contiene somme fino a oltre due miliardi; su una scheda con `int` a 16 bit, come Arduino UNO, il limite è 32767. In quel caso otto campioni (32760) sono al limite e nove trabocca. Per questo l'esempio usa `long`, che rende il codice corretto anche se viene portato su altre schede.

## Buone pratiche e debug

- Non dividere la somma prima che il blocco sia completo.
- Non inserire otto `sleep_ms(20)` consecutivi per costruire il blocco: conserva i dati tra i giri.
- Stampa una riga per blocco, non una riga aggiuntiva in ogni giro del ciclo.
- Se minimo, massimo e media coincidono nel simulatore, il risultato è valido per un ingresso costante.
- Se l'uscita sembra lenta, calcola prima durata del blocco e intervallo di pubblicazione.

## Riepilogo

- La frequenza di campionamento è `1 / T`; ciò che accade fra due campioni non viene osservato.
- Con rumore casuale e indipendente, la media di N campioni riduce la dispersione di `√N` e aumenta il ritardo di N periodi.
- Media a blocchi, media mobile ed esponenziale offrono compromessi diversi fra memoria, frequenza d'uscita e risposta.
- La mediana elimina gli impulsi isolati; la media riduce il rumore continuo.
- Componenti sopra metà della frequenza di campionamento producono aliasing, che nessun filtro software successivo può rimuovere.

## Autovalutazione

1. **Un campione ogni 20 ms corrisponde nominalmente a:**

   - A. 20 Hz.
   - B. 50 Hz.
   - C. 200 Hz.
   - D. 1000 Hz.

2. **Una media di otto letture corregge automaticamente un errore sistematico dell'ADC?**

   - A. Sì, sempre.
   - B. Sì, perché aumenta la tensione di alimentazione.
   - C. No, l'errore comune alle letture può rimanere nella media.
   - D. Solo con un LED verde.

3. **Quando si stampa la prima media dell'esempio?**

   - A. All'avvio, usando sette zeri.
   - B. Dopo il primo campione.
   - C. Dopo un riavvio della console.
   - D. Dopo otto campioni, nominalmente a 160 ms.

4. **Il rumore è casuale e indipendente. Per dimezzarne la dispersione, quanti campioni devi mediare rispetto a uno?**

   - A. 2.
   - B. 4.
   - C. 8.
   - D. 16.

5. **Quale filtro richiede di conservare gli ultimi N campioni?**

   - A. Media a blocchi.
   - B. Media mobile.
   - C. Filtro esponenziale.
   - D. Nessuno dei tre.

6. **Campioni ogni 20 ms un segnale disturbato dalla rete a 50 Hz. Il disturbo appare come:**

   - A. un rumore che oscilla a 50 Hz.
   - B. un rumore a 25 Hz.
   - C. un valore costante che si somma alla misura.
   - D. una saturazione dell'ADC.

## Esercizi pratici

1. **Consegna:** mantieni fermo il potenziometro e osserva dieci blocchi.

   **Risultato atteso:** la media cade fra minimo e massimo di ciascun blocco. Sul dispositivo reale quantifica l'escursione con `massimo − minimo`.

2. **Consegna:** passa da otto a quattro campioni, mantenendo 20 ms.

   **Risultato atteso:** prima riga dopo circa 80 ms, poi circa 12,5 righe/s; cambia il compromesso fra filtraggio e risposta. Aggiorna l'intestazione `media8` in `media4`.

3. **Consegna:** provoca un cambiamento netto del segnale durante un blocco e confronta ultimo valore e media.

   **Risultato atteso:** un blocco può contenere entrambi i livelli; la media descrive quel gruppo, non soltanto il livello corrente. Il primo blocco interamente dopo il cambiamento torna coerente con il nuovo livello.

4. **Consegna:** aggiungi all'esempio della media a blocchi una colonna con il filtro esponenziale (α = 1/8) aggiornato a ogni campione e stampato alla fine del blocco. Esegui un gradino rapido con la manopola.

   **Risultato atteso:** al primo blocco dopo il gradino la media a blocchi può essere già vicina al nuovo valore, mentre l'esponenziale si avvicina gradualmente nei blocchi successivi.

5. **Consegna:** implementa `median3` nei due linguaggi e verificala sulla sequenza `2000, 2000, 3500, 2000, 2000` e su `1000, 2000, 3000`.

   **Risultato atteso:** sempre 2000 nella prima sequenza; 2000 nella seconda, perché la mediana di una rampa è il valore centrale.

6. **Consegna:** sostituisci `lastSample = now` con `lastSample += SAMPLE_MS` e inserisci una sola volta un blocco artificiale di 75 ms dopo il quinto campione. Stampa il tempo di ogni campione.

   **Risultato atteso:** una breve raffica di campioni ravvicinati, poi il ritorno sulla griglia dei multipli di 20 ms. Rimuovi il blocco artificiale al termine.

## Soluzioni dell'autovalutazione

1. **B.** Un secondo contiene cinquanta intervalli da 20 ms.
2. **C.** Ridurre la dispersione e correggere un errore di misura sono obiettivi diversi.
3. **D.** Non vengono inserite letture iniziali fittizie.
4. **B.** La dispersione si riduce con `√N`: `√4 = 2`.
5. **B.** La media mobile toglie dalla somma il campione più vecchio, che quindi va conservato.
6. **C.** Ogni campione cade nella stessa fase del disturbo, che si comporta come un offset.

## Riferimenti

- [ESP-IDF: calibrazione dell'ADC e consigli per ridurre il rumore](https://docs.espressif.com/projects/esp-idf/en/stable/esp32/api-reference/peripherals/adc_calibration.html).
- [MicroPython: `ticks_ms()` e `ticks_diff()`](https://docs.micropython.org/en/latest/library/time.html#time.ticks_diff).
- [Arduino: `millis()`](https://docs.arduino.cc/language-reference/en/functions/time/millis/).

## Navigazione del corso

- [📑 Indice generale](../README.md)
- [📂 Indice dell'esercitazione](README.md)
- [⬅️ Guida precedente](02-Risoluzione-attenuazione-e-misura.md)
- [➡️ Guida successiva](04-Soglia-regolabile-e-isteresi.md)
