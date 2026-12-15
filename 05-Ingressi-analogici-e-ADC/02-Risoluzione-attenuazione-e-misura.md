# Risoluzione, attenuazione e misura

> La guida spiega che cosa rappresenta un codice ADC: risoluzione e LSB, attenuazione e caratteristica reale dell’ESP32. Mostra come esprimere un campione come codice, percentuale e millivolt usando solo numeri interi, e come migliorare la misura con il multimetro e una taratura a due punti.

## Obiettivi e prerequisiti

**Prerequisiti:** [guida 01](01-Potenziometro-e-ADC.md): potenziometro, pin ADC1 e lettura del codice.

Al termine di questa guida saprai:

- calcolare la risoluzione di un ADC e il valore di un LSB;
- spiegare a che cosa serve l'attenuazione e perché 11 dB è la scelta del corso;
- convertire un codice in percentuale e in millivolt usando solo numeri interi;
- distinguere la conversione ideale da quella calibrata;
- tarare la lettura con due misure del multimetro.

## Teoria e collegamento con l'architettura

### Risoluzione e LSB

Un ADC a **n bit** produce 2ⁿ codici diversi. L'ESP32 lavora a 12 bit: 2¹² = 4096 codici, numerati da 0 a 4095.

Il passo fra un codice e il successivo si chiama **LSB** (*Least Significant Bit*, bit meno significativo). Se il fondo scala fosse esattamente 3,3 V:

```text
1 LSB = 3300 mV / 4096 ≈ 0,8 mV
```

Ogni tensione compresa in un gradino largo 0,8 mV dà lo stesso codice. L'operazione si chiama **quantizzazione**, e la differenza fra la tensione vera e quella rappresentata dal codice è l'**errore di quantizzazione**: al massimo 1 LSB con il troncamento, ½ LSB con l'arrotondamento.

![Gradini di un ADC a 3 bit confrontati con la retta ideale, con l'ampiezza di 1 LSB](img/05-02-quantizzazione.svg)

*Figura 1 – quantizzazione con un ADC a 3 bit: la tensione continua diventa una scala a gradini.*

**Risoluzione** e **accuratezza** sono cose diverse. La risoluzione dice quanto è piccolo il gradino; l'accuratezza dice quanto il codice letto è vicino alla tensione vera. L'ESP32 ha gradini da 0,8 mV, ma i suoi errori, descritti più avanti, sono di decine di millivolt. Avere 12 bit non significa misurare al millivolt.

### Attenuazione

Lo stadio di conversione dell'ESP32 lavora con un riferimento interno di circa 1,1 V. Per misurare tensioni più alte, il segnale passa prima da un **attenuatore** programmabile che lo riduce di un fattore noto. L'attenuazione si esprime in decibel (dB): più dB, più il segnale viene ridotto e più ampio è l'intervallo misurabile.

![Intervalli di tensione misurabili per le quattro attenuazioni dell'ESP32](img/05-02-attenuazioni.svg)

*Figura 2 – intervalli raccomandati per ciascuna attenuazione dell'ESP32.*

| Attenuazione | Arduino-ESP32 | MicroPython | Intervallo raccomandato |
| --- | --- | --- | --- |
| 0 dB | `ADC_0db` | `ADC.ATTN_0DB` | 100 – 950 mV |
| 2,5 dB | `ADC_2_5db` | `ADC.ATTN_2_5DB` | 100 – 1250 mV |
| 6 dB | `ADC_6db` | `ADC.ATTN_6DB` | 150 – 1750 mV |
| 11 dB | `ADC_11db` | `ADC.ATTN_11DB` | 150 – 2450 mV, misurabile fino a circa 3100 mV |

Il potenziometro produce tensioni da 0 a 3,3 V, quindi serve 11 dB, l'unica attenuazione che copre quasi tutta la corsa.

- In **Arduino-ESP32** 11 dB è già il valore predefinito: gli esempi del corso non lo impostano.
- In **MicroPython** lo indichiamo sempre nel costruttore, `ADC(Pin(34), atten=ADC.ATTN_11DB)`, perché il predefinito dipende dal firmware.

**Regola pratica:** scegli l'attenuazione più bassa il cui intervallo contiene tutto il segnale. Un sensore che non supera 0,8 V userebbe meglio i codici con 0 dB.

### La caratteristica reale dell'ESP32

In teoria il codice cresce in modo perfettamente proporzionale alla tensione. L'ADC dell'ESP32 si discosta da questa retta in tre modi:

- **Zona morta in basso.** Sotto circa 100–150 mV il codice resta a 0.
- **Saturazione in alto.** Sopra circa 3,1 V il codice resta a 4095.
- **Non linearità.** In mezzo la curva non è una retta perfetta: lo scostamento può arrivare a qualche decina di millivolt.

![Caratteristica ideale e reale dell'ADC, con zona morta e saturazione](img/05-02-caratteristica-reale.svg)

*Figura 3 – andamento indicativo: la forma esatta cambia da chip a chip.*

Ci sono poi errori di **offset**, uno spostamento costante della curva, e di **guadagno**, una pendenza diversa da quella ideale. Ogni chip ESP32 ha i propri. In fabbrica Espressif misura alcuni parametri e li scrive nella memoria eFuse del chip: le funzioni calibrate li usano per correggere la lettura.

### Tre modi di esprimere lo stesso campione

Lo stesso codice si può presentare in tre modi.

**1. Percentuale della scala.** Utile per una manopola, perché non pretende di essere una misura:

```cpp
long percent = (long)code * 100 / 4095;      // 0..100
```

**2. Millivolt ideali.** È una proporzione che presuppone che 4095 corrisponda a 3300 mV e che la curva sia una retta:

```cpp
long idealMv = (long)code * 3300 / 4095;     // ipotesi: retta ideale
```

**3. Millivolt calibrati.** La piattaforma applica la calibrazione di fabbrica:

```cpp
uint32_t mv = analogReadMilliVolts(34);      // Arduino-ESP32
```

```python
mv = pot.read_uv() // 1000                   # MicroPython: microvolt → millivolt
```

`analogReadMilliVolts()` e `read_uv()` eseguono una **nuova conversione**: non trasformano il codice letto un istante prima. Sono più vicine alla tensione vera dei millivolt ideali, ma non sono uno strumento di misura certificato.

### Aritmetica intera

Gli esempi usano solo numeri interi, per tre motivi:

- **sono esatti e ripetibili:** lo stesso codice dà sempre lo stesso risultato in C++ e in MicroPython;
- **sono veloci** anche su microcontrollori senza unità in virgola mobile;
- **evitano false precisioni:** stampare 1649,8901 mV quando l'errore è di decine di millivolt sarebbe fuorviante.

Due accorgimenti rendono il calcolo corretto:

- **Moltiplica prima, dividi dopo.** `code / 4095 * 100` vale quasi sempre 0, perché la divisione intera tronca. `code * 100 / 4095` è corretto.
- **Usa un tipo abbastanza grande.** `4095 * 3300` vale 13 513 500. Sull'ESP32 un `int` ha 32 bit e basta, ma scrivere `(long)code` rende il codice portabile anche su schede con `int` a 16 bit. In MicroPython gli interi non hanno limite.

La divisione intera **tronca** verso zero. Per **arrotondare** si aggiunge metà del divisore prima di dividere:

```cpp
long percentRounded = ((long)code * 100 + 2047) / 4095;   // 2047 ≈ 4095 / 2
```

In MicroPython si usa `//` per la divisione intera: `/` darebbe un numero decimale.

### Misurare con il multimetro

Per sapere quanto è accurata la lettura serve un riferimento esterno: un multimetro digitale.

![Multimetro collegato fra il cursore del potenziometro e GND](img/05-02-misura-con-multimetro.svg)

*Figura 4 – il multimetro misura la stessa tensione che arriva al pin D34.*

1. Imposta il multimetro su **V in continua** (simbolo V⎓), portata 20 V o automatica.
2. Puntale **nero** su GND, puntale **rosso** sul cursore, cioè sul filo che va a D34.
3. Leggi il multimetro e, nello stesso momento, il valore stampato dal programma.

Il multimetro ha una resistenza interna di circa 10 MΩ: non disturba un partitore da 10 kΩ.

### Taratura a due punti

Se la curva reale è quasi una retta, bastano **due misure** per correggerla: due coppie (codice letto, tensione del multimetro). La retta che passa per i due punti converte qualsiasi codice compreso fra essi:

```text
mV = MV1 + (codice − C1) · (MV2 − MV1) / (C2 − C1)
```

![Retta di taratura per due punti, con la zona verificata e un esempio di lettura](img/05-02-taratura-a-due-punti.svg)

*Figura 5 – taratura a due punti con valori ipotetici: un codice 1500 corrisponde a 1258 mV.*

Con i punti della figura, C1 = 560 → MV1 = 500 mV e C2 = 2420 → MV2 = 2000 mV:

```text
mV = 500 + (1500 − 560) · (2000 − 500) / (2420 − 560)
   = 500 + 940 · 1500 / 1860
   = 500 + 758 = 1258 mV
```

Alcune regole per una buona taratura:

- **Scegli punti lontani** fra loro e fuori dalle zone morta e di saturazione, per esempio intorno a 0,5 V e 2,0 V.
- **Usa la media di molti campioni** per il codice, non una lettura singola (vedi [guida 03](03-Campionamento-rumore-e-filtri.md)).
- **Fidati solo dell'intervallo tarato.** Fuori dai due punti la retta è un'estrapolazione, non verificata.
- **Le costanti valgono per una scheda.** Se cambi ESP32 devi ripetere la taratura.

L'[esercizio 01](esercizi/01-Voltmetro-con-taratura/README.md) ti guida a costruire un voltmetro tarato.

## Esempi commentati

L'[esempio 02_01](esempi/02_01-Codice-percentuale-e-millivolt/README.md) stampa ogni 500 ms una riga con quattro colonne. Le prime tre dipendono solo dal codice; l'ultima, indicata qui con `…`, dipende dalla scheda:

```text
codice,percentuale,mV_ideali,mV_calibrati
2047,49,1649,…
```

Il cuore del programma C++:

```cpp
const int code = analogRead(POT_PIN);
const long percent = (long)code * 100 / 4095;
const long idealMv = (long)code * 3300 / 4095;
const uint32_t calibratedMv = analogReadMilliVolts(POT_PIN);
```

E in MicroPython:

```python
code = pot.read_u16() >> 4
percent = code * 100 // 4095
ideal_mv = code * 3300 // 4095
print(code, percent, ideal_mv, calibrated_mv(), sep=',')
```

La funzione `calibrated_mv()` restituisce −1 se il firmware è troppo vecchio per avere `read_uv()`: il programma non si blocca e il valore impossibile segnala il problema.

Sulla scheda reale le ultime due colonne differiscono: di quanto dipende dal chip. Confrontale con il multimetro per capire quale delle due è più vicina alla tensione vera. In Wokwi l'ADC è ideale, quindi i due valori in millivolt coincidono o quasi.

## Buone pratiche e debug

- **Non chiamare "tensione" un codice.** Nelle stampe e nelle variabili usa nomi chiari: `code`, `percent`, `idealMv`, `calibratedMv`.
- **Dichiara le ipotesi.** "mV ideali" significa che il calcolo presuppone un fondo scala di 3300 mV.
- **Annota scheda e firmware** accanto alle misure: un'altra ESP32 può dare valori diversi.
- **Percentuale sempre a 0 o 100?** Hai probabilmente diviso prima di moltiplicare.
- **Numeri negativi o enormi in C++?** Controlla l'overflow e i tipi delle variabili.
- **Millivolt calibrati a −1 in MicroPython?** Il firmware non ha `read_uv()`: aggiornalo.

## Autovalutazione

1. **Quanti codici produce un ADC a 10 bit?**

   - A. 10.
   - B. 1000.
   - C. 1024.
   - D. 4096.

2. **Perché gli esempi C++ non impostano l'attenuazione?**

   - A. Perché l'ESP32 non ha attenuatore.
   - B. Perché 11 dB è già il valore predefinito di Arduino-ESP32.
   - C. Perché l'attenuazione si imposta solo in MicroPython.
   - D. Perché il potenziometro non ne ha bisogno.

3. **Quale espressione C++ calcola correttamente la percentuale?**

   - A. `code / 4095 * 100`
   - B. `(long)code * 100 / 4095`
   - C. `code * 4095 / 100`
   - D. `100 / code * 4095`

4. **Un sensore produce al massimo 0,8 V. Quale attenuazione usa meglio i codici?**

   - A. 0 dB.
   - B. 6 dB.
   - C. 11 dB.
   - D. È indifferente.

5. **Con i punti della figura 5, quanti millivolt corrispondono al codice 2420?**

   - A. 1500.
   - B. 1950.
   - C. 2000.
   - D. 2420.

6. **Un ADC ha 12 bit. Si può concludere che misura con un errore inferiore al millivolt?**

   - A. Sì, perché 1 LSB vale circa 0,8 mV.
   - B. No: la risoluzione non dice nulla sugli errori di offset, guadagno e linearità.
   - C. Sì, ma solo con attenuazione 0 dB.
   - D. Sì, se si usa `analogReadMilliVolts()`.

7. **Con 12 bit e un fondo scala di 3300 mV, quanto vale circa 1 LSB?**

   - A. 0,8 mV.
   - B. 3,3 mV.
   - C. 1 mV.
   - D. 12 mV.

8. **Quanti millivolt ideali stampa `(long)code * 3300 / 4095` con il codice 2047?**

   - A. 1650.
   - B. 2047.
   - C. 1649.
   - D. 1648.

9. **Che cosa fa `analogReadMilliVolts(34)`?**

   - A. Converte in millivolt il codice letto dall'ultima `analogRead()`.
   - B. Esegue una nuova conversione e la corregge con la calibrazione di fabbrica.
   - C. Imposta l'attenuazione a 11 dB.
   - D. Restituisce la tensione con la precisione di uno strumento certificato.

10. **Hai tarato la lettura con due punti a circa 0,5 V e 2,0 V. Quanto ti puoi fidare della stima a 3,2 V?**

    - A. Come all'interno dell'intervallo, perché la retta vale ovunque.
    - B. Di più, perché lontano dai punti l'errore si riduce.
    - C. Basta passare a 0 dB per renderla affidabile.
    - D. Poco: è un'estrapolazione non verificata e a 3,2 V l'ADC è già in saturazione.

## Esercizi pratici

1. **Arrotondamento.** Modifica l'esempio 02_01 perché la percentuale sia arrotondata invece che troncata. Verifica che il codice 2047 dia 50 invece di 49.
2. **Confronto con il multimetro.** Sulla scheda reale, per cinque posizioni della manopola, annota i millivolt ideali, i millivolt calibrati e la lettura del multimetro. Calcola per ogni riga i due errori e indica quale colonna è più affidabile.
3. **Zona morta.** Porta lentamente la manopola dall'estremo GND verso l'alto e annota la tensione del multimetro quando il codice smette di essere 0. Ripeti all'estremo opposto per 4095.
4. **Taratura su carta.** Con le misure dell'esercizio 2 scegli due punti, scrivi la retta di taratura e calcola la tensione stimata per le altre tre posizioni. Confronta con il multimetro.

## Soluzioni dell'autovalutazione

1. **C.** 2¹⁰ = 1024 codici, da 0 a 1023.
2. **B.** In Arduino-ESP32 ogni pin ADC parte con 11 dB.
3. **B.** Prima si moltiplica, poi si divide; con `(long)` il prodotto non rischia l'overflow.
4. **A.** 0 dB copre fino a circa 950 mV e usa tutti i codici per l'intervallo utile.
5. **C.** 2420 è proprio il secondo punto di taratura, a cui corrispondono 2000 mV.
6. **B.** La risoluzione è la dimensione del gradino; l'accuratezza dipende dagli errori del convertitore.
7. **A.** 3300 mV / 4096 ≈ 0,8 mV.
8. **C.** 2047 · 3300 / 4095 ≈ 1649,6, ma la divisione intera tronca: 1649.
9. **B.** È una nuova conversione corretta con i parametri scritti negli eFuse; è più vicina alla tensione vera dei millivolt ideali, ma non è uno strumento certificato.
10. **D.** La retta è verificata solo fra i due punti; sopra circa 3,1 V il codice resta comunque a 4095.

## Riferimenti

- [Espressif, ESP-IDF: ADC oneshot e attenuazioni per ESP32](https://docs.espressif.com/projects/esp-idf/en/stable/esp32/api-reference/peripherals/adc_oneshot.html)
- [Espressif, ESP-IDF: calibrazione dell'ADC](https://docs.espressif.com/projects/esp-idf/en/stable/esp32/api-reference/peripherals/adc_calibration.html)
- [Arduino-ESP32: `analogReadMilliVolts()` e attenuazioni](https://docs.espressif.com/projects/arduino-esp32/en/latest/api/adc.html)
- [MicroPython: classe `machine.ADC`](https://docs.micropython.org/en/latest/library/machine.ADC.html)

## Navigazione del corso

- [📑 Indice generale](../README.md)
- [📂 Indice dell'esercitazione](README.md)
- [⬅️ Guida precedente](01-Potenziometro-e-ADC.md)
- [➡️ Guida successiva](03-Campionamento-rumore-e-filtri.md)
