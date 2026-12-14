# Risoluzione, attenuazione e misura

## Obiettivi e prerequisiti

Prerequisiti: guida 01, proporzioni e divisione intera. Distinguerai quantità di codici, intervallo di tensione, accuratezza e calibrazione; convertirai il codice in una percentuale dichiarandone il significato.

## Teoria e collegamento con l'architettura

### Risoluzione: quanti codici posso rappresentare?

Con N bit si rappresentano `2^N` codici, da 0 a `2^N − 1`. Un ADC a 12 bit dispone quindi di 4096 codici, da 0 a 4095. Un'uscita software larga 16 bit non dimostra che l'hardware distingua 65536 livelli fisici.

![Gradini di quantizzazione di un ADC ideale a 3 bit](img/05-02-quantizzazione.svg)

*Figura 1 – quantizzazione di un ADC ideale a 3 bit. A ogni gradino corrisponde un intervallo di tensioni che produce lo stesso codice; con 12 bit i gradini sono 4096 e molto più stretti.*

| Grandezza | Esempio | Significato |
| --- | --- | --- |
| Risoluzione hardware impostata | 12 bit | Quantizzazione della conversione |
| Scala comune del corso | 0–4095 | Codice usato nei confronti |
| Risultato `read_u16()` | 0–65535 | Rappresentazione riscalata dell'API |
| Percentuale del codice | 0–100 | Trasformazione numerica per l'interfaccia |
| Tensione | mV o V | Grandezza fisica da misurare o calibrare |

Le stesse grandezze, nell'ordine in cui il programma le produce:

```mermaid
flowchart LR
    A["Tensione al cursore<br/>(V)"] --> B["ADC a 12 bit<br/>attenuazione 11 dB"]
    B --> C["C++: analogRead()<br/>0…4095"]
    B --> D["MicroPython: read_u16()<br/>0…65535"]
    D -->|"// 16"| E["Scala comune<br/>0…4095"]
    C --> E
    E -->|"× 100 // 4095"| F["Percentuale del codice<br/>0…100"]
    A -.->|"analogReadMilliVolts() / read_uv()"| G["Tensione calibrata<br/>mV, con limiti di validità"]
```

Per un convertitore **ideale** con intervallo di 3,3 V, un passo a 12 bit sarebbe circa `3,3 / 4096 ≈ 0,806 mV`. È un esempio teorico di quantizzazione, non una specifica di accuratezza dell'ESP32. Rumore, non linearità e variazioni del riferimento possono incidere più di un singolo codice.

### Attenuazione: quale intervallo posso acquisire?

L'attenuazione riduce il segnale visto dallo stadio di conversione. Negli esempi selezioniamo 11 dB: `ADC_11db` in Arduino-ESP32 e `ADC.ATTN_11DB` in MicroPython. Le due opzioni indicano la configurazione, non un fattore da applicare come semplice moltiplicazione ai codici.

L'intervallo utilizzabile dipende da chip, firmware e condizioni di misura; non coincide automaticamente con 0–3,3 V. Vicino agli estremi possono comparire zone poco lineari e saturazione. Le documentazioni Arduino e MicroPython riportano intervalli caratterizzati diversi: usa il riferimento della toolchain effettiva e verifica il comportamento reale. Non assumere `4095 = 3,3 V` e non usare `raw * 3.3 / 4095` come voltmetro calibrato.

L'alimentazione a 3V3 mantiene il potenziometro entro il livello previsto dal circuito, ma non garantisce che l'ADC misuri linearmente tutta la corsa. Un codice fermo al massimo mentre il multimetro mostra ancora variazioni è un indizio di saturazione.

![Caratteristica qualitativa codice-tensione con zone poco lineari e saturazione](img/05-02-caratteristica-adc.svg)

*Figura 2 – andamento qualitativo, non in scala, del codice in funzione della tensione. Vicino agli estremi la risposta si scosta dalla retta; oltre la saturazione la tensione cresce ma il codice resta 4095.*

### Le quattro attenuazioni

L'ESP32 classico offre quattro livelli di attenuazione. Più l'attenuazione è alta, più l'intervallo di tensione acquisibile è ampio; ma gli stessi 4096 codici si distribuiscono su più millivolt, e agli estremi la risposta tende a essere meno accurata.

| Arduino-ESP32 | MicroPython | Intervallo indicato dalla documentazione MicroPython | Intervallo indicato dalla documentazione Arduino-ESP32 |
| --- | --- | --- | --- |
| `ADC_0db` | `ADC.ATTN_0DB` | 100 – 950 mV | 100 – 950 mV |
| `ADC_2_5db` | `ADC.ATTN_2_5DB` | 100 – 1250 mV | 100 – 1250 mV |
| `ADC_6db` | `ADC.ATTN_6DB` | 150 – 1750 mV | 150 – 1750 mV |
| `ADC_11db` | `ADC.ATTN_11DB` | 150 – 2450 mV | 150 – 3100 mV |

I valori sono quelli riportati nelle pagine di riferimento al momento della stesura. Ricontrollali sulla versione della documentazione che corrisponde al firmware o al core installato. La differenza nell'ultima riga non è un refuso: le due documentazioni indicano intervalli “caratterizzati” diversi, cioè le zone in cui il costruttore considera la misura affidabile.

**Regola pratica:** scegli l'attenuazione **più bassa** il cui intervallo contiene tutto il segnale. Un sensore che non supera 0,8 V usa meglio i codici con 0 dB; un potenziometro alimentato a 3,3 V richiede 11 dB e una verifica della saturazione vicino al massimo.

### Risoluzione, accuratezza e precisione

Sono tre proprietà diverse, che spesso vengono confuse:

| Termine | Domanda a cui risponde | Esempio |
| --- | --- | --- |
| **Risoluzione** | Qual è la più piccola variazione rappresentabile? | 12 bit: 4096 codici |
| **Accuratezza** | Quanto il risultato si avvicina al valore vero? | Il multimetro misura 1,500 V, l'ADC calibrato indica 1,530 V: errore +30 mV |
| **Precisione** (ripetibilità) | Quanto si somigliano letture ripetute della stessa grandezza? | A manopola ferma, escursione di 20 codici |

Un ADC può essere molto risolto e poco accurato. Può anche essere ripetibile (ripete sempre lo stesso valore) ma sbagliato di un offset costante.

### Le sorgenti di errore

Anche un convertitore ideale introduce l'**errore di quantizzazione**: ogni gradino raccoglie un intervallo di tensioni, quindi il codice rappresenta il valore vero con un'incertezza di circa ±½ LSB (*Least Significant Bit*, il passo di un codice). Un convertitore reale aggiunge altri errori:

![Errore di offset, di guadagno e non linearità](img/05-02-tipi-di-errore.svg)

*Figura 3 – tre errori tipici, esagerati per renderli visibili. Il tratteggio è la risposta ideale, la linea continua quella reale.*

- **Offset:** la retta è spostata; l'errore è circa uguale in tutta la scala e si corregge sottraendo una costante.
- **Guadagno:** la pendenza è diversa; l'errore cresce lungo la scala e si corregge con un fattore moltiplicativo.
- **Non linearità:** la risposta non è una retta. Si misura con le grandezze INL (*Integral Non-Linearity*) e DNL (*Differential Non-Linearity*) e non si corregge con due soli parametri.
- **Rumore:** variazioni casuali fra letture successive; si riduce con la media (guida 03) ma non sposta il valore medio.

La calibrazione di fabbrica dell'ESP32, memorizzata negli eFuse del chip e usata da `analogReadMilliVolts()` e `read_uv()`, compensa soprattutto offset e guadagno. Le zone non lineari vicino agli estremi restano.

### Calibrazione a due punti

Se nel tratto lineare misuri con il multimetro due coppie (codice, tensione), puoi costruire la tua retta di conversione:

```text
V = V1 + (codice − C1) × (V2 − V1) / (C2 − C1)
```

Esempio con **dati ipotetici**: il codice 560 corrisponde a 500 mV e il codice 2420 a 2000 mV. Per il codice 1500:

```text
V = 500 + (1500 − 560) × (2000 − 500) / (2420 − 560) = 500 + 940 × 1500 / 1860 ≈ 500 + 758 = 1258 mV
```

```cpp
// Dati ipotetici di taratura: sostituiscili con le tue misure.
const long C1 = 560,  MV1 = 500;   // punto basso: codice, millivolt
const long C2 = 2420, MV2 = 2000;  // punto alto: codice, millivolt

long codeToMillivolts(long code) {
  return MV1 + (code - C1) * (MV2 - MV1) / (C2 - C1);
}
```

```python
C1, MV1 = 560, 500    # Dati ipotetici di taratura.
C2, MV2 = 2420, 2000

def code_to_millivolts(code):
    return MV1 + (code - C1) * (MV2 - MV1) // (C2 - C1)
```

La retta vale **solo fra i due punti** di taratura, nel tratto in cui hai verificato la linearità. Fuori da quel tratto i risultati non sono garantiti. Fra l'altro, con `codice < C1` le due versioni possono differire di 1 mV, perché la divisione intera arrotonda verso zero in C++ e verso il basso in Python. Scegli i punti lontani dagli estremi della scala ma distanti fra loro, e dichiara nella relazione da dove provengono.

### Troncare o arrotondare

`raw * 100 / 4095` tronca: 2047 diventa 49 %, anche se il valore esatto è 49,99 %. Per arrotondare al più vicino con soli interi si aggiunge metà del divisore prima di dividere:

```cpp
const int percent = (raw * 100L + 2047) / 4095;  // arrotondamento al più vicino
```

```python
percent = (raw * 100 + 2047) // 4095
```

| Codice | Troncamento | Arrotondamento |
| --- | --- | --- |
| 1023 | 24 % | 25 % |
| 2047 | 49 % | 50 % |
| 3071 | 74 % | 75 % |
| 4095 | 100 % | 100 % |

Nessuna delle due è “più vera”: l'importante è dichiarare quale si usa e applicarla in modo uguale nei due linguaggi.

### Quante cifre stampare

Una misura va presentata con un numero di cifre coerente con la sua incertezza. Se il confronto con il multimetro mostra errori di qualche decina di millivolt, scrivere `1,6513 V` suggerisce una precisione che non esiste: `1,65 V` è più onesto. Lo stesso vale per la percentuale: un intero basta.

## Esempi commentati

Nell'[esempio di scala percentuale](esempi/02_01-Scala-percentuale/README.md):

```cpp
const int percent = raw * 100L / 4095;
```

```python
percent = raw * 100 // 4095
```

La moltiplicazione precede la divisione. I valori non negativi vengono troncati per difetto nei due linguaggi: 0 produce 0%, 2048 produce 50%, 4095 produce 100%. `100L` rende esplicito il calcolo con un intero lungo in C++; i valori di questo esempio restano entro i limiti dell'ESP32.

La percentuale descrive **la scala digitale**, non necessariamente la posizione fisica della manopola o la percentuale di 3,3 V. Anche uno schermo che mostra “100%” potrebbe ricevere un ADC già saturo.

### Passare a una misura di tensione

Per una prova aggiuntiva su hardware, Arduino-ESP32 offre `analogReadMilliVolts(34)`; MicroPython ESP32 offre `adc.read_uv()` e la divisione per 1000 per ottenere mV. Queste API applicano la calibrazione supportata dalla piattaforma: mantengono limiti di validità e non sostituiscono un multimetro di riferimento.

```cpp
// Prova opzionale separata, con attenuazione gia' configurata.
uint32_t millivolts = analogReadMilliVolts(34);
```

```python
millivolts = adc.read_uv() // 1000
```

Sono conversioni ulteriori rispetto alla precedente lettura grezza: non attribuire necessariamente i due risultati allo stesso istante. Queste chiamate non sono richieste dai programmi Wokwi forniti; se il firmware non le supporta, registra il limite senza sostituirle con una formula presentata come calibrata.

## Prova con multimetro e debug

Misura la tensione **fra cursore e GND**, usando la portata volt continua. Il puntale non deve cortocircuitare terminali vicini. Non impostare il multimetro in misura di corrente per questa prova.

![Multimetro in volt continua collegato fra cursore e GND](img/05-02-misura-multimetro.svg)

*Figura 4 – puntale rosso (V) sul cursore, puntale nero (COM) su GND, selettore in volt continua. Il valore sul display è solo un esempio.*

| Posizione indicativa | Tensione misurata al cursore (V) | Codice 0–4095 | Percentuale del codice | Note |
| --- | --- | --- | --- | --- |
| Minimo | Da misurare | — | — | — |
| Circa 1/4 | Da misurare | — | — | — |
| Circa metà | Da misurare | — | — | — |
| Circa 3/4 | Da misurare | — | — | — |
| Massimo | Da misurare | — | — | — |

Se due tensioni diverse danno lo stesso codice alto, controlla saturazione e attenuazione prima di aumentare i bit. Conserva nella relazione modello della scheda, firmware, configurazione e risoluzione dello strumento.

## Riepilogo

- N bit danno `2^N` codici; il passo ideale è `fondo scala / 2^N`, ma non coincide con l'accuratezza.
- L'attenuazione sceglie l'intervallo acquisibile: usa la più bassa che contiene il segnale e verifica la saturazione.
- Offset e guadagno si correggono con una calibrazione; la non linearità e il rumore richiedono altre strategie.
- Una calibrazione a due punti vale solo nel tratto fra i punti misurati.
- Dichiara sempre unità, troncamento o arrotondamento, configurazione e strumento di riferimento.

## Autovalutazione

1. **Quanti codici contiene una scala a 12 bit?**

   - A. 12.
   - B. 4095.
   - C. 4096.
   - D. 65536.

2. **`read_u16()` implica un ADC fisico a 16 bit?**

   - A. Sì, su qualsiasi scheda.
   - B. No: la scala restituita dall'API può essere una riscalatura.
   - C. Sì, purché si stampi un numero decimale.
   - D. Solo se il potenziometro è da 10 kΩ.

3. **Il codice è 2048. La percentuale intera dell'esempio vale:**

   - A. 50%, riferita alla scala del codice.
   - B. 50 V.
   - C. Una misura garantita di 1,65 V.
   - D. 2048%.

4. **Un sensore produce fra 0,2 V e 0,8 V. Quale attenuazione scegli in prima battuta?**

   - A. 11 dB, perché è sempre la più sicura.
   - B. 0 dB, l'intervallo più piccolo che contiene il segnale.
   - C. Nessuna: l'attenuazione si sceglie solo per i segnali a 5 V.
   - D. 6 dB, perché è a metà.

5. **In tutta la scala l'ADC restituisce circa 40 codici in più del previsto. Di che errore si tratta?**

   - A. Di guadagno.
   - B. Di non linearità.
   - C. Di offset.
   - D. Di quantizzazione.

6. **Un ADC restituisce sempre lo stesso codice per la stessa tensione, ma sbagliato di 50 mV. È:**

   - A. preciso ma non accurato.
   - B. accurato ma non preciso.
   - C. né preciso né accurato.
   - D. più risolto di un ADC a 16 bit.

## Esercizi pratici

1. **Consegna:** calcola a mano la percentuale per 1024, 2047 e 3072.

   **Risultato atteso:** 25%, 49% e 75%; si tronca e non si arrotonda al più vicino.

2. **Consegna:** compila la tabella con il multimetro su scheda reale.

   **Risultato atteso:** cinque coppie di misure, senza inventare una corrispondenza ideale. Annota eventuale saturazione.

3. **Consegna:** confronta, dove disponibile, la lettura calibrata in mV con il multimetro in tre punti intermedi.

   **Risultato atteso:** differenze documentate con unità e condizioni; nessuna garanzia di uguaglianza perfetta. Non usare i soli estremi per valutare la calibrazione.

4. **Consegna:** con i dati ipotetici della calibrazione a due punti calcola i millivolt per i codici 560, 1000 e 2420.

   **Risultato atteso:** 500 mV, 854 mV (`500 + 440 × 1500 // 1860`) e 2000 mV.

5. **Consegna (scheda reale):** con la tabella dell'[esercitazione guidata](esercizi/01-Esercitazione-guidata-ADC/README.md) scegli due punti nel tratto lineare, costruisci la tua calibrazione e calcola l'errore negli altri punti.

   **Risultato atteso:** errori piccoli nel tratto fra i due punti e maggiori agli estremi; tabella con unità e strumento usato.

6. **Consegna:** modifica l'esempio di scala percentuale per arrotondare invece di troncare e verifica i codici 1023, 2047 e 3071 in entrambi i linguaggi.

   **Risultato atteso:** 25 %, 50 % e 75 %, uguali in C++ e MicroPython; 0 e 4095 restano 0 % e 100 %.

## Soluzioni dell'autovalutazione

1. **C.** Il valore massimo è 4095 perché la numerazione comincia da zero.
2. **B.** La rappresentazione dell'API non aumenta da sola la risoluzione fisica.
3. **A.** L'espressione calcola una percentuale del codice, non una tensione.
4. **B.** L'intervallo più stretto concentra i codici sulla zona utile; verifica poi la misura reale.
5. **C.** Un errore circa costante su tutta la scala è un offset.
6. **A.** La ripetibilità (precisione) non garantisce la vicinanza al valore vero (accuratezza).

## Riferimenti

- [Espressif: risoluzione, attenuazione e lettura calibrata](https://docs.espressif.com/projects/arduino-esp32/en/latest/api/adc.html).
- [MicroPython ESP32: configurazione e read_uv()](https://docs.micropython.org/en/latest/esp32/quickref.html#adc-analog-to-digital-conversion).
- [ESP-IDF: calibrazione dell'ADC e schemi di calibrazione dell'ESP32](https://docs.espressif.com/projects/esp-idf/en/stable/esp32/api-reference/peripherals/adc_calibration.html).

## Navigazione del corso

- [📑 Indice generale](../README.md)
- [📂 Indice dell'esercitazione](README.md)
- [⬅️ Guida precedente](01-Potenziometro-e-ADC.md)
- [➡️ Guida successiva](03-Campionamento-rumore-e-media.md)
