# Buzzer 01 buzzer attivo

Comando attivo: 1 s acceso, 1 s spento.

## Schema dei collegamenti

![Schema dei collegamenti di Buzzer_01_buzzer_attivo](img/collegamenti.svg)

Il modulo del buzzer attivo è disegnato come nel circuito reale; nel `diagram.json` il segnale va a un analizzatore logico. I numeri sono GPIO, non posizioni dei pin sulla scheda.

## Preparazione

GPIO buzzer 27. Per il piezo passivo usa 1 kΩ in serie; per il buzzer attivo della 01 usa un modulo o stadio di comando adeguato, secondo la guida. Consulta la [guida della raccolta](../README.md) per teoria, circuito specifico e dipendenze.

Apri [Buzzer_01_buzzer_attivo.ino](Buzzer_01_buzzer_attivo.ino) in Arduino IDE dalla cartella attuale. Seleziona scheda ESP32 e porta corrette; carica un solo sketch alla volta. Per i messaggi usa il monitor seriale a 115200 baud, quando previsto. Mantieni nella cartella anche gli eventuali file `.h` e `.cpp`.

È incluso [diagram.json](diagram.json): copialo insieme al programma nel progetto Wokwi corrispondente, seguendo la guida della raccolta.

## Prova ed esercizio

Cambia una frequenza o durata e prevedi il risultato; verifica anche la condizione di silenzio.

Registra versione del core o firmware, collegamenti e risultato osservato; lo schema simulato non verifica alimentazione e correnti reali.

[Torna alla raccolta](../README.md).
