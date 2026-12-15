# Lettura del potenziometro

> Il primo contatto con l’ADC: un potenziometro sul GPIO 34 e un programma che stampa ogni 200 ms il codice letto, da 0 a 4095. L’esempio si prova in Wokwi e sulla scheda reale, dove compaiono rumore e zona morta.

## Obiettivo e prerequisiti

Leggere il potenziometro su GPIO 34 e stampare un codice da 0 a 4095 ogni 200 ms, nei due linguaggi. Leggi prima la [guida associata](../../01-Potenziometro-e-ADC.md) e, se non l'hai ancora fatto, la [guida agli ambienti](../../../01-Introduzione-ESP32/02-Ambienti-di-sviluppo.md).

## File e dipendenze

- [Programma C++](cpp/cpp.ino) e [circuito Wokwi C++](cpp/diagram.json).
- [Programma MicroPython](micropython/main.py) e [circuito Wokwi MicroPython](micropython/diagram.json).
- C++: core Arduino-ESP32, nessuna libreria esterna.
- MicroPython: firmware per ESP32 generico (ESP32-WROOM-32), moduli `machine` e `time` inclusi.

## Materiali e collegamenti

Scheda **ESP32 DEVKIT V1** con cavo USB dati, breadboard, cavetti e un potenziometro lineare da 10 kΩ (B10K).

![Potenziometro collegato a 3V3, GND e D34](../../img/05-01-collegamento-potenziometro.svg)

*Schema di collegamento sulla DEVKIT V1.*

| Da | A |
| --- | --- |
| Potenziometro, estremo VCC | 3V3 |
| Potenziometro, cursore SIG | D34 (GPIO 34) |
| Potenziometro, estremo GND | GND |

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

1. Avvia: la prima riga è l'intestazione `codice`, poi arriva un numero circa ogni 200 ms.
2. Porta la manopola all'estremo GND: il valore scende a 0. All'estremo opposto sale a 4095.
3. Porta la manopola circa a metà: il valore è vicino a 2048.
4. Ferma la manopola per alcuni secondi. In Wokwi il valore resta identico; sulla scheda reale oscilla di qualche unità o decina.
5. Sulla scheda reale cerca i primi gradi di rotazione in cui il valore resta a 0: è la zona morta descritta nella guida 02.

## Come funziona

A ogni giro il programma legge l'ADC, stampa il codice e attende 200 ms con `delay()` (in MicroPython `sleep_ms()`). In C++ `analogReadResolution(ADC_RESOLUTION)` fissa la scala da 0 a 4095; l'attenuazione resta quella predefinita, 11 dB. In MicroPython l'attenuazione è indicata nel costruttore e `read_u16() >> 4` riporta il valore alla stessa scala. L'attesa semplice va bene perché il programma fa una cosa sola; il periodo reale è leggermente più lungo di 200 ms.

## Modifica autonoma

Stampa anche la percentuale della corsa, `code * 100 / 4095` (in MicroPython `code * 100 // 4095`), sulla stessa riga separata da una virgola.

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
- [📖 Guida associata](../../01-Potenziometro-e-ADC.md)
