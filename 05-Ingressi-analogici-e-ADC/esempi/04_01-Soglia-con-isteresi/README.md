# Soglia regolabile con isteresi

> Due potenziometri: il primo simula il segnale da controllare, il secondo regola la soglia. Un LED di allarme si accende e si spegne con un’isteresi di 100 codici, senza sfarfallare vicino alla soglia.

## Obiettivo e prerequisiti

Accendere un LED di allarme quando il segnale di P1 supera una soglia regolata con P2, con un'isteresi di 100 codici. Leggi prima la [guida associata](../../04-Soglia-regolabile-e-isteresi.md) e, se non l'hai ancora fatto, la [guida agli ambienti](../../../01-Introduzione-ESP32/02-Ambienti-di-sviluppo.md).

## File e dipendenze

- [Programma C++](cpp/cpp.ino) e [circuito Wokwi C++](cpp/diagram.json).
- [Programma MicroPython](micropython/main.py) e [circuito Wokwi MicroPython](micropython/diagram.json).
- C++: core Arduino-ESP32, nessuna libreria esterna.
- MicroPython: firmware per ESP32 generico (ESP32-WROOM-32), moduli `machine` e `time` inclusi.

## Materiali e collegamenti

Scheda **ESP32 DEVKIT V1** con cavo USB dati, breadboard, cavetti e due potenziometri lineari da 10 kΩ, un LED rosso e una resistenza da 220 Ω.

![Due potenziometri su D34 e D35 e un LED su D18](../../img/05-04-collegamento-due-potenziometri.svg)

*Schema di collegamento sulla DEVKIT V1.*

| Da | A |
| --- | --- |
| P1, estremi VCC e GND | 3V3 e GND |
| P1, cursore SIG (segnale) | D34 (GPIO 34) |
| P2, estremi VCC e GND | 3V3 e GND |
| P2, cursore SIG (soglia) | D35 (GPIO 35) |
| D18 (GPIO 18) | resistenza da 220 Ω → anodo del LED rosso |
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

1. Avvia: ogni 500 ms arriva una riga `segnale,soglia,bassa,alta,allarme`.
2. Porta P2 a metà: la soglia vale circa 2047, i limiti circa 1947 e 2147.
3. Ruota lentamente P1 verso l'alto: il LED si accende solo quando `segnale` raggiunge `alta`.
4. Ruota P1 verso il basso: il LED resta acceso finché `segnale` non scende a `bassa`.
5. Porta P2 agli estremi e verifica che l'allarme si possa ancora accendere e spegnere con P1.
6. Sulla scheda reale prova `H = 1`: con P1 vicino alla soglia il LED tremola.

## Come funziona

La soglia è calcolata con `H + setting * (4095 - 2 * H) / 4095`, così i due limiti restano sempre fra 0 e 4095. Lo stato `alarmOn` cambia solo quando il segnale esce dalla banda, nel verso giusto. I campioni sono presi ogni 20 ms con `delay()`; un contatore fa stampare una riga ogni 25 campioni, cioè circa ogni 500 ms: il LED reagisce rapidamente senza riempire il monitor seriale.

## Modifica autonoma

Fai in modo che il programma stampi una riga aggiuntiva `evento,ACCESO` o `evento,SPENTO` solo quando lo stato cambia.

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
- [📖 Guida associata](../../04-Soglia-regolabile-e-isteresi.md)
