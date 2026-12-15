# Media mobile e filtro esponenziale

> Un campionamento regolare ogni 20 ms con due filtri applicati agli stessi dati: media mobile di 8 campioni e filtro esponenziale con α = 1/8. Le tre colonne stampate si confrontano con il plotter seriale.

## Obiettivo e prerequisiti

Campionare ogni 20 ms e confrontare sugli stessi dati il valore grezzo, la media mobile di 8 campioni e il filtro esponenziale con α = 1/8. Leggi prima la [guida associata](../../03-Campionamento-rumore-e-filtri.md) e, se non l'hai ancora fatto, la [guida agli ambienti](../../../01-Introduzione-ESP32/02-Ambienti-di-sviluppo.md).

## File e dipendenze

- [Programma C++](cpp/cpp.ino) e [circuito Wokwi C++](cpp/diagram.json).
- [Programma MicroPython](micropython/main.py) e [circuito Wokwi MicroPython](micropython/diagram.json).
- C++: core Arduino-ESP32, nessuna libreria esterna.
- MicroPython: firmware per ESP32 generico (ESP32-WROOM-32), moduli `machine` e `time` inclusi.

## Materiali e collegamenti

Scheda **ESP32 DEVKIT V1** con cavo USB dati, breadboard, cavetti e un potenziometro lineare da 10 kΩ.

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

1. **In Wokwi** imposta `TEST_NOISE` a `true` (in MicroPython `True`) prima di avviare, altrimenti i tre valori coincidono a manopola ferma.
2. Avvia: ogni 20 ms arriva una riga `grezzo:…,media_mobile:…,esponenziale:…`.
3. A manopola ferma il valore grezzo oscilla di ±40 codici; le due colonne filtrate oscillano molto meno.
4. Gira di colpo la manopola: la media mobile raggiunge il nuovo valore dopo 8 righe, l'esponenziale si avvicina più lentamente.
5. **Sulla scheda reale** lascia `TEST_NOISE` a `false`: il rumore è quello vero. Apri il Serial Plotter di Arduino IDE, oppure *Visualizza → Plotter* in Thonny, per vedere le tre curve.

## Come funziona

La media mobile tiene gli ultimi 8 campioni in un buffer circolare e aggiorna la somma con due operazioni per campione. Il filtro esponenziale conserva un accumulatore pari a 8 volte il valore filtrato e lo corregge con `acc += raw - (acc >> 3)`. Al primo campione entrambi i filtri vengono riempiti con il valore letto. Il rumore di prova è prodotto da un generatore pseudocasuale identico nei due linguaggi, quindi con gli stessi dati le stampe coincidono.

## Modifica autonoma

Porta `N` a 16 e `SHIFT` a 4, poi confronta rumore e ritardo con i valori originali.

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
- [📖 Guida associata](../../03-Campionamento-rumore-e-filtri.md)
