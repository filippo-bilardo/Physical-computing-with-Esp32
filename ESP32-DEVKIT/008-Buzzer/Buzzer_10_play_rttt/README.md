# Buzzer 10 play rttt

Lettore RTTTL in MicroPython.

## Schema dei collegamenti

![Schema dei collegamenti di Buzzer_10_play_rttt](img/collegamenti.svg)

Lo schema riproduce il `diagram.json` di Wokwi e vale anche per il montaggio sulla breadboard. I numeri sono GPIO, non posizioni dei pin sulla scheda.

## Preparazione

GPIO buzzer 27. Per il piezo passivo usa 1 kΩ in serie; per il buzzer attivo della 01 usa un modulo o stadio di comando adeguato, secondo la guida. Consulta la [guida della raccolta](../README.md) per teoria, circuito specifico e dipendenze.

Installa MicroPython per ESP32 e copia sulla scheda [il modulo](Buzzer_10_play_rttt.py) e [main.py](main.py), per esempio con Thonny. Riavvia per iniziare la riproduzione.

È incluso [diagram.json](diagram.json): copialo insieme al programma nel progetto Wokwi corrispondente, seguendo la guida della raccolta.

## Prova ed esercizio

Cambia una frequenza o durata e prevedi il risultato; verifica anche la condizione di silenzio.

Registra versione del core o firmware, collegamenti e risultato osservato; lo schema simulato non verifica alimentazione e correnti reali.

[Torna alla raccolta](../README.md).
