# Esercitazione guidata · Caratterizzare l'ADC dell'ESP32

In questa esercitazione non ti limiti a leggere un numero: misuri **come si comporta** il convertitore. Monti un partitore con un potenziometro, raccogli dati con un programma già pronto e con il multimetro, poi disegni la **curva di trasferimento** dell'ADC. Su quella curva individui il tratto quasi rettilineo e le eventuali zone di saturazione, e misuri il rumore a manopola ferma.

![Le sei fasi dell'esercitazione guidata](img/fasi-esercitazione.svg)

*Figura 1 – Il percorso dell'esercitazione: per ogni fase sono indicati che cosa fare e che cosa consegnare.*

## Obiettivi e prerequisiti

**Prerequisiti:** guide [01](../../01-Potenziometro-e-ADC.md), [02](../../02-Risoluzione-attenuazione-e-misura.md) e [03](../../03-Campionamento-rumore-e-media.md) del capitolo 05. Devi conoscere l'uso del multimetro in volt continua.

Al termine saprai:

- montare e verificare un partitore con potenziometro su un ingresso ADC1;
- interpretare una riga CSV che contiene media, minimo, massimo, escursione, percentuale e tensione calibrata;
- misurare il rumore di un ingresso analogico a segnale costante;
- costruire per punti la curva codice–tensione e riconoscerne linearità e saturazione;
- confrontare la lettura calibrata in mV con uno strumento di riferimento e dichiarare l'errore con le sue unità.

**Tempo indicativo:** due ore di laboratorio, più la stesura della relazione.

## Materiali

| Quantità | Componente | Note |
| --- | --- | --- |
| 1 | DOIT ESP32 DEVKIT V1 (ESP32-WROOM-32) | o scheda ESP32 classica equivalente |
| 1 | Cavo USB dati | non solo di ricarica |
| 1 | Potenziometro lineare da 10 kΩ | va bene anche il modulo con tre terminali |
| 1 | Breadboard e cavetti | rosso per 3V3, nero per GND, verde per il segnale |
| 1 | Multimetro digitale | portata in volt continua |
| — | Fogli della [griglia per il grafico](img/griglia-curva-adc.svg) | stampa la figura 7 oppure usa un foglio di calcolo |

Programmi forniti: [C++ per Arduino-ESP32](cpp/cpp.ino) con il [circuito Wokwi](cpp/diagram.json), [MicroPython](micropython/main.py) con il [circuito Wokwi](micropython/diagram.json). Non servono librerie esterne.

> **Sicurezza elettrica.** Alimenta il potenziometro **solo da 3V3**, mai da 5V o VIN. L'attenuazione a 11 dB amplia l'intervallo di conversione ma **non** protegge l'ingresso da tensioni superiori a quella di alimentazione. Monta e modifica il circuito sempre a scheda scollegata.

---

## Fase 1 · Montaggio e verifica a scheda scollegata

Il potenziometro funziona da **partitore di tensione**: gli estremi vanno a 3V3 e GND, il cursore porta all'ingresso una frazione di 3,3 V.

![Potenziometro e partitore equivalente](../../img/05-01-potenziometro-partitore.svg)

*Figura 2 – Il cursore divide la pista in R_alto e R_basso; V_cursore ≈ 3,3 V × R_basso / (R_alto + R_basso).*

Esegui i collegamenti della tabella e confrontali con la figura 3.

| Da | A | Colore consigliato |
| --- | --- | --- |
| Estremo del potenziometro (`VCC`) | 3V3 | rosso |
| Altro estremo (`GND`) | GND | nero |
| Cursore (`SIG`) | GPIO 34 (`D34`) | verde |

![Collegamento del potenziometro alla scheda](../../img/05-01-collegamento-potenziometro.svg)

*Figura 3 – Collegamento sulla DOIT ESP32 DEVKIT V1. Il cursore è il terminale centrale nella maggior parte dei potenziometri: verificalo sul tuo componente.*

**Verifica con il multimetro in ohm, a scheda scollegata:**

1. Fra i due estremi misuri circa 10 kΩ, in qualunque posizione della manopola.
2. Fra cursore ed estremo la resistenza cambia mentre ruoti la manopola.
3. Se la misura del punto 1 cambia con la rotazione, hai scambiato un estremo con il cursore: correggi prima di proseguire.

✅ **Checkpoint A** – Fai controllare il montaggio all'insegnante o a un compagno, poi collega il cavo USB.

---

## Fase 2 · Primo avvio e lettura dell'output

1. **C++:** apri `cpp/cpp.ino` in Arduino IDE, seleziona *DOIT ESP32 DEVKIT V1* e la porta, carica e apri il monitor seriale a **115200 baud**.
   **MicroPython:** in Thonny seleziona l'interprete ESP32, salva `micropython/main.py` sulla scheda come `/main.py` e riavvia.
2. La prima riga è l'intestazione; dopo circa 160 ms compare la prima riga di dati, poi una ogni 160 ms nominali.
3. Ruota lentamente la manopola da un estremo all'altro e osserva la barra che si riempie.

Il programma legge un campione ogni 10 ms e, ogni 16 campioni, stampa una riga di riepilogo:

![Significato dei campi di una riga di output](img/lettura-riga-output.svg)

*Figura 4 – I campi di una riga. Solo la colonna `mV` proviene da una conversione aggiuntiva, eseguita dopo il blocco con la calibrazione della piattaforma.*

Il ciclo principale non si ferma mai ad aspettare: controlla il tempo e acquisisce solo quando sono trascorsi 10 ms.

```mermaid
flowchart TD
    A([giro di loop]) --> B{"Trascorsi 10 ms<br/>dall'ultimo campione?"}
    B -- no --> Z["pausa di 1 ms"]
    B -- sì --> C["leggi il codice 0…4095<br/>aggiorna somma, minimo, massimo"]
    C --> D{"16 campioni?"}
    D -- no --> Z
    D -- sì --> E["calcola media, escursione, percentuale<br/>leggi i mV calibrati<br/>stampa riga e barra"]
    E --> F["azzera il blocco"]
    F --> Z
    Z --> A
```

Il cuore del calcolo, nelle due versioni:

```cpp
const int average = total / SAMPLES;                  // media intera
const int spread  = maximum - minimum;                // escursione nel blocco
const int percent = (long)average * 100 / FULL_SCALE; // percentuale del codice
const int filled  = (long)code * BAR_WIDTH / FULL_SCALE;  // caratteri pieni della barra
```

```python
average = total // SAMPLES
spread = maximum - minimum
percent = average * 100 // FULL_SCALE
filled = code * BAR_WIDTH // FULL_SCALE
```

**Domande di controllo** (rispondi prima di proseguire):

1. Quanti campioni al secondo acquisisce il programma? Quante righe al secondo stampa?
2. Con media 3072, quanti `#` contiene la barra? Quale percentuale viene stampata?
3. Perché la colonna `mV` non è calcolata come `media × 3300 / 4095`?

✅ **Checkpoint B** – Con la manopola agli estremi ottieni barra vuota e barra piena (o quasi piena: annota il valore reale).

---

## Fase 3 · Il rumore a manopola ferma

Lascia la manopola **ferma** a circa metà corsa, senza toccare cavi e scheda. Copia nella tabella cinque righe consecutive.

| Riga | Media | Minimo | Massimo | Escursione | mV |
| --- | --- | --- | --- | --- | --- |
| 1 | | | | | |
| 2 | | | | | |
| 3 | | | | | |
| 4 | | | | | |
| 5 | | | | | |

![Rumore, media, minimo e massimo](../../img/05-03-rumore-e-media.svg)

*Figura 5 – Esempio di lettura: la media cade fra minimo e massimo, l'escursione misura la dispersione di un blocco.*

Ripeti la prova toccando con un dito il cavo del cursore, poi con la manopola vicino a un estremo. Annota come cambia l'escursione.

> In **Wokwi** il segnale è ideale: escursione 0 è normale e non dimostra l'assenza di rumore sulla scheda reale.

---

## Fase 4 · La curva di trasferimento

Questa fase richiede la scheda reale. Per ogni posizione della manopola:

1. lascia la manopola ferma;
2. misura con il multimetro la tensione **fra cursore e GND** (figura 6);
3. copia dalla stessa finestra di tempo una riga del monitor seriale.

![Multimetro fra cursore e GND](../../img/05-02-misura-multimetro.svg)

*Figura 6 – Puntale rosso sul cursore, nero su GND, selettore in volt continua.*

Scegli nove posizioni distribuite su tutta la corsa, **comprese le due estremità**. Scegline qualcuna in più vicino agli estremi, dove ti aspetti le deviazioni maggiori.

| # | V multimetro (V) | Media (codice) | Escursione | Percentuale | mV calibrati | Errore = mV − 1000 × V (mV) |
| --- | --- | --- | --- | --- | --- | --- |
| 1 (minimo) | | | | | | |
| 2 | | | | | | |
| 3 | | | | | | |
| 4 | | | | | | |
| 5 (circa metà) | | | | | | |
| 6 | | | | | | |
| 7 | | | | | | |
| 8 | | | | | | |
| 9 (massimo) | | | | | | |

Se la colonna `mV` vale `-1`, il firmware MicroPython non offre `read_uv()`: annotalo e lascia vuota l'ultima colonna.

---

## Fase 5 · Analisi dei dati

**5a · Il grafico.** Riporta sulla griglia i punti (tensione misurata, media) e uniscili.

![Griglia per il grafico codice-tensione](img/griglia-curva-adc.svg)

*Figura 7 – Griglia da stampare: un quadretto piccolo vale 0,1 V in orizzontale e 100 codici in verticale.*

Confronta il tuo grafico con l'andamento qualitativo atteso:

![Caratteristica qualitativa dell'ADC](../../img/05-02-caratteristica-adc.svg)

*Figura 8 – Andamento qualitativo, non in scala. Il tuo grafico è la misura reale della tua scheda.*

**5b · Le domande dell'analisi.**

1. In quale intervallo di tensione la curva è circa rettilinea? Indica i due estremi in volt.
2. Esiste un tratto in cui la tensione cresce e la media resta 4095? Da quale tensione inizia?
3. Esiste un tratto iniziale in cui la media resta 0 o cresce poco? Fino a quale tensione?
4. Nel tratto rettilineo calcola la pendenza `(media₂ − media₁) / (V₂ − V₁)` in codici al volt. Confrontala con il valore ideale `4095 / 3,3 ≈ 1241 codici/V`, che varrebbe solo se 4095 corrispondesse a 3,3 V.
5. Quanto vale l'errore massimo della colonna `mV` nel tratto centrale? E agli estremi?
6. Confronta l'escursione della fase 3 con il passo ideale `3,3 V / 4096 ≈ 0,806 mV`: il rumore vale uno o più codici?

---

## Fase 6 · Wokwi e scheda reale a confronto

Apri un progetto ESP32 su [Wokwi](https://docs.wokwi.com/guides/esp32), sostituisci sketch (o `main.py`) e `diagram.json` con quelli della stessa sottocartella e avvia la simulazione. Ruota la manopola come nella fase 2.

| Aspetto | In Wokwi | Sulla scheda reale |
| --- | --- | --- |
| Escursione a manopola ferma | | |
| Codice con manopola al massimo | | |
| Colonna `mV` | | |
| Che cosa posso verificare | programma, collegamenti | comportamento elettrico |

Scrivi due righe: quali conclusioni della fase 5 **non** si possono trarre dal simulatore?

---

## Consegna

Consegna una relazione breve (2–3 pagine) con:

1. foto del montaggio e tabella dei collegamenti;
2. scheda, firmware o core usato, linguaggio e configurazione ADC (12 bit, 11 dB);
3. le tabelle delle fasi 3, 4 e 6 compilate, con le unità;
4. il grafico della fase 5 con evidenziati il tratto rettilineo e le zone non lineari;
5. le risposte alle domande della fase 2 e della fase 5, motivate.

### Griglia di valutazione

| Criterio | Punti |
| --- | --- |
| Montaggio corretto e verificato (fase 1, checkpoint A) | 2 |
| Dati completi e coerenti, con unità (fasi 3 e 4) | 3 |
| Grafico leggibile, con assi, unità e zone evidenziate | 2 |
| Analisi: linearità, saturazione, pendenza ed errore motivati | 2 |
| Confronto Wokwi–reale e limiti della misura dichiarati | 1 |
| **Totale** | **10** |

## Estensioni facoltative

- **Media più lunga.** Porta `SAMPLES` a 64. Calcola il nuovo intervallo fra le righe e confronta l'escursione con quella della fase 3. Il ritardo aumenta: di quanto?
- **Barra più fine.** Porta `BAR_WIDTH` a 40. Quale codice minimo serve per ottenere il primo `#`?
- **Indicatore di allarme.** Aggiungi un LED con resistenza da 220 Ω su GPIO 18. Accendilo quando la media supera il 75 % e spegnilo sotto il 70 %, cioè con un'isteresi, come nella [guida 04](../../04-Soglia-regolabile-e-isteresi.md).

## Risposte alle domande di controllo (fase 2)

1. 100 campioni al secondo (uno ogni 10 ms); una riga ogni 16 × 10 ms = 160 ms, cioè circa 6,25 righe al secondo.
2. `3072 × 20 // 4095 = 15` caratteri `#`; percentuale `3072 × 100 // 4095 = 75`.
3. Perché `4095` non corrisponde necessariamente a 3,3 V e la risposta dell'ADC non è perfettamente lineare. `analogReadMilliVolts()` e `read_uv()` applicano la calibrazione disponibile sulla piattaforma; restano comunque da confrontare con il multimetro.

## Stato delle prove

Programmi e circuiti Wokwi sono disponibili nei due linguaggi. Sul computer è stata controllata soltanto la logica, con API ADC sostituite da valori fissi: i due programmi producono le stesse righe, e g++ compila lo sketch senza avvisi. **Compilazione con core ESP32, prova in Wokwi e collaudo su hardware: da eseguire.**

| Data | Linguaggio | Ambiente, scheda e versioni | Prova | Osservato | Esito |
| --- | --- | --- | --- | --- | --- |
| Da compilare | C++ | — | Fasi 2–6 | — | Da verificare |
| Da compilare | MicroPython | — | Fasi 2–6 | — | Da verificare |

## Navigazione del corso

- [📑 Indice generale](../../../README.md)
- [📂 Indice dell'esercitazione 05](../../README.md)
- [📝 Esercizi del capitolo](../README.md)
