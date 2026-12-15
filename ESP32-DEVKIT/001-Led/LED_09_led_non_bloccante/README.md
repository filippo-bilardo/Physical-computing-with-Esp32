# LED 09 led non bloccante

LED 18 con 220 Ω, cambio ogni secondo con millis(). La seriale a 115200 baud restituisce i caratteri ricevuti anche fra due cambi.

## Schema dei collegamenti

![Schema dei collegamenti di LED_09_led_non_bloccante](img/collegamenti.svg)

Lo schema riproduce il `diagram.json` di Wokwi e vale anche per il montaggio sulla breadboard. I numeri sono GPIO, non posizioni dei pin sulla scheda.

## Preparazione

Consulta la [guida della raccolta](../README.md) per teoria, circuito specifico e dipendenze.

Apri [LED_09_led_non_bloccante.ino](LED_09_led_non_bloccante.ino) in Arduino IDE dalla cartella attuale. Seleziona scheda ESP32 e porta corrette; carica un solo sketch alla volta. Per i messaggi usa il monitor seriale a 115200 baud, quando previsto. Mantieni nella cartella anche gli eventuali file `.h` e `.cpp`.

È incluso [diagram.json](diagram.json): copialo insieme al programma nel progetto Wokwi corrispondente, seguendo la guida della raccolta.

## Prova ed esercizio

Invia caratteri durante il lampeggio e aggiungi una seconda temporizzazione.

Registra versione del core o firmware, collegamenti e risultato osservato; lo schema simulato non verifica alimentazione e correnti reali.

[Torna alla raccolta](../README.md).
