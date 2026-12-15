# Codice, percentuale e millivolt

> Lo stesso campione del potenziometro espresso in quattro modi: codice, percentuale della scala, millivolt ideali e millivolt calibrati dalla piattaforma. Il confronto con il multimetro mostra quanto si discostano dalla tensione reale.

## Obiettivo e prerequisiti

Esprimere lo stesso campione come codice, percentuale della scala, millivolt ideali e millivolt calibrati dalla piattaforma. Leggi prima la [guida associata](../../02-Risoluzione-attenuazione-e-misura.md) e, se non l'hai ancora fatto, la [guida agli ambienti](../../../01-Introduzione-ESP32/02-Ambienti-di-sviluppo.md).

## File e dipendenze

- [Programma C++](cpp/cpp.ino) e [circuito Wokwi C++](cpp/diagram.json).
- [Programma MicroPython](micropython/main.py) e [circuito Wokwi MicroPython](micropython/diagram.json).
- C++: core Arduino-ESP32, nessuna libreria esterna.
- MicroPython: firmware per ESP32 generico (ESP32-WROOM-32), moduli `machine` e `time` inclusi.

## Materiali e collegamenti

Scheda **ESP32 DEVKIT V1** con cavo USB dati, breadboard, cavetti e un potenziometro lineare da 10 kΩ e, per la scheda reale, un multimetro digitale.

![Potenziometro su D34 con il multimetro fra cursore e GND](../../img/05-02-misura-con-multimetro.svg)

*Schema di collegamento sulla DEVKIT V1.*

| Da | A |
| --- | --- |
| Potenziometro, estremo VCC | 3V3 |
| Potenziometro, cursore SIG | D34 (GPIO 34) |
| Potenziometro, estremo GND | GND |
| Multimetro, puntale rosso (V) | cursore del potenziometro |
| Multimetro, puntale nero (COM) | GND |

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

1. Avvia: ogni 500 ms arriva una riga `codice,percentuale,mV_ideali,mV_calibrati`.
2. A metà corsa le prime tre colonne valgono circa `2047,49,1649`.
3. In Wokwi le due colonne in millivolt coincidono o quasi, perché l'ADC simulato è ideale.
4. Sulla scheda reale misura con il multimetro la tensione del cursore in almeno tre posizioni. Annota quale colonna, ideale o calibrata, è più vicina alla misura.
5. In MicroPython, se l'ultima colonna vale −1, il firmware non ha `read_uv()`: aggiornalo.

## Come funziona

Percentuale e millivolt ideali sono calcolati con interi, moltiplicando prima e dividendo dopo. I millivolt ideali presuppongono che 4095 corrisponda a 3300 mV. `analogReadMilliVolts()` e `read_uv()` eseguono invece una seconda conversione e applicano la calibrazione scritta in fabbrica nel chip: per questo possono differire anche dal codice stampato sulla stessa riga.

## Modifica autonoma

Aggiungi una quinta colonna con la percentuale arrotondata, `((long)code * 100 + 2047) / 4095`, e verifica che a metà corsa valga 50.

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
- [📖 Guida associata](../../02-Risoluzione-attenuazione-e-misura.md)
