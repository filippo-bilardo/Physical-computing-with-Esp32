# A - Physical Computing — ES01 - Introduzione ad Arduino

![Copertina del capitolo 00: Introduzione ad Arduino](img/00-00-copertina.svg)

> Trascrizione della presentazione Google Slides
> [ES01 - Introduzione ad Arduino](https://docs.google.com/presentation/d/1ltIcWjsLUaY2FpPzYl3kuCvwLSMbEEQWThpJmNpshgw)
> FB - 09.2026 - v1.1
>
> Le slide composte solo da immagini sono indicate con una breve descrizione in corsivo.

---

## Slide 1 — Copertina

**A - Physical Computing**
**ES01 - Introduzione ad Arduino**

FB - 09.2026 - v1.1

> “La teoria è quando si sa tutto e niente funziona. La pratica è quando tutto funziona e nessuno sa il perché. Noi abbiamo messo insieme la teoria e la pratica: non c'è niente che funzioni… e nessuno sa il perché!”

<img src="img/s01-1.png" alt="Slide 1 - immagine 1" width="480">

*Immagine: Albert Einstein.*

---

## Slide 2 — Physical Computing con Arduino

Il Physical Computing è l'ambito dell'informatica ed elettronica che si occupa di creare sistemi interattivi in grado di percepire il mondo fisico ed agire su di esso. Al centro di questa filosofia si trova Arduino, la celebre scheda elettronica open source 100% made in Italy nata a Ivrea. Il suo scopo principale è proprio quello di fungere da "cervello" per animare oggetti inanimati, unendo il codice software all'hardware fisico.

<img src="img/s02-1.jpg" alt="Slide 2 - immagine 1" width="240"> <img src="img/s02-2.jpg" alt="Slide 2 - immagine 2" width="240">

*Immagini: un prototipo realizzato a mano su basetta; la scheda [Arduino UNO R4 WiFi](https://store.arduino.cc/pages/uno-r4).*

---

## Slide 3 — Indice

1. Obiettivi didattici
2. Introduzione teorica
3. Esercitazione
4. Valutazione

---

## Slide 4 — Obiettivi didattici

*(Slide di sezione)*

---

## Slide 5 — Obiettivi didattici

- Introduzione al physical computing

---

## Slide 6 — Introduzione teorica

*(Slide di sezione)*

---

## Slide 7 — Introduzione

*(Slide di sezione)*

---

## Slide 8 — I microcontrollori

I microcontrollori collegano il mondo del software al mondo dell'hardware. Consentono agli sviluppatori di scrivere software che interagisce con il mondo fisico nello stesso modo deterministico e accurato del ciclo della logica digitale. Occupano l'angolo inferiore sinistro dello spazio prezzo/prestazioni, vendendo i loro fratelli più potenti di un fattore dieci a uno. Sono i cavalli di battaglia che alimentano la trasformazione digitale del nostro mondo. [[ref](https://datasheets.raspberrypi.org/rp2040/rp2040-datasheet.pdf)]

Arduino è uno scheda Open Source che semplifica la progettazione e la prototipazione elettronica offrendo a studenti, insegnanti, artisti o semplici appassionati (i Makers) una piattaforma hardware e software per l’implementazione rapida delle loro idee in progetti interattivi, multimediali e multidisciplinari e senza dover disporre di molte conoscenze tecniche.

---

## Slide 9 — Nascita del progetto

Il progetto nasce nel 2005 da Wiring, una piattaforma per la prototipazione elettronica semplificata, destinata ad artisti, architetti e altri professionisti digiuni di elettronica e di informatica, realizzata da Hernando Barragán per la sua tesi di laurea (di cui Massimo Banzi, creatore di Arduino, era relatore) presso l’Interaction Design Institute di Ivrea.

<img src="img/s02-1.jpg" alt="Slide 9 - immagine 1" width="240"> <img src="img/s09-2.png" alt="Slide 9 - immagine 2" width="240">

*Immagini: un prototipo su basetta; schermata dell’ambiente di sviluppo Wiring.*

---

## Slide 10 — Il team di sviluppo e il nome Arduino

Massimo Banzi (a destra nell’immagine) ad Ivrea insieme al suo team di sviluppo originale di Arduino David Cuartielles, Tom Igoe, Gianluca Martino e Davide Mellis.

Il nome Arduino nasce da quello di una caffetteria di Ivrea frequentata da alcuni dei fondatori del progetto. Arduino d’Ivrea è stato re d’Italia dal 1002 al 1014.

<img src="img/s10-1.jpg" alt="Slide 10 - immagine 1" width="240"> <img src="img/s10-2.jpg" alt="Slide 10 - immagine 2" width="240">

*Immagini: foto del team di sviluppo; la caffetteria di Ivrea.*

---

## Slide 11 — Banzi promuove Arduino in diversi seminari

<img src="img/s11-1.jpg" alt="Slide 11 - immagine 1" width="480">

*Immagine: foto con Massimo Banzi a un seminario.*

---

## Slide 12 — I Makers utilizzatori di Arduino

> I Maker sono personaggi interessanti: non sono nerd, anzi sono dei tipi piuttosto fighi che si interessano di tecnologia, design, arte, sostenibilità, modelli di business alternativi. Vivono di comunità online, software e hardware open source ma anche del sogno di inventare qualcosa da produrre autonomamente, per vivere delle proprie invenzioni. In un momento di crisi si inventano il loro lavoro invece che cercarne uno classico.
>
> (da un’intervista a Massimo Banzi su Wired)

---

## Slide 13 — Open Source

L'Open Source, o software a codice aperto, si riferisce a un modello di sviluppo software in cui il codice sorgente del programma è reso disponibile al pubblico. Questo significa che chiunque può visualizzare, modificare e distribuire il codice del software. L'idea fondamentale dietro l'Open Source è la condivisione e la collaborazione, che favoriscono lo sviluppo di software più trasparente, flessibile e accessibile.

Le licenze Open Source consentono agli sviluppatori di utilizzare, modificare e distribuire il software senza restrizioni e affermano la libertà degli utenti di eseguire, studiare, modificare e distribuire il software a loro volta. Questo modello ha portato alla creazione di una vasta comunità di sviluppatori che contribuiscono alla crescita e all'evoluzione continua di molti progetti software.

Un esempio ben noto di software Open Source è il sistema operativo Linux, insieme a molti altri progetti come Apache, MySQL, Python e molti altri. L'approccio Open Source ha dimostrato di essere efficace non solo nello sviluppo di software, ma anche in molte altre aree, come l'hardware, la scienza e l'istruzione. La filosofia dell'Open Source promuove la condivisione delle conoscenze e la collaborazione, contribuendo così a creare un ambiente più aperto e innovativo.

Il codice sorgente del software Arduino è aperto e accessibile al pubblico. Questo permette agli sviluppatori di esaminare, modificare e migliorare il firmware secondo le proprie esigenze. Arduino ha una vasta e attiva comunità di sviluppatori e appassionati. L'approccio Open Source di Arduino ha contribuito a rendere l'elettronica e la programmazione di microcontroller più accessibili. Il fatto che il software e l'hardware siano aperti ha permesso a molte persone di imparare e contribuire alla comunità Arduino.

---

## Slide 14 — Open hardware

L'Open Hardware, o hardware a codice aperto, segue una filosofia simile all'Open Source applicata al software, ma si estende al mondo hardware. Si tratta di condividere il progetto e il design di componenti hardware, consentendo a chiunque di accedere, modificare, distribuire e utilizzare liberamente le specifiche hardware.

Le principali caratteristiche dell'Open Hardware includono la disponibilità del design hardware, la documentazione completa e la possibilità per gli utenti di creare, modificare e condividere le proprie versioni del prodotto. Questo approccio mira a promuovere la collaborazione, la trasparenza e l'innovazione nell'ambito della progettazione hardware.

Ci sono numerosi progetti e iniziative Open Hardware che coprono una vasta gamma di dispositivi, dai microcontrollori alle schede madri, passando per droni e stampanti 3D. Un esempio ben noto è Arduino, una piattaforma di sviluppo di hardware a sorgente aperta, utilizzata per la creazione di progetti e prototipi elettronici.

L'Open Hardware offre una maggiore libertà agli sviluppatori e agli appassionati, permettendo loro di comprendere appieno il funzionamento dei dispositivi, modificarli per adattarli alle proprie esigenze e condividere le loro modifiche con la comunità. Questo approccio contribuisce a favorire l'innovazione e la collaborazione nella progettazione di hardware.

---

## Slide 15 — Cosa permette di fare

Con Arduino si possono realizzare rapidamente e in modo abbastanza semplice piccoli dispositivi come controllori di luci, di velocità per motori, sensori di luce, temperatura e umidità e molti altri progetti che utilizzano sensori, attuatori e comunicazione con altri dispositivi.

Ecco alcuni dei principali utilizzi delle schede Arduino:

- Progetti di Elettronica e Prototipazione
- Progetti Domotici
- Robotica
- Monitoraggio Ambientale
- Arte Interattiva e Installazioni
- Strumenti Musicali Elettronici
- Progetti Educativi
- Automazione Industriale a Scala Ridotta
- E tanto altro…

<img src="img/s15-1.png" alt="Slide 15 - immagine 1" width="240"> <img src="img/s15-2.png" alt="Slide 15 - immagine 2" width="240"> <img src="img/s15-3.jpg" alt="Slide 15 - immagine 3" width="240"> <img src="img/s15-4.jpg" alt="Slide 15 - immagine 4" width="240">

*Immagini di esempio: illustrazione di Arduino al centro di dispositivi connessi; [kit domotica](https://www.auselectronicsdirect.com.au/smart-home-automation-starter-kit-for-arduino-proj) (casa in legno); [mini radar a ultrasuoni](https://it.bestdealplus.com/product/22267237/Regali-di-natale-Mini-Radar-ultrasuoni-Radar-Maker-Open-Source-Arduino-Project-Tft-Lcd-Screen-Detection-Robot-Dlya-detej) con display TFT; robot cingolato ([fonte](https://www.facebook.com/mageshb88/photos/a.373468973090957/374219516349236)).*

---

## Slide 16 — Hardware

*(Slide di sezione)*

---

## Slide 17 — Arduino Boards

*(Slide di sezione)*

---

## Slide 18 — Arduino Boards

<img src="img/s18-1.png" alt="Slide 18 - immagine 1" width="240"> <img src="img/s18-2.jpg" alt="Slide 18 - immagine 2" width="240">

*Immagini: Arduino UNO; Arduino Nano.*

---

## Slide 19 — Arduino Boards

<img src="img/s19-1.png" alt="Slide 19 - immagine 1" width="240"> <img src="img/s19-2.png" alt="Slide 19 - immagine 2" width="240">

*Immagini: Arduino UNO, vista dal retro ([descrizione della scheda Arduino UNO](https://win.adrirobot.it/arduino/arduino_UNO/scheda_arduino_UNO.htm)); Arduino Nano 33 IoT.*

---

## Slide 20 — Arduino Boards

<img src="img/s20-1.jpg" alt="Slide 20 - immagine 1" width="240"> <img src="img/s20-2.png" alt="Slide 20 - immagine 2" width="240"> <img src="img/s20-3.png" alt="Slide 20 - immagine 3" width="240"> <img src="img/s20-4.png" alt="Slide 20 - immagine 4" width="240">

*Immagini: panoramica delle schede Arduino; Arduino Nano; scheda didattica con connettori numerati; Arduino Leonardo.*

---

## Slide 21 — Shield

<img src="img/s21-1.png" alt="Slide 21 - immagine 1" width="240"> <img src="img/s21-2.png" alt="Slide 21 - immagine 2" width="240"> <img src="img/s21-3.png" alt="Slide 21 - immagine 3" width="240"> <img src="img/s21-4.png" alt="Slide 21 - immagine 4" width="240"> <img src="img/s21-5.png" alt="Slide 21 - immagine 5" width="240"> <img src="img/s21-6.png" alt="Slide 21 - immagine 6" width="240">

*Immagini: esempi di shield (schede di espansione) per Arduino: shield impilati con display LCD, shield con display e joystick, shield GSM, shield con display a 7 segmenti, Grove Base Shield, raccolta di shield vari.*

---

## Slide 22 — Segnali analogici e digitali

*(Slide di sezione)*

---

## Slide 23 — Analogico vs Digitale

<img src="img/s23-1.png" alt="Slide 23 - immagine 1" width="240"> <img src="img/s23-2.png" alt="Slide 23 - immagine 2" width="240"> <img src="img/s23-3.png" alt="Slide 23 - immagine 3" width="240"> <img src="img/s23-4.png" alt="Slide 23 - immagine 4" width="240">

*Immagini: orologio analogico e orologio digitale; segnale analogico continuo e segnale digitale a due livelli (HIGH/LOW); campionamento di un segnale con frequenze diverse (13, 7 e meno di 4 campioni per ciclo); sinusoide quantizzata con codici binari.*

---

## Slide 24 — Conversione di un segnale Analogico in digitale

Grazie al convertitore Analogico digitale presente all’interno del microcontrollore possiamo acquisire una tensione come numero, per poi elaborarla all’interno del nostro programma.

Il segnale analogico di ingresso deve avere un'ampiezza compresa tra l’alimentazione del convertitore (Con Arduino Uno 0-5V)

<img src="img/s24-1.png" alt="Slide 24 - immagine 1" width="480">

*Immagine: schema a blocchi — segnale analogico → convertitore analogico digitale → codice binario.*

---

## Slide 25 — Dispositivi analogici

<img src="img/s25-1.png" alt="Slide 25 - immagine 1" width="240"> <img src="img/s25-2.png" alt="Slide 25 - immagine 2" width="240"> <img src="img/s25-3.png" alt="Slide 25 - immagine 3" width="240"> <img src="img/s25-4.png" alt="Slide 25 - immagine 4" width="240"> <img src="img/s25-5.png" alt="Slide 25 - immagine 5" width="240">

*Immagini (moduli Grove): potenziometro a slitta, sensore di luminosità, potenziometro rotativo, sensore di suono, sensore di temperatura.*

---

## Slide 26 — Dispositivi digitali (input o output)

<img src="img/s26-1.png" alt="Slide 26 - immagine 1" width="240"> <img src="img/s26-2.png" alt="Slide 26 - immagine 2" width="240"> <img src="img/s26-3.png" alt="Slide 26 - immagine 3" width="240"> <img src="img/s26-4.png" alt="Slide 26 - immagine 4" width="240"> <img src="img/s26-5.png" alt="Slide 26 - immagine 5" width="240">

*Immagini (moduli Grove): sensore touch, LED, pulsante, sensore PIR, buzzer.*

---

## Slide 27 — Dispositivi di Input e di Output

*(Slide di sezione)*

---

## Slide 28 — Dispositivi di Output

<img src="img/s26-2.png" alt="Slide 28 - immagine 1" width="240"> <img src="img/s26-5.png" alt="Slide 28 - immagine 2" width="240">

*Immagini (moduli Grove): LED, buzzer.*

---

## Slide 29 — Dispositivi di Input

<img src="img/s26-1.png" alt="Slide 29 - immagine 1" width="240"> <img src="img/s26-3.png" alt="Slide 29 - immagine 2" width="240"> <img src="img/s26-4.png" alt="Slide 29 - immagine 3" width="240">

*Immagini (moduli Grove): sensore touch, pulsante, sensore PIR.*

---

## Slide 30 — Sensori e attuatori

*(Slide di sezione)*

---

## Slide 31 — Sensori (lettura del valore di una grandezza fisica)

| touch | tocco | pir | luminosità | suono | temperatura |
|-------|-------|-----|------------|-------|-------------|

<img src="img/s26-1.png" alt="Slide 31 - immagine 1" width="240"> <img src="img/s26-3.png" alt="Slide 31 - immagine 2" width="240"> <img src="img/s26-4.png" alt="Slide 31 - immagine 3" width="240"> <img src="img/s25-2.png" alt="Slide 31 - immagine 4" width="240"> <img src="img/s25-4.png" alt="Slide 31 - immagine 5" width="240"> <img src="img/s25-5.png" alt="Slide 31 - immagine 6" width="240">

*Immagini dei moduli Grove corrispondenti (sensore touch, pulsante, PIR, sensore di luce, microfono, sensore di temperatura).*

---

## Slide 32 — Attuatori (convertono un valore digitale in grandezza fisica)

| Motori | Suono | Servomotore | Buzzer |
|--------|-------|-------------|--------|

<img src="img/s26-5.png" alt="Slide 32 - immagine 1" width="240"> <img src="img/s32-2.png" alt="Slide 32 - immagine 2" width="240"> <img src="img/s32-3.jpg" alt="Slide 32 - immagine 3" width="240"> <img src="img/s32-4.jpg" alt="Slide 32 - immagine 4" width="240">

*Immagini: motore DC, altoparlante, servomotore, buzzer.*

---

## Slide 33 — L’ambiente di sviluppo

*(Slide di sezione)*

---

## Slide 34 — IDE per Arduino

*(Slide di sezione)*

---

## Slide 35 — IDE Arduino, le librerie

- [Integrated Development Environment Arduino](https://www.arduino.cc/en/guide/environment#) ([download](https://www.arduino.cc/en/software)) il software che ci permette di programmare le nostre schede Arduino — versione cloud: [app.arduino.cc](https://app.arduino.cc/)
- Arduino mette a disposizione del programmatore diverse [librerie](https://www.arduino.cc/reference/en/) immediatamente utilizzabili.
- E’ anche possibile [installare librerie aggiuntive](https://docs.arduino.cc/software/ide-v1/tutorials/installing-libraries) messe a disposizione della grandissima comunità di sviluppatori che gravita attorno ad Arduino

<img src="img/s35-1.png" alt="Slide 35 - immagine 1" width="240"> <img src="img/s35-2.png" alt="Slide 35 - immagine 2" width="240">

*Immagini: schermata dell’editor Arduino; pagina della Language Reference.*

---

## Slide 36 — Alternative all’IDE ufficiale - VsCode

Visual Studio Code è un editor di codice sorgente, multipiattaforma, sviluppato da Microsoft a partire dal 2015, si può utilizzare per lo sviluppo con diversi linguaggi di programmazione. E’ possibile utilizzare diversi plugin che sono disponibili sul repository. Anche per programmare con Arduino è disponibile un apposito plugin. [[tutorial](https://learn.sparkfun.com/tutorials/efficient-arduino-programming-with-arduino-cli-and-visual-studio-code/all)]

Altri riferimenti:

- [VS Code + PlatformIO IDE per ESP32/ESP8266/Arduino](https://randomnerdtutorials.com/vs-code-platformio-ide-esp32-esp8266-arduino/)
- [How to use Visual Studio Code for Arduino](https://maker.pro/arduino/tutorial/how-to-use-visual-studio-code-for-arduino)

<img src="img/s36-1.jpg" alt="Slide 36 - immagine 1" width="240"> <img src="img/s36-2.jpg" alt="Slide 36 - immagine 2" width="240">

*Immagini: estensione Arduino per VS Code; loghi di VS Code, PlatformIO e Arduino.*

---

## Slide 37 — Alternative all’IDE ufficiale - VS Code and PlatformIO IDE

- [Installazione di VS Code](https://code.visualstudio.com/)
- [Installing PlatformIO IDE Extension on VS Code](https://platformio.org/install/ide?install=vscode)
- [Platformio Docs](https://docs.platformio.org/en/latest/)

---

## Slide 38 — Simulazione Online

*(Slide di sezione)*

---

## Slide 39 — Ambienti di sviluppo per la simulazione online

- [Wokwi](https://wokwi.com/)
- [Tinkercad](https://www.tinkercad.com/)

<img src="img/s39-1.png" alt="Slide 39 - immagine 1" width="240"> <img src="img/s39-2.png" alt="Slide 39 - immagine 2" width="240">

*Immagini: home page di Wokwi; editor dei circuiti di Tinkercad con Arduino UNO e LED.*

---

## Slide 40 — Codecraft

*(Slide di sezione)*

---

## Slide 41 — Codecraft

- [Codecraft](https://ide.tinkergen.com/) è un software di programmazione grafica adatto a chi sta imparando a programmare.
- Si basa sul linguaggio Scratch 3.0 e consente la programmazione semplicemente "trascinando e rilasciando" i blocchi.
- Oltre alla capacità di Scratch di programmare giochi o animazioni interattive, Codecraft supporta anche una varietà di dispositivi hardware comuni, consentendo l'integrazione hardware e software, il che rende la programmazione ancora più divertente.

<img src="img/s41-1.png" alt="Slide 41 - immagine 1" width="480">

*Immagine: l’editor a blocchi di Codecraft.*

---

## Slide 42 — La programmazione

*(Slide di sezione)*

---

## Slide 43 — Gli sketch

*(Slide di sezione)*

---

## Slide 44 — Gli sketch e i blocchi Setup e Loop

- I programmi per arduino sono chiamati [Sketches](https://www.arduino.cc/en/Tutorial/Sketch) e sono file con estensione `.ino`. Sono dei programmi scritti in linguaggio C o C++.
- All’interno degli Sketches sono sempre presenti due funzioni particolari chiamate Setup e Loop
- La routine “[`void setup()`](https://www.arduino.cc/reference/en/language/structure/sketch/setup/)” serve per inizializzare hardware e software, la funzione verrà eseguita solo una volta, dopo ogni accensione o reset della scheda Arduino.
- La routine “[`void loop()`](https://www.arduino.cc/reference/en/language/structure/sketch/loop/)” esegue all’infinito il codice scritto al suo interno. Il software di un sistema embedded rimane in esecuzione fino a quando non togliamo l’alimentazione o diamo un reset.

---

## Slide 45 — Configurazione dell’hardware

*(Slide di sezione)*

---

## Slide 46 — Istruzioni pinMode(), digitalWrite() e digitalRead()

- [`pinMode()`](https://docs.arduino.cc/language-reference/en/functions/digital-io/pinMode/) Configura il pin specificato in modo che si comporti come input o output.
- [`digitalWrite()`](https://www.arduino.cc/reference/en/language/functions/digital-io/digitalwrite/) Scrive un valore [ALTO o BASSO](https://www.arduino.cc/reference/en/language/variables/constants/constants/) su un pin digitale. Se il pin è stato configurato come OUTPUT con `pinMode()`, la sua tensione sarà impostata al valore corrispondente: 5V (o 3.3V su schede 3.3V) per HIGH, 0V (ground) per LOW.
- [`digitalRead()`](https://www.arduino.cc/reference/en/language/functions/digital-io/digitalread/) Legge il valore da un pin digitale specificato, [HIGH o LOW](https://www.arduino.cc/reference/en/language/variables/constants/constants/).

<img src="img/s46-1.png" alt="Slide 46 - immagine 1" width="240"> <img src="img/s46-2.png" alt="Slide 46 - immagine 2" width="240">

*Esempi (immagini):*

```cpp
//Configuro il pin RC_PIN come pin di uscita
pinMode(RC_PIN, OUTPUT);
pinMode(A0, INPUT);

//Impostiamo 5V sul pin 5 (RC_PIN)
digitalWrite(RC_PIN, HIGH);
```

---

## Slide 47 — Istruzioni pinMode()

Quando un pin è configurato come **OUTPUT**, Arduino può generare un segnale digitale su quel pin.

- **Stato HIGH (5V):** Il pin emette una tensione di 5V (o 3.3V, a seconda della scheda Arduino utilizzata). Questo stato è interpretato come 1 logico (vero, acceso).
- **Stato LOW (0V):** Il pin emette una tensione di 0V. Questo stato è interpretato come 0 logico (falso, spento).

Quando un pin è configurato come **INPUT**, Arduino può leggere un segnale digitale applicato a quel pin.

- **Valori prossimi a 5V:** Sono interpretati come 1 logico (HIGH). Arduino rileva una tensione vicina a 5V come un segnale alto.
- **Valori prossimi a 0V:** Sono interpretati come 0 logico (LOW). Arduino rileva una tensione vicina a 0V come un segnale basso.

```cpp
pinMode(13, OUTPUT);     // Imposta il pin 13 come uscita digitale
digitalWrite(13, HIGH);  // Accende il pin 13 (5V)
digitalWrite(13, LOW);   // Spegne il pin 13 (0V)
```

```cpp
pinMode(2, INPUT);              // Imposta il pin 2 come ingresso digitale
int valorePin = digitalRead(2); // Legge il valore del pin 2 (HIGH o LOW)
```

<img src="img/s47-1.png" alt="Slide 47 - immagine 1" width="240"> <img src="img/s47-2.png" alt="Slide 47 - immagine 2" width="240"> <img src="img/s47-3.png" alt="Slide 47 - immagine 3" width="240">

*Immagine: schema — PIN OUT di Arduino collegato a una resistenza e a un LED; PIN INPUT collegato a un pulsante verso VDD con resistenza di pull-down.*

---

## Slide 48 — Funzioni di base di supporto ai programmi

*(Slide di sezione)*

---

## Slide 49 — L’istruzione delay() e delayMicroseconds()

- L’esecuzione delle singole istruzione, dipende dalla velocità del clock del microcontrollore ed è solitamente molto veloce, parliamo di µsec
- L'istruzione [`delay(int millisecondi);`](https://www.arduino.cc/reference/en/language/functions/time/delay/) in Arduino è una funzione che mette in pausa l'esecuzione del programma per un certo periodo di tempo specificato in millisecondi.
- L’istruzione [`delayMicroseconds(int microsecondi);`](https://www.arduino.cc/reference/en/language/functions/time/delaymicroseconds/) blocca il microcontrollore per il tempo indicato
- Queste istruzioni sono spesso utilizzata per controllare il ritmo di esecuzione di uno sketch, consentendo, ad esempio, di creare pause o intervalli specifici tra le istruzioni. Tuttavia, è importante notare che l'utilizzo eccessivo di `delay()` può rendere il programma non responsivo, specialmente in progetti più complessi che richiedono un controllo più preciso del tempo.
- Per mitigare questo problema, in molti casi è preferibile utilizzare il concetto di programmazione a stati o la gestione del tempo basata su interruzioni (`millis()`), che consente al programma di eseguire altre operazioni durante i periodi di attesa, rendendo così il sistema più reattivo.

---

## Slide 50 — Esempio: lampeggio led

Per far lampeggiare un led possiamo usare le istruzioni `digitalWrite(LED_PIN, HIGH)` e `digitalWrite(LED_PIN, LOW)` alternate ad un ritardo

```cpp
void setup() {
  // initialize digital pin2  as an output.
  pinMode(2, OUTPUT);
}
// the loop function runs over and over again forever
void loop() {
  digitalWrite(2, HIGH); //turn the LED on (HIGH is the voltage level)
  delay(500);            //wait for 0.5 second
  digitalWrite(2, LOW);  //turn the LED off by making the voltage LOW
  delay(500);            //wait for 0.5 second
}
```

<img src="img/s50-1.jpg" alt="Slide 50 - immagine 1" width="240"> <img src="img/s50-2.png" alt="Slide 50 - immagine 2" width="240">

*Immagini: modulo [Grove - Red LED](https://wiki.seeedstudio.com/Grove-Red_LED/) collegato a un Base Shield; diagramma temporale — LED acceso 500 ms (5 V) e spento 500 ms (GND = 0 V), periodo 1000 ms.*

---

## Slide 51 — I diodi Led

*(Slide di sezione)*

---

## Slide 52 — I Diodi

*(Slide di sezione)*

---

## Slide 53 — Il diodo

Il diodo è un componente elettronico a due terminali la cui funzione ideale è quella di permettere il flusso di corrente elettrica in un verso (dall’anodo al catodo) e di bloccarla quasi totalmente nell'altro.

<img src="img/s53-1.jpg" alt="Slide 53 - immagine 1" width="240"> <img src="img/s53-2.png" alt="Slide 53 - immagine 2" width="240">

*Immagini: vari tipi di diodi; simbolo elettrico del diodo (Anode → Cathode).*

---

## Slide 54 — Gli inventori del diodo

Il primo diodo funzionante è stato realizzato nel 1905 dall’inventore britannico Sir John Ambrose Fleming sulla base degli studi nel 1873 del fisico britannico Frederick Guthrie e gli esperimenti di Thomas Alva Edison nel 1880.

Fleming pensò di costruire un rivelatore delle oscillazioni radioelettriche composto da due elettrodi racchiusi in un bulbo di vetro a vuoto: l'uno (il catodo) è elettricamente riscaldato ed emette elettroni; l'altro (l'anodo) riceve gli elettroni.

In tal modo la corrente elettrica scorre in una sola direzione. Da qui il nome di valvola termoionica perché basata sull'effetto termoelettrico; o semplicemente di "diodo" perché composta di due elettrodi.

<img src="img/s54-1.png" alt="Slide 54 - immagine 1" width="480">

*Immagine: ritratto di John Ambrose Fleming.*

---

## Slide 55 — Diodo led

*(Slide di sezione)*

---

## Slide 56 — Il diodo led

<img src="img/s56-1.png" alt="Slide 56 - immagine 1" width="240"> <img src="img/s56-2.png" alt="Slide 56 - immagine 2" width="240"> <img src="img/s56-3.png" alt="Slide 56 - immagine 3" width="240"> <img src="img/s56-4.png" alt="Slide 56 - immagine 4" width="240"> <img src="img/s56-5.png" alt="Slide 56 - immagine 5" width="240">

*Immagini:*

- *LED di vari colori; LED acceso con indicazione dei terminali + e −;*
- *struttura interna del LED: Epoxy lens/case, Wire bond, Reflective cavity, Semiconductor die, Anvil, Post, Leadframe, Flat spot; Anode (+), Cathode (−);*
- *identificazione di anodo e catodo e simbolo elettrico;*
- *diodi LED diam. 5 mm: tacca di riferimento, anodo (A), catodo (K), simbolo. “NB. la diversa lunghezza dei reofori individua i rispettivi terminali” ([descrizione del diodo LED](http://laboratorioscolastico.altervista.org/it_IT/breve-descrizione-del-diodo-led-passando-per-il-diodo-a-giunzione/)).*

---

## Slide 57 — Il diodo led

Il diodo a emissione di luce (LED Light Emitting Diode), in elettronica, indica un dispositivo optoelettronico che sfrutta la capacità di alcuni materiali semiconduttori di emettere radiazioni elettromagnetiche nello spettro del visibile (rosso, verde, blu, giallo, bianco) e dell’invisibile (infrarosso).

I led infrarossi sono utilizzati per l’invio di dati (telecomandi).

Il primo LED fu sviluppato nel 1962. Negli anni novanta, vennero realizzati LED con efficienza sempre più elevata e in una gamma di colori sempre maggiore, realizzando anche luce bianca. Parallelamente, è aumentata la quantità di luce emessa a livelli competitivi con quelli delle comuni lampadine. Nell'illuminotecnica, il LED si configura come una tecnologia ad alta efficienza che garantisce un ottimo risparmio energetico. [[wikipedia](https://it.wikipedia.org/wiki/LED)]

---

## Slide 58 — Il diodo led

I primi diodi ad emissione luminosa erano disponibili solo nel colore rosso. Venivano utilizzati come indicatori nei circuiti elettronici, nei display a sette segmenti e negli optoisolatori. Successivamente, ne vennero sviluppati alcuni che emettevano luce gialla e verde e vennero realizzati dispositivi che integravano due LED.

I vari tipi di diodi led conducono corrente (e quindi emettono luce) solo quando la tensione di polarizzazione diretta applicata tra l’anodo e il catodo supera un certo valore, che dipende dalla lunghezza d’onda emessa (colore).

| Tipologia LED | tensione di giunzione V<sub>f</sub> (volt) |
|---|---|
| Colore infrarosso | 1,3 |
| Colore rosso | 1,8 |
| Colore giallo | 1,9 |
| Colore verde | 2,0 |
| Colore arancione | 2,0 |
| Flash blu/bianco | 3,0 |
| Colore Blu | 3,5 |
| Colore Ultravioletto | 4 ÷ 4,5 |

<img src="img/s58-1.png" alt="Slide 58 - immagine 1" width="480">

---

## Slide 59 — Datasheet

- **Corrente massima ammissibile:** tipicamente accettano correnti tra 1 e 20mA. Prima di ogni utilizzo bisogna verificare con il data sheet la corrente massima utilizzabile.
- **Tensione di breakdown:** Tensione massima inversa applicabile ai capi del diodo senza danneggiarlo.
- **Lunghezza d’onda:** E’ la lunghezza d’onda della radiazione elettromagnetica emessa, che nello spettro del visibile corrisponde a colori differenti
- **Datasheet:** Nei datasheet (es. [led smd](https://www.farnell.com/datasheets/3122976.pdf)) troviamo l’elenco completo delle caratteristiche elettriche del diodo. Come ad esempio: intensità luminosa, potenza dissipata, ecc.

---

## Slide 60 — Tipologie di led

- led smd
- led a foro passante
- led bicolore
- rgb led
- [led ad alta potenza](https://it.rs-online.com/web/p/led/2285988/)

<img src="img/s60-1.png" alt="Slide 60 - immagine 1" width="240"> <img src="img/s60-2.png" alt="Slide 60 - immagine 2" width="240"> <img src="img/s60-3.png" alt="Slide 60 - immagine 3" width="240"> <img src="img/s60-4.png" alt="Slide 60 - immagine 4" width="240"> <img src="img/s60-5.png" alt="Slide 60 - immagine 5" width="240"> <img src="img/s60-6.png" alt="Slide 60 - immagine 6" width="240">

*Immagini: LED SMD, LED a foro passante, LED bicolore, LED RGB (4 terminali), spettro della luce visibile con le lunghezze d’onda dei colori.*

---

## Slide 61 — Polarizzazione del diodo led

Per dimensionare un circuito con diodo bisogna recuperare dal datasheet la corrente di lavoro I<sub>F</sub>, la tensione di polarizzazione diretta V<sub>F</sub> (Vγ).

Ipotizziamo di avere un diodo rosso a foro passante da 5mm con:

```
Vcc = 5V              Vcc - Vγ - VR = 0
Vγ  = 2V              5 - 2 - R·I = 0
R   = ?               R = (5 - 2) / (15·10⁻³) = 200 Ω ≃ 180 Ω
I   = 15mA
```

<img src="img/s61-1.png" alt="Slide 61 - immagine 1" width="240"> <img src="img/s61-2.png" alt="Slide 61 - immagine 2" width="240">

*Immagine: circuito con generatore da 5V, LED (Vγ) e resistenza R (VR) in serie.*

---

## Slide 62 — Diodi led con package SMD

| Size Code (Inch) | Size Code (Metric) | Approximate Size (Inch) | Approximate Size (Metric) |
|---|---|---|---|
| 0402 | 1005* | .04" x .02" | 1.0 x 0.5mm |
| 0504 | 1210* | .05" x .04" | 1.2 x 1.0mm |
| 0603 | 1508 | .06" x .03" | 1.5 x 0.8mm |
| 0805 | 2012 | .08" x .05" | 2.0 x 1.2mm |
| 1005* | 2512 | .10" x .05" | 2.5 x 1.2mm |
| 1206 | 3216 | .12" x .06" | 3.2 x 1.6mm |
| 1210* | 3225 | .12" x .10" | 3.2 x 2.5mm |
| 1812 | 4532 | .18" x .12" | 4.5 x 3.2mm |
| 2225 | 5664 | .22" x .25" | 5.6 x 6.4mm |

<img src="img/s62-1.png" alt="Slide 62 - immagine 1" width="240"> <img src="img/s62-2.jpg" alt="Slide 62 - immagine 2" width="240">

*Immagine: confronto delle dimensioni dei package SMD (0402, 0603, 0805, 1206, 1210) accanto a un righello.*

---

## Slide 63 — La breadboard per la prototipazione di circuiti

*(Slide di sezione)*

---

## Slide 64 — La breadboard per la prototipazione di circuiti

*(Slide di sezione)*

---

## Slide 65 — La Breadboard

E’ utilizzata per realizzare prototipi di circuiti elettronici. Non necessita la saldatura dei componenti elettronici come avviene per la basetta mille fori o i circuiti stampati quindi è riutilizzabile.

<img src="img/s65-1.png" alt="Slide 65 - immagine 1" width="240"> <img src="img/s65-2.jpg" alt="Slide 65 - immagine 2" width="240"> <img src="img/s65-3.png" alt="Slide 65 - immagine 3" width="240">

*Immagini: breadboard con morsetti di alimentazione, breadboard standard, mini breadboard.*

---

## Slide 66 — La Breadboard

Le breadboard sono dispositivi di prototipazione che consentono di testare progetti di circuiti elettronici. I componenti del circuito sono interconnessi inserendo cavi nei fori della breadboard e utilizzando cavi jumper per completare il circuito quando necessario.

<img src="img/s66-1.png" alt="Slide 66 - immagine 1" width="480">

*Immagine: sezione di una breadboard con un LED inserito: (1) terminale del componente, (2) cavo jumper, (3) clip metallica interna. Fonte: [make.playpiper.com](https://make.playpiper.com/).*

---

## Slide 67 — La Breadboard

I fori nella breadboard sono allineati con clip metalliche perché il metallo conduce l'elettricità e consente alla corrente di fluire. I fori nel breadboard sono collegati da clip metalliche nel modello mostrato dalle linee verdi nell'immagine qui a fianco:

<img src="img/s67-1.png" alt="Slide 67 - immagine 1" width="480">

*Immagine: breadboard con i collegamenti interni evidenziati in verde: (1) colonne di 5 fori nella zona centrale, (2) linee di alimentazione orizzontali.*

---

## Slide 68 — La Breadboard

<img src="img/s68-1.png" alt="Slide 68 - immagine 1" width="240"> <img src="img/s68-2.png" alt="Slide 68 - immagine 2" width="240"> <img src="img/s68-3.png" alt="Slide 68 - immagine 3" width="240">

*Immagini: schema dei collegamenti interni; vista dal basso della breadboard con le clip metalliche verticali e la clip di alimentazione orizzontale estratta; rimozione del retro adesivo.*

---

## Slide 69 — La Breadboard

- [How to Use a Breadboard](https://www.sciencebuddies.org/science-fair-projects/references/how-to-use-a-breadboard)
- [Come si usa una breadboard?](https://www.youtube.com/watch?v=MWAUuFn9Meg) (video)
- [Cos'è una BreadBoard e come si usa](https://www.youtube.com/watch?v=zcoq6UtXQwY) (video)
- [Tinkercad – Introducing the Breadboard](https://api-reader.tinkercad.com/things/newv2?tenant=circuits&lessonid=E7IAPJMJ1CEMK7H&projectid=O2OZ3UNJ3OPN41A&collectionid=O2OZ3UNJ3OPN41A&title=Introducing%20the%20Breadboard&redirectTarget=/join)

<img src="img/s69-1.png" alt="Slide 69 - immagine 1" width="240"> <img src="img/s69-2.jpg" alt="Slide 69 - immagine 2" width="240">

---

## Slide 70 — Montaggio circuito su Breadboard

<img src="img/s70-1.jpg" alt="Slide 70 - immagine 1" width="480">

*Immagine: circuito ordinato su breadboard con integrato, DIP switch e resistenze.*

---

## Slide 71 — Montaggio disordinato da non imitare

- per sostituire un integrato siamo costretti a smontare gran parte del circuito
- non è rispettato il colore dei fili collegati all’alimentazione
- ottimo invece la parte di rame inserita nella breadboard

<img src="img/s71-1.jpg" alt="Slide 71 - immagine 1" width="480">

*Immagine: montaggio disordinato con DIP switch, integrati e LED.*

---

## Slide 72 — Montaggi a confronto

<img src="img/s72-1.jpg" alt="Slide 72 - immagine 1" width="240"> <img src="img/s72-2.jpg" alt="Slide 72 - immagine 2" width="240">

*Immagini: confronto tra un montaggio disordinato e uno ordinato ([display a 7 segmenti multiplexati](https://www.codeproject.com/Articles/441038/7-Segment-Display-Multiplexing-Control-with-Parall), [orologio su breadboard](https://www.instructables.com/Common-IC-Breadboard-Clock/)).*

---

## Slide 73 — Schema elettrico e montaggio a confronto

<img src="img/s73-1.jpg" alt="Slide 73 - immagine 1" width="240"> <img src="img/s73-2.png" alt="Slide 73 - immagine 2" width="240">

*Immagini: montaggio su breadboard con display a 7 segmenti a 3 cifre e corrispondente schema elettrico.*

---

## Slide 74 — Montaggio

Una corretta alimentazione è fondamentale per il funzionamento del circuito, ma soprattutto evita il danneggiamento dei componenti. Per poter controllare facilmente una corretta alimentazione usiamo questa convenzione dei colori:

- colori per l’alimentazione: nero gnd (0V), rosso 5V, segnali di altro colore
- parte non isolata circa 7mm
- compromesso tra ordine e velocità di montaggio

---

## Slide 75 — Consigli di utilizzo

- Non usare fili di rame di diametro eccessivo, per non deformare il connettore interno (clip metallica)
- Non usare fili troppo lunghi per i collegamenti in modo da ottenere un montaggio ordinato
- Cercare di mantenere un layout di montaggio simile a quello dello schema elettrico in modo da semplificarne il collaudo
- Evitare il passaggio dei fili sopra i circuiti stampati in modo da semplificarne la eventuale sostituzione

---

## Slide 76 — Pinza a becco piatto, pinza tronchesina, forbice elettricista

<img src="img/s76-1.png" alt="Slide 76 - immagine 1" width="240"> <img src="img/s76-2.png" alt="Slide 76 - immagine 2" width="240"> <img src="img/s76-3.jpg" alt="Slide 76 - immagine 3" width="240">

*Immagini: pinza a becco piatto, tronchesina, forbice da elettricista.*

---

## Slide 77 — Esercitazione

*(Slide di sezione)*

---

## Slide 78 — Esercizi a e b

*(Slide di sezione)*

---

## Slide 79 — Esercizi a e b

- **Esercizio Base:** Lampeggio di un singolo led
- **Esercizio Intermedio:** Semaforo con tre led

<img src="img/s79-1.png" alt="Slide 79 - immagine 1" width="480">

*Immagine: sketch di esempio e simulazione con LED rosso e resistenza collegati al pin 4 di Arduino UNO:*

```cpp
void setup() {
  pinMode(4, OUTPUT);
}

void loop() {
  digitalWrite(4, HIGH);
  delay(200);
  digitalWrite(4, LOW);
  delay(200);
}
```

---

## Slide 80 — Esercizio c

Aggiungere nuove funzioni allo sketch Led.ino

---

## Slide 81 — Diodi led e Arduino

<img src="img/s81-1.png" alt="Slide 81 - immagine 1" width="480">

*Immagine: progetto Wokwi [“Led base base”](https://wokwi.com/projects/444696946921102337):*

```cpp
/** ****************************************************
* \mainpage "Led base base"
* @brief funzioni di base per la gestione di un led
* collegato ad Arduino
*
* https://wokwi.com/projects/444696946921102337
*
* @author Filippo Bilardo
* @version 1.0 13/10/25 versione iniziale
*/
//------------------------------------------------------
void led_rosso_configura() {
  pinMode(4, OUTPUT);
}

void led_rosso_5_lampeggi() {
  for(int i=0; i<5; i=i+1) {
    digitalWrite(4, HIGH);
    delay(200);
    digitalWrite(4, LOW);
    delay(200);
  }
}

//------------------------------------------------------
void setup() {
  led_rosso_configura();
  led_rosso_5_lampeggi();
}

void loop() {
  //
}
```

---

## Slide 82 — Esercizio c

Aggiungere allo sketch LED.ino ([vedi esempio](https://wokwi.com/projects/444696946921102337)) le seguenti funzionalità:

- implementare la funzione `led_verde_configura()` che configura il diodo led collegato ad un pin di Arduino
- creare le funzioni `void led_verde_accendi()` e `led_verde_spegni()` per l’accensione e lo spegnimento del led verde
- implementare la funzione `led_verde_10_lampeggi_1sec()` che faccia lampeggiare il led rosso ad intervalli di 1 sec per 10 volte. All’interno di questa funzione richiamare le funzioni `led_verde_accendi()` e `led_verde_spegni()`
- Testare le funzioni implementate

---

## Slide 83 — Esercizio d

(OPZIONALE) Aggiungere nuove funzioni allo sketch Led.ino

---

## Slide 84 — Diodi led e Arduino

<img src="img/s84-1.png" alt="Slide 84 - immagine 1" width="480">

*Immagine: progetto Wokwi [“Base led”](https://wokwi.com/projects/384439221893430273):*

```cpp
void led_configura() {
  pinMode(4, OUTPUT);
}
void led_accendi() {
  digitalWrite(4, HIGH);
}
void led_spegni() {
  digitalWrite(4, LOW);
}
void led_lampeggia(int nr) {
  for(int i=0; i< nr; i++) {
    led_accendi();
    delay(200);
    led_spegni();
    delay(200);
  }
}

void setup() {
  led_configura();
  led_lampeggia(4);
}

void loop() {
  // put your main code here, to run repeatedly:
}
```

---

## Slide 85 — Esercizio d

- implementare la funzione `led_rosso_lampeggia(int numero, int durata)` che faccia lampeggiare il led con l’intervallo di tempo e per il numero di lampeggi specificati. (nelle prossime esercitazioni vedremi il sovraccarico dei metodi, che permette di usare nomi di funzione già utilizzati)
- implementare un metodo `led_test(int numero)` che ci permetta di testare le funzionalità dello sketch creato. Ad esempio: test #1 accendi led; test #2 10 lampeggi di 200ms; etc. etc.

---

## Slide 86 — Valutazione

*(Slide di sezione)*

---

## Slide 87 — Griglia di valutazione

<img src="img/s87-1.png" alt="Slide 87 - immagine 1" width="480">

*Immagine: “Under construction”.*

Si ricorda l’importanza di svolgere e consegnare i progetti assegnati.

---

## Slide 88

<img src="img/s88-1.jpg" alt="Slide 88 - immagine 1" width="480">

*Slide con sola immagine: un robot sdraiato (chiusura).*

---

## Slide 89 — Link/Riferimenti

- <https://filippobilardo.it/>
- <https://github.com/filippo-bilardo>
- <https://www.youtube.com/channel/UCoBNbHeKNdgeXjMiWhXuH8A/playlists>

---

## Slide 90 — Revisioni

- v1.0 06/10/25 - [versione iniziale](https://docs.google.com/presentation/d/1sXn0vmkBQMC-PSVOkq3sDkB7aX_s323dJ2xUV_BmN9s/edit?slide=id.p#slide=id.p)
- v1.1 11/09/26 -
