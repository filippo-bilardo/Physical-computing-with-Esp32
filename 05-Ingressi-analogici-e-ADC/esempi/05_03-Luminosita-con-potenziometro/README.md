# Luminosità del LED con il potenziometro

> La manopola regola la luminosità di un LED, da spento a piena luminosità. Il codice ADC viene riscalato su 8 bit e usato come duty cycle di un segnale PWM a 5 kHz generato dall’hardware dell’ESP32: un primo assaggio del capitolo 06.

## Obiettivo e prerequisiti

Regolare con il potenziometro la luminosità di un LED, dal LED spento alla piena luminosità, usando il **PWM**. Leggi prima la [guida associata](../../05-Dal-potenziometro-alle-uscite.md), in particolare la sezione *Oltre i 50 Hz: verso il PWM*, e, se non l'hai ancora fatto, la [guida agli ambienti](../../../01-Introduzione-ESP32/02-Ambienti-di-sviluppo.md). Il PWM sarà approfondito nel [capitolo 06](../../../06-Output-analogici-e-DAC/01-Uscite-analogiche-PWM-e-DAC.md).

## File e dipendenze

- [Programma C++](cpp/cpp.ino) e [circuito Wokwi C++](cpp/diagram.json).
- [Programma MicroPython](micropython/main.py) e [circuito Wokwi MicroPython](micropython/diagram.json).
- C++: core **Arduino-ESP32 3.x** (funzioni `ledcAttach()` e `ledcWrite()`), nessuna libreria esterna. Le funzioni `ledcSetup()` e `ledcAttachPin()` dei vecchi esempi appartengono all'API 2.x e non vanno mescolate.
- MicroPython: firmware per ESP32 generico (ESP32-WROOM-32), moduli `machine` e `time` inclusi.

## Materiali e collegamenti

Scheda **ESP32 DEVKIT V1** con cavo USB dati, breadboard, cavetti e un potenziometro lineare da 10 kΩ, un LED e una resistenza da 220 Ω. Il circuito è lo stesso dell'[esempio 05_02](../05_02-Lampeggio-a-velocita-variabile/README.md): cambia solo il programma.

![Potenziometro su D34 e un LED su D18](../../img/05-05-collegamento-un-led.svg)

*Schema di collegamento sulla DEVKIT V1.*

| Da | A |
| --- | --- |
| Potenziometro, estremo VCC | 3V3 |
| Potenziometro, cursore SIG | D34 (GPIO 34) |
| Potenziometro, estremo GND | GND |
| D18 (GPIO 18) | resistenza da 220 Ω → anodo del LED rosso |
| Catodo del LED rosso | GND |

Monta tutto a scheda scollegata. Alimenta il potenziometro solo da **3V3**, mai da 5 V o VIN.

## Esecuzione in Wokwi

1. Crea un nuovo progetto: [Arduino ESP32](https://wokwi.com/projects/new/esp32) per C++, oppure [MicroPython ESP32](https://wokwi.com/projects/new/micropython-esp32).
2. Nella scheda `diagram.json` dell'editor sostituisci tutto il contenuto con il file `diagram.json` della sottocartella del linguaggio scelto. Al posto della scheda predefinita comparirà la **ESP32 DevKit V1** con i componenti già collegati.
3. **C++:** sostituisci il contenuto di `sketch.ino` con `cpp/cpp.ino`. **MicroPython:** sostituisci `main.py` con `micropython/main.py`.
4. Premi ▶ per avviare. Il monitor seriale si apre sotto il circuito.
5. Per girare il potenziometro trascinane la manopola con il mouse, oppure selezionalo con un clic e usa le frecce della tastiera.
6. Salva il progetto con un nome riconoscibile: ti servirà per le modifiche.

In Wokwi il LED simulato mostra la luminosità media del segnale PWM. Verifica qui la logica del programma, poi passa alla scheda reale.

## Esecuzione su scheda reale

1. Controlla collegamenti, resistenza e polarità del LED prima di collegare l'USB.
2. **C++:** apri `cpp/cpp.ino` in Arduino IDE, scegli la scheda **DOIT ESP32 DEVKIT V1** e la porta, poi carica. Apri il monitor seriale a **115200 baud** (vedi la [guida al monitor seriale](../../../01-Introduzione-ESP32/07-Monitor-seriale.md)). Lascia il file nella cartella `cpp`: Arduino IDE richiede che lo sketch abbia il nome della sua cartella.
3. **MicroPython:** in Thonny seleziona l'interprete *MicroPython (ESP32)* e la porta, salva il programma sulla scheda come `main.py` e premi Ctrl+D per riavviare. Ctrl+C interrompe il programma.
4. Se il caricamento non parte, tieni premuto il pulsante **BOOT** della scheda finché non compare "Connecting…".
5. Se la compilazione segnala che `ledcAttach` non esiste, il core installato è della serie 2.x: aggiornalo dal Gestore schede di Arduino IDE.

## Prova guidata e risultato atteso

Ogni 100 ms il programma stampa una riga `codice,duty,percentuale`. Puoi osservarla anche con il plotter seriale.

| Posizione della manopola | Stampa attesa (circa) | LED |
| --- | --- | --- |
| A zero | `0,0,0` | spento |
| A un quarto | `1024,63,24` | debole |
| A metà | `2048,127,49` | medio |
| A tre quarti | `3072,191,74` | luminoso |
| Al massimo | `4095,255,100` | piena luminosità |

1. Avvia con la manopola a zero: il LED è spento.
2. Gira lentamente la manopola fino al massimo: la luminosità cresce senza scatti visibili e senza sfarfallio.
3. Osserva che la luminosità *percepita* cresce molto nel primo tratto e poco nell'ultimo: fra il 75 % e il 100 % la differenza si nota appena. L'occhio non risponde in modo lineare alla luce.
4. Sulla scheda reale, vicino agli estremi la stampa può fermarsi poco prima di 0 o di 4095 per la zona morta dell'ADC (guida 02): il LED potrebbe non spegnersi del tutto o non arrivare al 100 %.

![Tre segnali PWM a 5 kHz con duty cycle del 24, 49 e 74 per cento e relativa tensione media](img/pwm-e-luminosita.svg)

*Il segnale sul GPIO 18 per tre posizioni della manopola: cambia la frazione di periodo in cui il pin resta alto.*

## Come funziona

![Catena potenziometro, ADC1, CPU, PWM e LED, con i valori per tre posizioni della manopola e il codice essenziale](img/esp32-potenziometro-led.svg)

*Il percorso del segnale: tensione del cursore su GPIO 34, codice a 12 bit, duty cycle a 8 bit, onda PWM su GPIO 18, luce percepita. Il codice nella figura usa `map(v, 0, 4095, 0, 255)`, che con l'aritmetica intera dà gli stessi valori del calcolo esplicito dell'esempio.*

Il **PWM** (*Pulse Width Modulation*) accende e spegne il pin 5000 volte al secondo. Il *duty cycle* è la frazione di ogni periodo in cui il pin resta alto: con una frequenza così alta l'occhio non vede i singoli impulsi, ma solo la luce media. È lo stesso principio della persistenza della visione già incontrato con il lampeggio veloce, ma qui la commutazione è eseguita da una periferica hardware dell'ESP32 (LEDC in C++, `PWM` in MicroPython) e continua anche durante `delay()`.

Il programma fa tre cose a ogni giro:

1. legge il codice ADC (0–4095);
2. lo riscala su 8 bit con aritmetica intera, `duty = codice × 255 / 4095`;
3. scrive il duty cycle con `ledcWrite()` in C++ oppure con `duty_u16()` in MicroPython.

MicroPython esprime il duty cycle su 16 bit (0–65535): moltiplicare per 257 trasforma esattamente il massimo 255 in 65535. Così le due versioni stampano gli stessi numeri.

Qui `delay()` basta: il programma non ha altre attività da svolgere e l'uscita PWM non dipende dal ciclo. La luminosità segue la manopola con un ritardo massimo di 100 ms.

## Modifica autonoma

1. **Correzione percettiva.** Sostituisci la mappatura lineare con una quadratica, `duty = codice × codice / 65760` (in C++ usa `long`). Il massimo resta circa 255 ma i primi tratti della corsa danno valori più bassi. La regolazione sembra più uniforme?
2. **Frequenza troppo bassa.** Porta la frequenza del PWM a 20 Hz e la manopola a metà: che cosa vedi? Riporta poi la frequenza a 5000 Hz.

## Debug e stato delle prove

Se i valori restano fissi a 0 o a 4095, segui il filo del cursore fino al pin e controlla gli estremi del potenziometro. Se i numeri cambiano ma il LED resta spento, controlla la polarità (gamba lunga verso la resistenza), il collegamento a GND e che il LED sia sul GPIO 18. Se in C++ compare `ERR PWM`, la configurazione del canale PWM non è riuscita: controlla pin, frequenza e risoluzione.

I calcoli della tabella sono stati verificati sul computer. **La compilazione con il core ESP32, la prova in Wokwi e il collaudo sulla scheda reale sono da eseguire.** Annota qui i risultati.

| Data | Linguaggio | Ambiente, scheda e versioni | Prova | Risultato osservato | Esito |
| --- | --- | --- | --- | --- | --- |
| Da compilare | C++ | — | Prova guidata | — | Da verificare |
| Da compilare | MicroPython | — | Prova guidata | — | Da verificare |

## Navigazione del corso

- [📑 Indice generale](../../../README.md)
- [📂 Indice dell'esercitazione](../../README.md)
- [📖 Guida associata](../../05-Dal-potenziometro-alle-uscite.md)
