# Potenziometro e conversione analogico-digitale

## Obiettivi e prerequisiti

Prerequisiti: tensione, GND, GPIO e temporizzazioni dell'esercitazione 04. Imparerai a collegare un potenziometro, distinguere ingresso digitale e analogico e leggere un primo codice ADC.

## Teoria e collegamento con l'architettura

### Dal livello logico a un valore numerico

Un ingresso digitale risponde alla domanda “il livello è LOW oppure HIGH?”. Per conoscere quanto vale una tensione serve un **ADC**, convertitore analogico-digitale. Il circuito acquisisce la tensione del canale selezionato e la rappresenta con uno dei codici disponibili; la CPU legge il risultato e il programma lo elabora.

![Catena di acquisizione dal potenziometro al monitor seriale](img/05-01-catena-acquisizione.svg)

*Figura 1 – dalla tensione al cursore al numero stampato: ogni blocco trasforma l'informazione, ma solo l'ADC passa dal mondo analogico a quello digitale.*

La conversione non restituisce direttamente una temperatura o una percentuale: produce un numero legato a tensione, configurazione e caratteristiche del convertitore. La RAM conserva campioni e risultati; il codice del programma risiede nella Flash. Gli esempi richiedono una conversione alla volta, tramite polling: non usano DMA o interrupt applicativi.

### Il potenziometro come partitore

Un potenziometro lineare da 10 kΩ ha due estremi collegati a una pista resistiva e un cursore mobile. Fra gli estremi misuri circa 10 kΩ indipendentemente dalla posizione; fra cursore e ciascun estremo misuri una parte di quella resistenza.

![Potenziometro reale e partitore di tensione equivalente](img/05-01-potenziometro-partitore.svg)

*Figura 2 – il cursore divide la pista resistiva in due resistenze, R_alto e R_basso, la cui somma resta circa 10 kΩ. La tensione al cursore dipende dal rapporto fra le due.*

| Terminale | Collegamento |
| --- | --- |
| Un estremo, `VCC` in Wokwi | 3V3 della scheda |
| Altro estremo, `GND` | GND |
| Cursore, `SIG` | GPIO 34 |

![Collegamento del potenziometro alla scheda DOIT ESP32 DEVKIT V1](img/05-01-collegamento-potenziometro.svg)

*Figura 3 – collegamento sulla DOIT ESP32 DEVKIT V1: estremi a 3V3 e GND, cursore a GPIO 34 (D34 sulla serigrafia). I pin usati sono evidenziati in giallo.*

Nel modello di partitore poco caricato, `V_cursore ≈ 3,3 V × R_verso_GND / R_totale`. A metà pista il valore teorico è circa 1,65 V. Non ne segue che l'ADC reale restituisca metà scala: lo studieremo nella guida 02.

Scambiare i due estremi inverte il verso della regolazione. Non scambiare invece un estremo con il cursore senza ricontrollare il circuito. Identifica i terminali a scheda scollegata, usando il multimetro se necessario.

### Perché GPIO 34 e 35

L'esercitazione usa ingressi dell'ADC1 dell'ESP32 classico: GPIO 34 per il segnale e GPIO 35 nel progetto finale. Sono pin di solo ingresso, senza pull-up interno; non vanno usati per il LED. La scelta evita anche la contesa dell'ADC2 con il Wi-Fi nelle successive attività di rete. Verifica sempre i pin della scheda effettiva.

Mantieni il segnale fra GND e 3V3. Collegare un ingresso a 5 V può danneggiare il chip: selezionare un'attenuazione maggiore non lo rende tollerante a 5 V. Il cursore scollegato diventa un ingresso flottante; una lettura variabile non prova che il potenziometro funzioni.

### Dentro l'ADC: la conversione ad approssimazioni successive

L'ESP32 classico integra due convertitori di tipo **SAR** (*Successive Approximation Register*, registro ad approssimazioni successive), chiamati ADC1 e ADC2. Una conversione SAR è una **ricerca binaria** svolta in hardware:

1. un circuito di campionamento e mantenimento (*sample and hold*, S/H) “congela” la tensione d'ingresso per la durata della conversione;
2. un DAC interno genera una tensione di prova corrispondente a un codice;
3. un comparatore stabilisce se la tensione d'ingresso è maggiore o minore di quella di prova;
4. il registro SAR fissa il bit in esame e passa al successivo, dal più significativo al meno significativo.

Con N bit servono N confronti. A 12 bit la prima prova vale 2048, cioè metà scala; la seconda vale 1024 oppure 3072, a seconda del primo risultato; e così via per dodici volte.

![Struttura di un ADC SAR ed esempio di conversione a 3 bit](img/05-01-conversione-sar.svg)

*Figura 4 – a sinistra i blocchi di un ADC SAR; a destra le tre prove di una conversione a 3 bit con ingresso 5,3 su un fondo scala di 8. Il risultato è 101, cioè 5: la parte frazionaria si perde nella quantizzazione.*

Durante il campionamento l'ingresso carica un piccolo condensatore interno. Per questo conta anche **da quale circuito** arriva la tensione: una sorgente con resistenza interna elevata carica lentamente quel condensatore e la lettura può risultare più bassa o più rumorosa del dovuto (vedi più avanti la resistenza di uscita del partitore).

### I canali ADC dell'ESP32 classico

| Unità | GPIO disponibili sulla DEVKIT V1 | Note |
| --- | --- | --- |
| ADC1 | 32, 33, 34, 35, 36 (`VP`), 39 (`VN`) | Usabile anche con Wi-Fi attivo. 34, 35, 36 e 39 sono soltanto ingressi |
| ADC2 | 0, 2, 4, 12, 13, 14, 15, 25, 26, 27 | Condiviso con il Wi-Fi: con la radio attiva le letture possono fallire. 0, 2, 12 e 15 sono anche pin di *strapping* letti all'avvio |

Il modulo collega all'ADC1 anche i GPIO 37 e 38, che però non sono portati sui pin della DEVKIT V1. Evita i pin di strapping per i segnali analogici. Un potenziometro su GPIO 12, per esempio, può portare il pin a livello alto proprio durante l'avvio e alterare la configurazione letta dal chip. Per i casi dubbi consulta la [tabella GPIO di Espressif](https://docs.espressif.com/projects/esp-idf/en/stable/esp32/api-reference/peripherals/gpio.html) e la [guida sui GPIO](../02-Uscite-digitali-e-LED/02-GPIO-e-uscite-digitali.md).

### Il potenziometro più da vicino

**Forme e leggi di variazione.** Esistono potenziometri rotativi (con manopola), a slitta (cursore lineare) e trimmer (da regolare con un cacciavite e poi lasciare fermi). La pista può essere **lineare**, con resistenza proporzionale alla rotazione, oppure **logaritmica**, usata nei controlli audio. Su molti componenti la sigla `B10K` indica un 10 kΩ lineare e `A10K` uno logaritmico, ma le convenzioni non sono universali: a metà corsa un lineare misura circa 5 kΩ fra cursore ed estremo.

**Corrente e potenza.** La pista resta sempre collegata fra 3V3 e GND, quindi assorbe corrente anche quando il programma non legge:

| Potenziometro | Corrente `I = 3,3 V / R` | Potenza `P = 3,3 V × I` | Commento |
| --- | --- | --- | --- |
| 1 kΩ | 3,3 mA | ≈ 10,9 mW | Spreco inutile per un ingresso ADC |
| 10 kΩ | 0,33 mA | ≈ 1,1 mW | Buon compromesso, usato nel corso |
| 100 kΩ | 33 µA | ≈ 0,11 mW | Consumo minimo, ma sorgente “debole” per l'ADC |

**Resistenza di uscita.** Visto dall'ingresso ADC, il partitore si comporta come una sorgente di tensione con in serie la resistenza `R_out = R_alto × R_basso / (R_alto + R_basso)`, il parallelo delle due parti. Il valore è nullo agli estremi e massimo a metà corsa: per 10 kΩ vale `5 kΩ × 5 kΩ / 10 kΩ = 2,5 kΩ`. Un potenziometro da 100 kΩ arriverebbe a 25 kΩ, con letture più sensibili ai disturbi.

**Effetto del carico.** Qualunque circuito collegato al cursore preleva corrente e modifica la tensione. Esempio a metà corsa con un carico di 10 kΩ verso GND:

```text
R_basso con il carico = 5 kΩ ∥ 10 kΩ = 3,33 kΩ
V_cursore = 3,3 V × 3,33 kΩ / (5 kΩ + 3,33 kΩ) ≈ 1,32 V   invece di 1,65 V
```

Un multimetro con resistenza d'ingresso di circa 10 MΩ altera invece la tensione di meno di 1 mV: è per questo che lo usiamo come riferimento.

**Un condensatore di filtro.** Un condensatore ceramico da 100 nF fra l'ingresso ADC e GND, vicino alla scheda, fornisce la carica richiesta dal campionamento e attenua i disturbi rapidi. Insieme alla resistenza di uscita forma un filtro passa-basso con costante di tempo `τ = R_out × C`. Nel caso peggiore vale `2,5 kΩ × 100 nF = 0,25 ms`: molto meno dei 20 ms fra due campioni, quindi la regolazione manuale non viene rallentata in modo percepibile.

## Esempi commentati

Dall'[esempio completo](esempi/01_01-Lettura-potenziometro/README.md), configurazione C++:

```cpp
analogReadResolution(12);  // Scala 0..4095 sull'ESP32 classico.
analogSetPinAttenuation(34, ADC_11db);
int raw = analogRead(34);
```

In MicroPython:

```python
from machine import ADC, Pin
adc = ADC(Pin(34), atten=ADC.ATTN_11DB)
adc.width(ADC.WIDTH_12BIT)  # Metodo di compatibilita' specifico ESP32.
raw = adc.read_u16() // 16  # Riporta il risultato alla scala comune 0..4095.
```

`read_u16()` espone una scala da 0 a 65535. La divisione intera per 16 raggruppa quella scala in 4096 codici; non è una conversione in volt. L'hardware resta configurato a 12 bit. I due programmi sono equivalenti nella logica e nella scala scelta, senza garantire letture fisiche identiche su firmware diversi.

Il programma completo stampa un campione ogni 200 ms nominali, con prima lettura dopo 200 ms. Usa il contatore temporale e una breve pausa di 1 ms per giro; non aspetta 200 ms dentro la sezione di acquisizione. Le periferiche lavorano comunque in tempi finiti: si tratta di campionamento software, non di un ritmo hardware garantito.

## Buone pratiche e debug

- Alimenta il potenziometro da 3V3, non da VIN o 5V.
- Controlla il nome del GPIO: nei diagrammi Wokwi compare `D34`, nel codice si usa `34`.
- Se il valore non cambia, controlla cursore, massa comune e attenuazione.
- Se cambia soltanto vicino a un estremo, non modificare subito la formula: verifica prima configurazione e saturazione.
- Wokwi semplifica i circuiti analogici: collega comunque anche VCC e GND. Non usare una simulazione riuscita come verifica del cablaggio reale.

## Riepilogo

- Un ADC trasforma una tensione in un **codice**; l'ESP32 usa convertitori SAR che determinano un bit per volta.
- Il potenziometro è un **partitore**: il cursore fornisce una frazione della tensione applicata agli estremi.
- Usa ingressi **ADC1** (GPIO 32–39) ed evita i pin di strapping; GPIO 34 e 35 sono solo ingressi.
- La resistenza di uscita del partitore è massima a metà corsa (2,5 kΩ per 10 kΩ); un carico sul cursore ne cambia la tensione.
- Il segnale deve restare fra GND e 3V3: l'attenuazione non è una protezione.

## Autovalutazione

1. **Che cosa restituisce la lettura grezza dell'ADC?**

   - A. Sempre una tensione espressa in volt.
   - B. Un codice digitale associato al segnale e alla configurazione.
   - C. La resistenza totale del potenziometro.
   - D. La temperatura della CPU.

2. **Dove si collega il cursore del primo potenziometro?**

   - A. A VIN.
   - B. A 5V.
   - C. A GPIO 34.
   - D. Al catodo del LED.

3. **Perché non usiamo GPIO 34 per pilotare il LED?**

   - A. Perché sull'ESP32 classico è un pin di solo ingresso.
   - B. Perché tutti i GPIO analogici sono sempre uscite.
   - C. Perché il LED richiede un ADC a 16 bit.
   - D. Perché la seriale usa GPIO 34.

4. **Quanti confronti esegue un ADC SAR a 12 bit per una conversione?**

   - A. 1.
   - B. 12.
   - C. 2048.
   - D. 4096.

5. **Un potenziometro da 10 kΩ a metà corsa alimentato a 3,3 V ha un carico di 10 kΩ fra cursore e GND. La tensione al cursore è circa:**

   - A. 1,65 V.
   - B. 1,32 V.
   - C. 3,3 V.
   - D. 0 V.

6. **Perché è sconsigliato collegare il potenziometro a GPIO 12?**

   - A. Perché GPIO 12 non ha un ADC.
   - B. Perché appartiene all'ADC2, condiviso con il Wi-Fi, ed è un pin di strapping letto all'avvio.
   - C. Perché è riservato al LED interno.
   - D. Perché accetta solo segnali a 5 V.

## Esercizi pratici

1. **Consegna:** ruota il potenziometro in cinque posizioni e annota i codici.

   **Risultato atteso:** andamento complessivamente crescente in un verso, con possibili saturazioni o variazioni sul dispositivo reale. Il codice è compreso fra 0 e 4095.

2. **Consegna:** a circuito spento scambia i soli due estremi del potenziometro.

   **Risultato atteso:** la manopola regola nel verso opposto; il cursore resta sullo stesso GPIO.

3. **Consegna:** porta `SAMPLE_MS` a 100 e osserva le righe prodotte.

   **Risultato atteso:** circa 10 letture al secondo invece di 5, senza cambiare risoluzione o intervallo di tensione.

4. **Consegna:** calcola corrente e potenza dissipata da potenziometri da 1 kΩ, 10 kΩ e 100 kΩ alimentati a 3,3 V.

   **Risultato atteso:** 3,3 mA e ≈ 10,9 mW; 0,33 mA e ≈ 1,1 mW; 33 µA e ≈ 0,11 mW. Motiva la scelta del 10 kΩ.

5. **Consegna:** calcola la resistenza di uscita del partitore da 10 kΩ a 1/4, 1/2 e 3/4 della corsa.

   **Risultato atteso:** circa 1,875 kΩ, 2,5 kΩ e 1,875 kΩ: il massimo è a metà corsa.

6. **Consegna (scheda reale):** con la manopola ferma annota l'escursione `massimo − minimo` di dieci blocchi (programma della [guida 03](03-Campionamento-rumore-e-media.md)), poi aggiungi un condensatore da 100 nF fra GPIO 34 e GND e ripeti.

   **Risultato atteso:** due serie di valori confrontabili. Se l'escursione diminuisce, il rumore era dovuto in parte a disturbi rapidi; se non cambia, documentalo senza forzare la conclusione.

## Soluzioni dell'autovalutazione

1. **B.** La conversione in una grandezza fisica richiede un modello o una calibrazione.
2. **C.** Gli altri due terminali alimentano il partitore.
3. **A.** La capacità di acquisizione analogica non implica una capacità d'uscita.
4. **B.** Un confronto per ciascun bit, dal più significativo al meno significativo.
5. **B.** Il carico in parallelo a R_basso riduce la resistenza verso GND a circa 3,33 kΩ.
6. **B.** Gli ingressi ADC1 evitano sia il conflitto con il Wi-Fi sia l'interferenza con l'avvio.

## Riferimenti

- [Arduino-ESP32: ADC e configurazione](https://docs.espressif.com/projects/arduino-esp32/en/latest/api/adc.html).
- [MicroPython ESP32: ADC e pin](https://docs.micropython.org/en/latest/esp32/quickref.html#adc-analog-to-digital-conversion). Per `latest`, verifica la compatibilità con la versione installata.
- [Wokwi: potenziometro](https://docs.wokwi.com/parts/wokwi-potentiometer).
- [ESP-IDF: ADC one-shot dell'ESP32](https://docs.espressif.com/projects/esp-idf/en/stable/esp32/api-reference/peripherals/adc_oneshot.html), con canali, unità e limitazioni.
- [Datasheet ESP32](https://www.espressif.com/sites/default/files/documentation/esp32_datasheet_en.pdf): caratteristiche elettriche dell'ADC e pin di strapping.

## Navigazione del corso

- [📑 Indice generale](../README.md)
- [📂 Indice dell'esercitazione](README.md)
- [⬅️ Guida precedente](../04-Tempo-e-macchine-a-stati/03-Macchine-a-stati-e-semaforo.md)
- [➡️ Guida successiva](02-Risoluzione-attenuazione-e-misura.md)
