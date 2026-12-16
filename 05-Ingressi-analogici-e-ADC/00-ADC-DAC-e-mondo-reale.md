# ADC, DAC e mondo reale

> La guida introduce il capitolo con una visione d'insieme: perché un microcontrollore, che lavora solo con numeri, ha bisogno di convertitori per dialogare con un mondo fatto di grandezze continue. Segue la catena sensore → ADC → processore → DAC → attuatore, mostra che cosa si può fare con l'ADC e con il DAC (o con il PWM), descrive le risorse della ESP32 DEVKIT V1 e le regole per collegarle in sicurezza al mondo esterno.

## Obiettivi e prerequisiti

**Prerequisiti:** esercitazioni 01–04: GPIO in uscita e in ingresso, monitor seriale, temporizzazioni.

Al termine di questa guida saprai:

- spiegare perché fra il mondo fisico e il processore servono un ADC in ingresso e un DAC (o un PWM) in uscita;
- descrivere i cinque blocchi della catena sensore → ADC → processore → DAC → attuatore e il ruolo della retroazione;
- elencare che cosa permettono di fare l'ADC e il DAC, con esempi concreti;
- indicare quali convertitori offre la ESP32 DEVKIT V1, con risoluzione, pin e intervalli di tensione;
- riconoscere quando un segnale va adattato prima di entrare nel pin o dopo esserne uscito.

## Teoria e collegamento con l'architettura

### Il mondo è analogico, il processore è digitale

Temperatura, luce, suono, pressione, posizione: le grandezze fisiche variano con **continuità**, nel tempo e nel valore. Fra 20 °C e 21 °C esistono infiniti valori intermedi, e la temperatura non salta da uno all'altro: scorre.

Il processore, invece, lavora con **numeri interi** e con un tempo scandito dal clock. Non può "vedere" una tensione né produrla direttamente: legge e scrive bit. Finora il ponte fra i due mondi è stato il GPIO digitale, che riconosce o impone solo due livelli, 0 V e 3,3 V. Basta per un pulsante o per un LED acceso e spento, non per sapere *quanto* è girata una manopola o per accendere un LED *a metà*.

Per questo servono due convertitori:

- l'**ADC** (*Analog-to-Digital Converter*) trasforma una tensione in un numero: è l'ingresso analogico;
- il **DAC** (*Digital-to-Analog Converter*) trasforma un numero in una tensione: è l'uscita analogica.

### La catena completa: dal mondo fisico al processore e ritorno

Un sistema a microcontrollore che misura e agisce si può sempre descrivere con la stessa catena di cinque blocchi.

![Catena sensore, ADC, processore, DAC, attuatore fra dominio analogico e digitale, con la retroazione attraverso il mondo reale](img/05-00-catena-sensore-adc-cpu-dac-attuatore.svg)

*Figura 1 – la catena completa, dal mondo fisico al processore e ritorno. I numeri dell'esempio si riferiscono a un ADC generico a 10 bit con riferimento di 5 V; l'ADC dell'ESP32 ha 12 bit (0–4095) e legge fino a circa 3,3 V.*

1. **Sensore.** Trasforma la grandezza fisica in una grandezza elettrica, quasi sempre una tensione. Un potenziometro trasforma un angolo, una fotoresistenza (LDR) la luce, un termistore (NTC) la temperatura, un microfono la pressione dell'aria.
2. **ADC.** *Campiona* la tensione, cioè la misura in istanti precisi, e la *quantizza*, cioè la approssima al più vicino dei livelli disponibili. Il risultato è un numero intero, il **codice**.
3. **Processore.** Esegue il programma: legge il codice, lo elabora (calcoli, filtri, confronti con una soglia), decide e scrive un valore d'uscita.
4. **DAC o PWM.** Riporta il numero nel dominio analogico. Il DAC produce una tensione stabile; il PWM produce un'onda quadra il cui **valore medio** dipende dal numero scritto.
5. **Attuatore.** Trasforma il segnale elettrico in un'azione fisica: luce (LED), movimento (motore), suono (altoparlante), calore (resistenza).

L'azione modifica il mondo, e il sensore misura il nuovo stato: è la **retroazione**. Un ventilatore che si accende quando la stanza è calda raffredda l'aria, la temperatura misurata scende e il programma, a un certo punto, lo spegne. Quando la retroazione passa attraverso il programma si parla di **controllo ad anello chiuso**. Se invece il programma non misura l'effetto della propria azione, come nell'[esempio 05_03](esempi/05_03-Luminosita-con-potenziometro/README.md) in cui la manopola regola la luminosità di un LED, l'anello è **aperto**: a chiuderlo è la persona, che guarda il LED e gira la manopola.

### Due conversioni: nel tempo e nell'ampiezza

Passare da un segnale continuo a una sequenza di numeri significa rinunciare a due cose.

| Aspetto | Che cosa succede | Parametro che lo descrive | Dove lo approfondisci |
| --- | --- | --- | --- |
| **Tempo** | Il segnale viene letto solo in certi istanti, non sempre | Periodo (o frequenza) di campionamento | [Guida 03](03-Campionamento-rumore-e-filtri.md) |
| **Ampiezza** | Il valore viene arrotondato al livello più vicino | Risoluzione in bit, ampiezza del passo (LSB) | [Guida 02](02-Risoluzione-attenuazione-e-misura.md) |

Con *n* bit si hanno 2ⁿ livelli. A 12 bit sono 4096 livelli; se coprono circa 3,3 V, ogni passo vale circa 3,3 V / 4096 ≈ 0,8 mV. A 8 bit, come nel DAC dell'ESP32, i livelli sono 256 e il passo è circa 3,3 V / 256 ≈ 13 mV.

La relazione ideale fra tensione e codice è una proporzione:

```text
codice ≈ V / Vfondoscala · (2ⁿ − 1)        V ≈ codice / (2ⁿ − 1) · Vfondoscala
```

Per esempio, con 12 bit e fondo scala 3,3 V, 1,0 V dà circa 1,0 / 3,3 · 4095 ≈ 1241. È un valore ideale: l'ADC reale ha rumore e piccoli errori, e la [guida 02](02-Risoluzione-attenuazione-e-misura.md) spiega come tenerne conto. **Risoluzione** e **accuratezza** non sono la stessa cosa: tanti bit dicono quanto è fine la scala, non quanto è giusta la misura.

### Che cosa permette di fare l'ADC

Con un ingresso analogico il programma può:

- **misurare** una grandezza fisica tramite un sensore con uscita in tensione: luce, temperatura, umidità del terreno, livello di un liquido;
- **leggere una regolazione** dell'utente: una manopola per il volume, la velocità o una soglia;
- **sorvegliare una tensione**, per esempio quella di una batteria, abbassata con un partitore fino a rientrare nell'intervallo del pin;
- **prendere decisioni**: accendere un allarme quando un valore supera una soglia, con l'isteresi per evitare commutazioni continue ([guida 04](04-Soglia-regolabile-e-isteresi.md));
- **registrare o trasmettere** i dati: stamparli sul monitor seriale, tracciarne il grafico, inviarli in rete nei capitoli successivi.

Molti sensori moderni contengono un proprio ADC e comunicano già il numero in forma digitale, per esempio sul bus I²C del [capitolo 07](../07-Sensori-e-display-I2C/README.md). La catena è la stessa: cambia solo dove si trova il convertitore.

### Che cosa permettono di fare il DAC e il PWM

Con un'uscita analogica il programma può:

- **produrre una tensione di riferimento** regolabile, per esempio una soglia per un altro circuito;
- **generare forme d'onda**: rampe, sinusoidi, suoni e brevi campioni audio ([capitolo 06](../06-Output-analogici-e-DAC/README.md));
- **regolare la potenza media** su un carico: luminosità di un LED, velocità di un motore. Qui si usa quasi sempre il **PWM**, perché il pin commuta fra 0 V e 3,3 V e spreca poca energia;
- **comandare un altro dispositivo** che accetta un ingresso in tensione, come un amplificatore audio.

DAC e PWM non sono la stessa cosa. Il DAC dà un livello **costante**; il PWM dà un'onda quadra che *in media* vale quanto il livello voluto. Per un LED o un motore la differenza non si nota, perché l'occhio e l'inerzia meccanica fanno la media; per un circuito che misura la tensione istante per istante sì. Il [capitolo 06](../06-Output-analogici-e-DAC/01-Uscite-analogiche-PWM-e-DAC.md) confronta i due segnali.

### ADC, DAC e PWM sulla ESP32 DEVKIT V1

| Risorsa | Pin sulla DEVKIT V1 | Risoluzione e scala | Note |
| --- | --- | --- | --- |
| **ADC1** | GPIO 32, 33, 34, 35, 36 (VP), 39 (VN) | 12 bit, codici 0–4095 | Usabile sempre, anche con il Wi-Fi attivo: è la scelta del corso |
| **ADC2** | GPIO 0, 2, 4, 12–15, 25–27 | 12 bit, codici 0–4095 | Non disponibile con il Wi-Fi attivo |
| **DAC** | GPIO 25 e 26 | 8 bit, codici 0–255 | Solo sull'ESP32 classico; assente su C3 e S3 |
| **PWM (LEDC)** | quasi tutti i GPIO di uscita | risoluzione e frequenza configurabili, per esempio 8 bit a 5 kHz | Non disponibile su GPIO 34–39, che sono solo ingressi |

Con l'attenuazione predefinita l'ADC legge da 0 a circa 3,3 V. Il DAC produce tensioni da 0 a circa 3,3 V, ma è un'**uscita di segnale**: fornisce pochi milliampere e non alimenta motori, altoparlanti o relè.

### Adattare i segnali al mondo esterno

I pin dell'ESP32 lavorano fra 0 V e 3,3 V e con correnti piccole. Fra il mondo reale e il pin serve spesso un circuito di adattamento.

- **In ingresso**, una tensione più alta di 3,3 V va ridotta con un **partitore di tensione**. Per un sensore con uscita 0–5 V, per esempio, due resistenze da 22 kΩ e 33 kΩ portano 5 V a 5 · 33 / (22 + 33) = 3,0 V. Una tensione negativa o oltre 3,3 V sul pin può danneggiarlo in modo permanente.
- **In uscita**, un carico che chiede più corrente di quella che il pin può dare va pilotato tramite un **driver**: un transistor, un MOSFET, un modulo con relè o un amplificatore. Il pin comanda il driver, il driver alimenta il carico.

![Potenziometro, ADC1, CPU, PWM e LED: la catena applicata al primo progetto del capitolo](esempi/05_03-Luminosita-con-potenziometro/img/esp32-potenziometro-led.svg)

*Figura 2 – la stessa catena con i componenti del capitolo: il potenziometro su GPIO 34 è il sensore, il PWM su GPIO 18 sostituisce il DAC e il LED, protetto dalla sua resistenza, è l'attuatore.*

### Il percorso del capitolo

Questo capitolo si concentra sulla prima metà della catena, l'ingresso, e la usa per comandare semplici uscite:

| Guida | Anello della catena |
| --- | --- |
| [01 – Potenziometro e ADC](01-Potenziometro-e-ADC.md) | sensore e ADC: dalla manopola al codice |
| [02 – Risoluzione, attenuazione e misura](02-Risoluzione-attenuazione-e-misura.md) | ADC: dal codice ai millivolt, risoluzione e accuratezza |
| [03 – Campionamento, rumore e filtri](03-Campionamento-rumore-e-filtri.md) | processore: campionare con regolarità e filtrare |
| [04 – Soglia regolabile e isteresi](04-Soglia-regolabile-e-isteresi.md) | processore: dalla misura alla decisione |
| [05 – Dal potenziometro alle uscite](05-Dal-potenziometro-alle-uscite.md) | attuatori: LED, lampeggi e un primo PWM |

La seconda metà, DAC, PWM e attuatori sonori, è l'argomento del [capitolo 06](../06-Output-analogici-e-DAC/README.md).

## Esempi commentati

La catena più corta possibile collega l'ADC al DAC: il programma legge la manopola e riproduce la stessa tensione sul GPIO 25. Il codice a 12 bit (0–4095) va ridotto a 8 bit (0–255): lo spostamento a destra di 4 bit divide per 16.

```cpp
void loop() {
  int code = analogRead(34);        // Sensore → ADC: codice da 0 a 4095.
  dacWrite(25, code >> 4);          // Processore → DAC: codice da 0 a 255.
  delay(100);
}
```

```python
from machine import ADC, DAC, Pin
from time import sleep_ms

pot = ADC(Pin(34), atten=ADC.ATTN_11DB)
dac = DAC(Pin(25))

while True:
    code = pot.read_u16() >> 4        # Da 0..65535 a 0..4095.
    dac.write(code >> 4)              # Da 0..4095 a 0..255.
    sleep_ms(100)
```

Con un multimetro fra GPIO 25 e GND puoi verificare che la tensione d'uscita segua quella del cursore, a meno di piccoli errori dei due convertitori. È un frammento per capire l'idea, non un esempio collaudato del corso: gli esempi completi con il DAC sono nel [capitolo 06](../06-Output-analogici-e-DAC/README.md). Per comandare un LED si usa invece il PWM, come nell'[esempio 05_03](esempi/05_03-Luminosita-con-potenziometro/README.md).

## Buone pratiche e sicurezza

| Regola | Perché |
| --- | --- |
| Mai più di 3,3 V e mai tensioni negative su un pin | Il pin può guastarsi in modo permanente |
| Alimenta sensori e potenziometri da **3V3**, non da 5 V o VIN | La loro uscita resta così entro l'intervallo dell'ADC |
| Usa i pin di **ADC1** per gli ingressi analogici | ADC2 non funziona con il Wi-Fi attivo |
| Non collegare carichi di potenza a un DAC o a un GPIO | Pochi milliampere: serve un driver |
| Ogni LED ha la sua resistenza in serie | Limita la corrente nel LED e nel pin |
| Collega sempre le masse (GND) dei circuiti che si scambiano segnali | Una tensione si misura sempre rispetto a un riferimento comune |

## Autovalutazione

Scegli una risposta per domanda.

1. **Perché un microcontrollore ha bisogno di un ADC per leggere un potenziometro?**

   - A. Perché il potenziometro produce una corrente troppo alta.
   - B. Perché il processore elabora solo numeri, mentre il cursore fornisce una tensione continua.
   - C. Perché il GPIO digitale non sopporta 3,3 V.
   - D. Perché l'ADC alimenta il potenziometro.

2. **Che cosa fa un DAC?**

   - A. Trasforma un numero in una tensione.
   - B. Trasforma una tensione in un numero.
   - C. Filtra il rumore di un sensore.
   - D. Amplifica la corrente di un GPIO.

3. **Nella catena della figura 1, quale blocco trasforma una grandezza fisica in una tensione?**

   - A. L'ADC.
   - B. Il processore.
   - C. Il sensore.
   - D. L'attuatore.

4. **Quanti livelli distingue un convertitore a 8 bit?**

   - A. 8.
   - B. 255.
   - C. 256.
   - D. 4096.

5. **Con 12 bit e fondo scala 3,3 V, quale codice corrisponde idealmente a 1,65 V?**

   - A. Circa 1024.
   - B. Circa 2048.
   - C. Circa 3300.
   - D. Circa 4095.

6. **Qual è la differenza fra un'uscita DAC e un'uscita PWM con lo stesso valore medio?**

   - A. Nessuna: sono lo stesso segnale.
   - B. Il DAC commuta fra 0 V e 3,3 V, il PWM dà un livello costante.
   - C. Il DAC dà un livello costante, il PWM un'onda quadra che vale quel livello solo in media.
   - D. Il PWM funziona solo sui GPIO 25 e 26.

7. **Un programma accende un ventilatore quando la temperatura misurata supera 25 °C e lo spegne quando scende. Come si chiama questo schema?**

   - A. Controllo ad anello chiuso: l'effetto dell'azione torna al programma tramite il sensore.
   - B. Controllo ad anello aperto.
   - C. Quantizzazione.
   - D. Campionamento.

8. **Un sensore ha un'uscita da 0 a 5 V. Come lo colleghi a un ingresso ADC dell'ESP32?**

   - A. Direttamente: il pin tollera 5 V.
   - B. Alimentando il sensore da VIN.
   - C. Tramite un partitore che riduca la tensione massima sotto 3,3 V.
   - D. Tramite il DAC.

9. **Vuoi leggere un potenziometro mentre il Wi-Fi è attivo. Quale pin scegli?**

   - A. GPIO 25 (ADC2).
   - B. GPIO 34 (ADC1).
   - C. GPIO 12 (ADC2).
   - D. GPIO 26 (DAC).

10. **Perché non si collega un motore direttamente all'uscita del DAC?**

    - A. Perché il DAC fornisce solo pochi milliampere: serve un driver.
    - B. Perché il DAC produce solo tensioni negative.
    - C. Perché il DAC funziona solo in MicroPython.
    - D. Perché il motore genererebbe un codice ADC errato.

## Esercizi pratici

1. **La catena negli oggetti di casa.** Scegli due dispositivi che conosci (forno, condizionatore, telefono con luminosità automatica, bilancia digitale) e per ciascuno indica sensore, grandezza misurata, decisione del programma, attuatore e grandezza prodotta. L'anello è chiuso o aperto?
2. **Dai volt ai codici.** Con 12 bit e fondo scala 3,3 V calcola il codice ideale per 0,5 V, 1,0 V, 2,5 V e 3,3 V. Poi calcola la tensione ideale prodotta dal DAC a 8 bit con i codici 64, 128 e 255.
3. **ADC, DAC o PWM?** Per ciascun compito indica quale risorsa usare e perché: regolare la luminosità di un LED, generare una tensione costante di 1,2 V per un altro circuito, misurare la tensione di una batteria da 3,7 V, riprodurre una nota musicale con un altoparlante amplificato.
4. **Partitore d'ingresso.** Un sensore produce da 0 a 10 V. Scegli due resistenze della serie commerciale (per esempio 10, 22, 33, 47, 68 kΩ) che portino 10 V sotto 3,3 V e calcola la tensione massima sul pin. Quanti millivolt del sensore corrispondono a un passo dell'ADC?

## Soluzioni dell'autovalutazione

1. **B.** Il cursore dà una tensione che varia con continuità; l'ADC la trasforma nel numero che il programma può usare.
2. **A.** È la conversione opposta a quella dell'ADC.
3. **C.** Il sensore è il primo anello: trasforma la grandezza fisica in una grandezza elettrica.
4. **C.** 2⁸ = 256 livelli, con codici da 0 a 255.
5. **B.** 1,65 V è metà del fondo scala: 1,65 / 3,3 · 4095 ≈ 2048.
6. **C.** Il PWM commuta sempre fra 0 V e 3,3 V; il valore medio dipende dal duty cycle.
7. **A.** Il ventilatore cambia la temperatura, il sensore la misura e il programma ne tiene conto: l'anello è chiuso.
8. **C.** Il pin non tollera più di 3,3 V; il partitore riduce la tensione in proporzione.
9. **B.** ADC2 è occupato dal Wi-Fi; GPIO 26 è un'uscita DAC, non un ingresso del corso.
10. **A.** Il DAC è un'uscita di segnale: un transistor o un modulo driver fornisce la corrente al motore.

## Riferimenti

- [Espressif, ESP32 Technical Reference Manual: SAR ADC e DAC](https://www.espressif.com/sites/default/files/documentation/esp32_technical_reference_manual_en.pdf)
- [Arduino-ESP32, documentazione dell'API ADC](https://docs.espressif.com/projects/arduino-esp32/en/latest/api/adc.html)
- [Arduino-ESP32, documentazione dell'API DAC](https://docs.espressif.com/projects/arduino-esp32/en/latest/api/dac.html)
- [Arduino-ESP32, documentazione dell'API LEDC (PWM)](https://docs.espressif.com/projects/arduino-esp32/en/latest/api/ledc.html)
- [MicroPython, quick reference ESP32](https://docs.micropython.org/en/latest/esp32/quickref.html)

## Navigazione del corso

- [📑 Indice generale](../README.md)
- [📂 Indice dell'esercitazione](README.md)
- [⬅️ Guida precedente](../04-Tempo-e-macchine-a-stati/03-Macchine-a-stati-e-semaforo.md)
- [➡️ Guida successiva](01-Potenziometro-e-ADC.md)
