# Servo 03 controllo potenziometro

Potenziometro 0–4095 mappato su 0–180.

## Schema dei collegamenti

![Schema dei collegamenti di Servo_03_controllo_potenziometro](img/collegamenti.svg)

Lo schema riproduce il `diagram.json` di Wokwi e vale anche per il montaggio sulla breadboard. I numeri sono GPIO, non posizioni dei pin sulla scheda.

## Preparazione

Segnale servo 18 (anche 19 nella 06), alimentazione esterna adatta alla corrente di spunto/stallo, GND comune. Non alimentare i motori dal GPIO o dal 3V3. Consulta la [guida della raccolta](../README.md) per teoria, circuito specifico e dipendenze.

Apri [Servo_03_controllo_potenziometro.ino](Servo_03_controllo_potenziometro.ino) in Arduino IDE dalla cartella attuale. Seleziona scheda ESP32 e porta corrette; carica un solo sketch alla volta. Installa le librerie elencate in [libraries.txt](libraries.txt). Per i messaggi usa il monitor seriale a 115200 baud, quando previsto. Mantieni nella cartella anche gli eventuali file `.h` e `.cpp`.

È incluso [diagram.json](diagram.json): copialo insieme al programma nel progetto Wokwi corrispondente, seguendo la guida della raccolta.

## Prova ed esercizio

Prova inizialmente senza carico; modifica un limite o una temporizzazione e confronta comando e movimento.

Registra versione del core o firmware, collegamenti e risultato osservato; lo schema simulato non verifica alimentazione e correnti reali.

[Torna alla raccolta](../README.md).
