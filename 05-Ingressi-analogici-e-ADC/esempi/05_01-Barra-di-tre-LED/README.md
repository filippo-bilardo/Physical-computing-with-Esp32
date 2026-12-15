# Barra di tre LED

> Un indicatore a barra: uno, due o tre LED si accendono in base alla posizione del potenziometro. Ogni soglia ha un’isteresi di 40 codici e il programma stampa solo i cambiamenti di livello.

## Obiettivo e prerequisiti

Accendere uno, due o tre LED in base alla posizione del potenziometro, con un'isteresi di 40 codici su ogni soglia. Leggi prima la [guida associata](../../05-Dal-potenziometro-alle-uscite.md) e, se non l'hai ancora fatto, la [guida agli ambienti](../../../01-Introduzione-ESP32/02-Ambienti-di-sviluppo.md).

## File e dipendenze

- [Programma C++](cpp/cpp.ino) e [circuito Wokwi C++](cpp/diagram.json).
- [Programma MicroPython](micropython/main.py) e [circuito Wokwi MicroPython](micropython/diagram.json).
- C++: core Arduino-ESP32, nessuna libreria esterna.
- MicroPython: firmware per ESP32 generico (ESP32-WROOM-32), moduli `machine` e `time` inclusi.

## Materiali e collegamenti

Scheda **ESP32 DEVKIT V1** con cavo USB dati, breadboard, cavetti e un potenziometro lineare da 10 kΩ, un LED verde, uno giallo e uno rosso, tre resistenze da 220 Ω.

![Potenziometro su D34 e tre LED su D18, D19 e D21](../../img/05-05-collegamento-tre-led.svg)

*Schema di collegamento sulla DEVKIT V1.*

| Da | A |
| --- | --- |
| Potenziometro, estremo VCC | 3V3 |
| Potenziometro, cursore SIG | D34 (GPIO 34) |
| Potenziometro, estremo GND | GND |
| D18 (GPIO 18) | resistenza da 220 Ω → anodo del LED verde |
| Catodo del LED verde | GND |
| D19 (GPIO 19) | resistenza da 220 Ω → anodo del LED giallo |
| Catodo del LED giallo | GND |
| D21 (GPIO 21) | resistenza da 220 Ω → anodo del LED rosso |
| Catodo del LED rosso | GND |

Monta tutto a scheda scollegata. Alimenta i potenziometri solo da **3V3**, mai da 5 V o VIN.

## Esecuzione in Wokwi

1. Crea un nuovo progetto: [Arduino ESP32](https://wokwi.com/projects/new/esp32) per C++, oppure [MicroPython ESP32](https://wokwi.com/projects/new/micropython-esp32).
2. Nella scheda `diagram.json` dell'editor sostituisci tutto il contenuto con il file `diagram.json` della sottocartella del linguaggio scelto. Al posto della scheda predefinita comparirà la **ESP32 DevKit V1** con i componenti già collegati.
3. **C++:** sostituisci il contenuto di `sketch.ino` con `cpp/cpp.ino`. **MicroPython:** sostituisci `main.py` con `micropython/main.py`.
4. Premi ▶ per avviare. Il monitor seriale si apre sotto il circuito.
5. Per girare un potenziometro trascinane la manopola con il mouse, oppure selezionalo con un clic e usa le frecce della tastiera.
6. Salva il progetto con un nome riconoscibile: ti servirà per le modifiche.

L'ADC di Wokwi è ideale: niente rumore, niente zona morta. Verifica qui la logica del programma, poi passa alla scheda reale.

## Esecuzione su scheda reale

1. Controlla collegamenti, resistenze e polarità dei LED prima di collegare l'USB.
2. **C++:** apri `cpp/cpp.ino` in Arduino IDE, scegli la scheda **DOIT ESP32 DEVKIT V1** e la porta, poi carica. Apri il monitor seriale a **115200 baud** (vedi la [guida al monitor seriale](../../../01-Introduzione-ESP32/07-Monitor-seriale.md)). Lascia il file nella cartella `cpp`: Arduino IDE richiede che lo sketch abbia il nome della sua cartella.
3. **MicroPython:** in Thonny seleziona l'interprete *MicroPython (ESP32)* e la porta, salva il programma sulla scheda come `main.py` e premi Ctrl+D per riavviare. Ctrl+C interrompe il programma.
4. Se il caricamento non parte, tieni premuto il pulsante **BOOT** della scheda finché non compare "Connecting…".

## Prova guidata e risultato atteso

1. Avvia con la manopola a zero: tutti i LED spenti, stampa `0,0`.
2. Ruota lentamente: il verde si accende poco sopra 1024 (a 1064), il giallo a 2088, il rosso a 3112.
3. Torna indietro lentamente: il rosso si spegne a 3032, il giallo a 2008, il verde a 984.
4. Fermati vicino a una soglia: il LED non tremola.
5. Gira di colpo da un estremo all'altro: i LED cambiano tutti insieme e la stampa salta direttamente da 0 a 3.

## Come funziona

Pin e soglie sono in due array. La variabile `level` ricorda quanti LED sono accesi; due cicli `while` la aggiornano salendo a `soglia + H` e scendendo a `soglia − H`. Poi un ciclo `for` accende i primi `level` LED. Il programma stampa `codice,livello` solo quando il livello cambia.

## Modifica autonoma

Aggiungi un quarto LED su GPIO 22 e quattro soglie equidistanti (819, 1638, 2457, 3276). Quali altre righe devi cambiare oltre agli array?

## Debug e stato delle prove

Se i valori restano fissi a 0 o a 4095, segui il filo del cursore fino al pin e controlla gli estremi del potenziometro. Se un LED non si accende, controlla la polarità (gamba lunga verso la resistenza) e il collegamento a GND.

Il programma è stato verificato sul computer con le API Arduino e i moduli MicroPython sostituiti da simulazioni: le due versioni producono le stesse stampe e le stesse commutazioni dei LED. **La compilazione con il core ESP32, la prova in Wokwi e il collaudo sulla scheda reale sono da eseguire.** Annota qui i risultati.

| Data | Linguaggio | Ambiente, scheda e versioni | Prova | Risultato osservato | Esito |
| --- | --- | --- | --- | --- | --- |
| Da compilare | C++ | — | Prova guidata | — | Da verificare |
| Da compilare | MicroPython | — | Prova guidata | — | Da verificare |

## Navigazione del corso

- [📑 Indice generale](../../../README.md)
- [📂 Indice dell'esercitazione](../../README.md)
- [📖 Guida associata](../../05-Dal-potenziometro-alle-uscite.md)
