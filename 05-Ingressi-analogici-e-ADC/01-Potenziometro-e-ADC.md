# Potenziometro e ADC

> La guida apre il capitolo sugli ingressi analogici: dal segnale continuo al numero, passando per la catena di acquisizione e il potenziometro usato come partitore di tensione. Spiega quali pin dell’ESP32 possono convertire, come l’ADC ad approssimazioni successive arriva al codice e come leggerlo in C++ e in MicroPython, in Wokwi e sulla scheda reale.

## Obiettivi e prerequisiti

**Prerequisiti:** esercitazioni 01–04: GPIO in uscita e in ingresso, monitor seriale, temporizzazione con `millis()` e `ticks_ms()`.

Al termine di questa guida saprai:

- distinguere un segnale analogico da uno digitale;
- spiegare come un potenziometro trasforma una rotazione in una tensione;
- scegliere sulla scheda ESP32 DEVKIT V1 un pin adatto alla conversione analogico-digitale;
- descrivere in modo semplice come l'ADC trasforma una tensione in un numero;
- leggere un potenziometro in C++ e in MicroPython, in Wokwi e sulla scheda reale.

## Teoria e collegamento con l'architettura

### Segnali analogici e digitali

Finora i GPIO hanno lavorato con due soli livelli: `LOW` e `HIGH`. Un pulsante è premuto o rilasciato, un LED è acceso o spento. Molte grandezze fisiche, invece, variano con continuità: la posizione di una manopola, la luce in una stanza, la temperatura di un liquido. Un sensore le traduce in una **tensione** che può assumere qualsiasi valore entro un intervallo.

![Confronto fra un segnale analogico che varia con continuità e un segnale digitale a due livelli](img/05-01-segnale-analogico-e-digitale.svg)

*Figura 1 – un segnale analogico può valere qualsiasi tensione fra 0 e 3,3 V; un segnale digitale ne usa solo due.*

Il microcontrollore elabora soltanto numeri. Per usare una grandezza analogica serve quindi un **convertitore analogico-digitale** (ADC, *Analog-to-Digital Converter*): un circuito interno all'ESP32 che misura la tensione presente su un pin e restituisce un numero intero proporzionale.

### La catena di acquisizione

Leggere una manopola significa attraversare una catena di passaggi. Ogni anello può introdurre errori, e conoscerli aiuta a capire dove cercare un problema.

![Catena di acquisizione: manopola, potenziometro, tensione, ADC, codice, programma](img/05-01-catena-di-acquisizione.svg)

*Figura 2 – la catena di acquisizione: a sinistra della linea tratteggiata il mondo analogico, a destra quello digitale.*

1. La **grandezza fisica** è l'angolo di rotazione della manopola.
2. Il **sensore**, cioè il potenziometro, la trasforma in tensione.
3. L'**ADC** confronta la tensione con un riferimento interno e produce un **codice**.
4. Il **programma** interpreta il codice: lo stampa, lo filtra, lo confronta con una soglia o lo trasforma in un'uscita.

Il codice non è una tensione: è un numero senza unità. Per sapere a quanti millivolt corrisponde serve un calcolo, oppure una funzione calibrata, come vedremo nella [guida 02](02-Risoluzione-attenuazione-e-misura.md).

### Il potenziometro come partitore di tensione

Un potenziometro è una resistenza con tre terminali. I due estremi sono collegati alle estremità di una **pista resistiva**, nel corso da 10 kΩ. Il terminale centrale è collegato al **cursore**, un contatto che scorre sulla pista quando giri la manopola.

![Il potenziometro visto dall'interno e il suo schema equivalente con R1 e R2](img/05-01-potenziometro-come-partitore.svg)

*Figura 3 – il cursore divide la pista in due resistenze, R1 e R2, la cui somma resta 10 kΩ.*

Se un estremo è a 3,3 V e l'altro a GND, il cursore si trova su un **partitore di tensione**:

```text
Vout = 3,3 V · R2 / (R1 + R2)
```

- Con la manopola tutta verso GND, R2 vale circa 0 Ω e Vout vale circa 0 V.
- A metà corsa R1 = R2 = 5 kΩ e Vout vale circa 1,65 V.
- Tutta verso 3V3, R1 vale circa 0 Ω e Vout vale circa 3,3 V.

La corrente che attraversa la pista è piccola: 3,3 V / 10 kΩ = 0,33 mA, sempre la stessa qualunque sia la posizione. Il potenziometro non si scalda e non carica l'alimentazione della scheda.

Nel corso si usa un potenziometro **lineare** (spesso marcato B10K): la tensione cresce in proporzione all'angolo. I potenziometri logaritmici (A10K), pensati per il volume audio, darebbero una risposta molto curva.

> **Sicurezza elettrica.** Alimenta il potenziometro solo dal pin **3V3**, mai da 5 V o VIN. Un ingresso dell'ESP32 non tollera tensioni superiori a quella di alimentazione: con 5 V sul cursore il pin si può danneggiare in modo permanente.

### Quali pin possono convertire

Non tutti i GPIO dell'ESP32 sono collegati all'ADC. Il chip ha due convertitori, **ADC1** e **ADC2**, ciascuno con diversi canali.

![Pinout della ESP32 DEVKIT V1 con i pin ADC1 evidenziati in verde e quelli ADC2 in arancione](img/05-01-pin-adc-devkit-v1.svg)

*Figura 4 – i pin della DEVKIT V1 con funzione ADC: in verde l'ADC1, in arancione l'ADC2.*

| Convertitore | GPIO disponibili sulla DEVKIT V1 | Uso consigliato |
| --- | --- | --- |
| ADC1 | 32, 33, 34, 35, 36 (VP), 39 (VN) | **Sì**, anche con il Wi-Fi attivo |
| ADC2 | 0, 2, 4, 12, 13, 14, 15, 25, 26, 27 | Solo senza Wi-Fi; evita i pin di strapping 0, 2, 12 e 15 |

Due regole guidano la scelta:

- **ADC2 è condiviso con il Wi-Fi.** Quando la radio è attiva, le letture su ADC2 falliscono. Nei capitoli successivi useremo il Wi-Fi, quindi conviene abituarsi da subito ad ADC1.
- **I GPIO 34, 35, 36 e 39 sono solo ingressi.** Non hanno pull-up né pull-down interni e non possono pilotare un LED. Per un potenziometro sono ideali: un ingresso analogico non ha bisogno di altro.

Per questo gli esempi del capitolo usano **GPIO 34** (serigrafia D34) per il primo potenziometro e **GPIO 35** (D35) per il secondo.

### Collegamento sulla DEVKIT V1

![Schema di collegamento del potenziometro alla DEVKIT V1: VCC a 3V3, GND a GND, SIG a D34](img/05-01-collegamento-potenziometro.svg)

*Figura 5 – il potenziometro collegato alla scheda: estremi a 3V3 e GND, cursore a D34.*

| Terminale del potenziometro | Pin della DEVKIT V1 | Nome nel diagramma Wokwi |
| --- | --- | --- |
| Estremo 1 (VCC) | 3V3 | `pot1:VCC` → `esp:3V3` |
| Cursore (SIG) | D34 (GPIO 34) | `pot1:SIG` → `esp:D34` |
| Estremo 2 (GND) | GND | `pot1:GND` → `esp:GND.1` |

Scambiare i due estremi non è un errore elettrico: cambia solo il verso, e la manopola darà 4095 dove prima dava 0. Collegare il cursore a 3V3 o a GND, invece, produce una lettura fissa.

Sulla scheda reale la DEVKIT V1 è larga: su una breadboard standard lascia libera una sola fila di fori per lato. Una soluzione comoda è affiancare due breadboard, oppure collegare il potenziometro con cavetti femmina-maschio direttamente ai pin.

### Come converte l'ADC: approssimazioni successive

L'ADC dell'ESP32 è di tipo **SAR** (*Successive Approximation Register*, registro ad approssimazioni successive). Funziona come il gioco "indovina il numero" in cui si risponde solo "più alto" o "più basso":

1. Un circuito interno genera una tensione di prova pari a metà scala e la confronta con quella del pin.
2. Se la tensione del pin è maggiore, il bit più significativo vale 1; altrimenti vale 0.
3. Si passa al bit successivo, dimezzando ogni volta l'intervallo di ricerca.

Dentro l'ADC questi passi sono svolti da pochi blocchi collegati ad anello: il **multiplexer** sceglie il pin, il **campionamento e tenuta** congela la tensione, la **logica SAR** propone un codice, il **DAC interno** lo trasforma in una tensione di prova e il **comparatore** dice se la tensione del pin è più alta o più bassa. La risposta del comparatore decide il bit e la logica SAR passa al bit successivo.

![Schema interno di un ADC ad approssimazioni successive: multiplexer, attenuatore, campionamento e tenuta, comparatore, logica SAR e DAC interno](img/05-01-schema-interno-adc-sar.svg)

*Figura 6 – schema concettuale dell'ADC SAR: l'anello logica SAR → DAC → comparatore si ripete una volta per ogni bit.*

![Esempio di conversione SAR a 4 bit per una tensione di 2,1 V](img/05-01-conversione-sar.svg)

*Figura 7 – conversione a 4 bit di 2,1 V: quattro confronti producono il codice 1010, cioè 10.*

Con 12 bit servono 12 confronti, e il risultato è un numero da 0 a 4095. Durante la conversione la tensione deve restare ferma: un condensatore interno la "fotografa" all'inizio, ed è per questo che la sorgente non deve avere una resistenza troppo alta. Un potenziometro da 10 kΩ va bene: la sua resistenza vista dal pin non supera 2,5 kΩ, a metà corsa.

### Prima lettura in C++

```cpp
analogReadResolution(12);         // Codici da 0 a 4095 (valore predefinito sull'ESP32).
int code = analogRead(34);        // Legge il GPIO 34.
```

`analogRead()` restituisce un intero da 0 a 4095. L'attenuazione predefinita di Arduino-ESP32 è già 11 dB, quella adatta a tutta la corsa del potenziometro: non serve impostarla. La [guida 02](02-Risoluzione-attenuazione-e-misura.md) spiega che cos'è l'attenuazione.

### Prima lettura in MicroPython

```python
from machine import ADC, Pin
pot = ADC(Pin(34), atten=ADC.ATTN_11DB)   # Attenuazione esplicita: 11 dB.
code = pot.read_u16() >> 4                # Da 0..65535 a 0..4095.
```

`read_u16()` esiste su tutte le schede MicroPython e restituisce sempre un valore a 16 bit, da 0 a 65535. Lo spostamento a destra di 4 bit (`>> 4`, cioè una divisione per 16) riporta il valore alla scala da 0 a 4095 usata nel corso, così i due linguaggi stampano numeri confrontabili. Non si guadagna precisione: l'hardware converte comunque a 12 bit.

In MicroPython l'attenuazione si indica nel costruttore. Scrivila sempre: il valore predefinito dipende dalla versione del firmware.

## Esempi commentati

L'[esempio 01_01](esempi/01_01-Lettura-del-potenziometro/README.md) stampa un codice ogni 200 ms. Il nucleo in C++:

```cpp
void loop() {
  const int code = analogRead(POT_PIN);
  Serial.println(code);
  delay(SAMPLE_MS);                 // Attende 200 ms prima del campione successivo.
}
```

E in MicroPython:

```python
while True:
    code = pot.read_u16() >> 4
    print(code)
    sleep_ms(SAMPLE_MS)
```

Il programma fa una cosa sola, leggere e stampare, quindi una semplice attesa basta. Il periodo reale è un po' più lungo di 200 ms, perché si aggiunge il tempo di lettura e di stampa: per una manopola non conta. Quando il programma dovrà fare più cose con ritmi diversi, come il lampeggio della [guida 05](05-Dal-potenziometro-alle-uscite.md), torneremo a `millis()`.

### In Wokwi

Il diagramma dell'esempio contiene una DEVKIT V1 (`wokwi-esp32-devkit-v1`) e un potenziometro (`wokwi-potentiometer`). Durante la simulazione puoi trascinare la manopola con il mouse; se la selezioni con un clic, le frecce della tastiera la spostano a piccoli passi. L'attributo `value` del diagramma, da 0 a 1023, indica solo la posizione iniziale della manopola: non è la scala dell'ADC.

Il simulatore ha un ADC **ideale**: 0 V danno 0, 3,3 V danno 4095 e a manopola ferma il valore non cambia mai. È perfetto per verificare la logica, ma nasconde rumore e non linearità, che vedrai solo sulla scheda reale.

### Sulla scheda reale

A manopola ferma il valore oscilla di qualche unità o decina di codici: è rumore, ed è normale. Vicino agli estremi l'ADC dell'ESP32 tende a saturare: i primi e gli ultimi gradi di rotazione possono dare sempre 0 o sempre 4095. La [guida 03](03-Campionamento-rumore-e-filtri.md) mostra come ridurre il rumore.

## Buone pratiche e debug

| Sintomo | Causa probabile | Verifica |
| --- | --- | --- |
| Sempre 0 | Cursore non collegato, oppure collegato a GND | Segui il filo da SIG a D34 |
| Sempre 4095 | Cursore collegato a 3V3, oppure estremo GND scollegato | Misura con il multimetro gli estremi: 0 V e 3,3 V |
| Valori casuali che cambiano da soli | Pin flottante: il cursore non arriva al GPIO | Controlla il contatto sulla breadboard |
| La manopola funziona al contrario | Estremi scambiati | Non è un guasto: scambia VCC e GND o inverti il calcolo |
| Letture sempre a 0 con Wi-Fi attivo | Pin su ADC2 | Sposta il cursore su un pin ADC1, come D34 |
| Su MicroPython valori fino a 65535 | Manca `>> 4` | Riporta il valore alla scala 0–4095 |

Altre buone pratiche:

- Dichiara il pin in una costante con un nome (`POT_PIN`), non come numero ripetuto nel codice.
- Monta a scheda scollegata; ricollega l'USB solo dopo aver controllato i fili di 3V3 e GND.
- Nel diagramma Wokwi il pin si chiama `D34`, nel programma si usa il numero `34`: sono la stessa cosa.

## Autovalutazione

Scegli una risposta per domanda.

1. **Che cosa restituisce `analogRead(34)` con risoluzione a 12 bit?**

   - A. Una tensione in volt, con decimali.
   - B. Un intero da 0 a 4095 proporzionale alla tensione.
   - C. `HIGH` o `LOW`.
   - D. Un intero da 0 a 1023.

2. **Il potenziometro è a metà corsa, con gli estremi a 3,3 V e GND. Quanto vale circa la tensione del cursore?**

   - A. 0 V.
   - B. 3,3 V.
   - C. 1,65 V.
   - D. 5 V.

3. **Perché nel corso si preferisce un pin di ADC1?**

   - A. Perché ADC1 ha più bit di ADC2.
   - B. Perché ADC2 non è utilizzabile mentre il Wi-Fi è attivo.
   - C. Perché ADC1 accetta 5 V.
   - D. Perché solo ADC1 funziona in MicroPython.

4. **Che cosa fa `read_u16() >> 4` in MicroPython?**

   - A. Aumenta la precisione a 16 bit.
   - B. Converte il valore in millivolt.
   - C. Riporta il valore da 0–65535 alla scala 0–4095.
   - D. Imposta l'attenuazione.

5. **In un ADC SAR a 4 bit con fondo scala 3,3 V, la prima tensione di prova vale 1,65 V e quella del pin è 1,2 V. Quanto vale il bit più significativo?**

   - A. 1.
   - B. 0.
   - C. Dipende dall'attenuazione.
   - D. Non si può sapere prima della fine della conversione.

6. **Puoi usare GPIO 34 per accendere un LED?**

   - A. Sì, come qualsiasi GPIO.
   - B. Sì, ma solo con una resistenza da 1 kΩ.
   - C. No: GPIO 34 è solo un ingresso.
   - D. No: GPIO 34 è riservato al Wi-Fi.

7. **Il potenziometro da 10 kΩ ha gli estremi a 3V3 e GND. Quanta corrente attraversa la pista?**

   - A. 3,3 mA.
   - B. 0,33 mA solo a metà corsa.
   - C. Dipende dal codice letto dall'ADC.
   - D. 0,33 mA, in qualunque posizione del cursore.

8. **Nel `diagram.json` di Wokwi, che cosa indica l'attributo `value` del potenziometro?**

   - A. La scala dell'ADC simulato, da 0 a 1023.
   - B. La resistenza della pista in ohm.
   - C. La posizione iniziale della manopola.
   - D. Il pin a cui è collegato il cursore.

9. **Il programma stampa sempre 4095, in qualunque posizione della manopola. Qual è la causa più probabile?**

   - A. Il cursore è collegato a 3V3, oppure l'estremo GND è scollegato.
   - B. Gli estremi del potenziometro sono scambiati.
   - C. Il cursore è su un pin di ADC2 con il Wi-Fi attivo.
   - D. Manca `>> 4` nel programma C++.

10. **Nello schema interno dell'ADC SAR (figura 6), quale blocco produce la tensione di prova confrontata con quella del pin?**

    - A. Il multiplexer.
    - B. L'attenuatore.
    - C. Il condensatore di campionamento.
    - D. Il DAC interno.

## Esercizi pratici

1. **Inverti la scala.** Modifica l'esempio 01_01 perché stampi `4095 - code`. Ruota la manopola e verifica che ora il valore cresca nel verso opposto. Spiega perché il risultato equivale a scambiare i fili degli estremi.
2. **Cambia pin.** Sposta il cursore da D34 a D32, aggiorna diagramma e programma, e verifica in Wokwi. Poi prova D25 e spiega perché sulla scheda reale funzionerebbe solo finché il Wi-Fi resta spento.
3. **Tabella di cinque posizioni.** Sulla scheda reale porta la manopola a cinque posizioni (estremi, un quarto, metà, tre quarti) e annota per ciascuna il codice e la tensione misurata con il multimetro fra cursore e GND. Conserva la tabella: servirà nella guida 02.
4. **Variazione.** A manopola ferma annota il valore minimo e massimo su 20 righe consecutive, prima in Wokwi e poi sulla scheda. Calcola l'escursione (massimo − minimo) e confronta i due ambienti.

## Soluzioni dell'autovalutazione

1. **B.** Con 12 bit i codici vanno da 0 a 4095; la conversione in volt è un passo successivo.
2. **C.** A metà corsa R1 = R2, quindi Vout = 3,3 V / 2 = 1,65 V.
3. **B.** ADC2 è condiviso con la radio Wi-Fi; la risoluzione dei due convertitori è la stessa.
4. **C.** È una divisione per 16 che riporta la scala; non aggiunge precisione e non converte in volt.
5. **B.** 1,2 V è minore di 1,65 V: il bit più significativo vale 0 e la ricerca prosegue nella metà inferiore.
6. **C.** I GPIO 34, 35, 36 e 39 sono solo ingressi, senza stadio di uscita.
7. **D.** 3,3 V / 10 kΩ = 0,33 mA: la pista è sempre tutta fra 3V3 e GND, il cursore preleva solo una tensione.
8. **C.** `value` va da 0 a 1023 e fissa solo dove parte la manopola; l'ADC restituisce comunque codici da 0 a 4095.
9. **A.** Con estremi scambiati la manopola funziona al contrario, con ADC2 e Wi-Fi le letture falliscono; `>> 4` serve solo in MicroPython.
10. **D.** Il DAC interno trasforma il codice proposto dalla logica SAR in una tensione; il comparatore la confronta con quella memorizzata dal condensatore.

## Riferimenti

- [Espressif, ESP32 Technical Reference Manual: capitolo sui convertitori SAR ADC](https://www.espressif.com/sites/default/files/documentation/esp32_technical_reference_manual_en.pdf)
- [Arduino-ESP32, documentazione dell'API ADC](https://docs.espressif.com/projects/arduino-esp32/en/latest/api/adc.html)
- [MicroPython, quick reference ESP32: ADC](https://docs.micropython.org/en/latest/esp32/quickref.html#adc-analog-to-digital-conversion)
- [Wokwi, componente potenziometro](https://docs.wokwi.com/parts/wokwi-potentiometer)
- [Wokwi, scheda ESP32 DevKit v1](https://docs.wokwi.com/parts/wokwi-esp32-devkit-v1)

## Navigazione del corso

- [📑 Indice generale](../README.md)
- [📂 Indice dell'esercitazione](README.md)
- [⬅️ Guida precedente](../04-Tempo-e-macchine-a-stati/03-Macchine-a-stati-e-semaforo.md)
- [➡️ Guida successiva](02-Risoluzione-attenuazione-e-misura.md)
