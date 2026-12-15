# LED 04 effetto respiro

LED 18 con 220 Ω; PWM sinusoidale a 8 bit. Il primo duty è 127, seguono massimo e minimo; 360 passi da 5 ms.

## Schema dei collegamenti

![Schema dei collegamenti di LED_04_effetto_respiro](img/collegamenti.svg)

Lo schema riproduce il `diagram.json` di Wokwi e vale anche per il montaggio sulla breadboard. I numeri sono GPIO, non posizioni dei pin sulla scheda.

## Preparazione

Consulta la [guida della raccolta](../README.md) per teoria, circuito specifico e dipendenze.

Apri [LED_04_effetto_respiro.ino](LED_04_effetto_respiro.ino) in Arduino IDE dalla cartella attuale. Seleziona scheda ESP32 e porta corrette; carica un solo sketch alla volta. Per i messaggi usa il monitor seriale a 115200 baud, quando previsto. Mantieni nella cartella anche gli eventuali file `.h` e `.cpp`.

È incluso [diagram.json](diagram.json): copialo insieme al programma nel progetto Wokwi corrispondente, seguendo la guida della raccolta.

## Prova ed esercizio

Confronta la sinusoide con una rampa lineare e descrivi la differenza percepita.

Registra versione del core o firmware, collegamenti e risultato osservato; lo schema simulato non verifica alimentazione e correnti reali.

[Torna alla raccolta](../README.md).
