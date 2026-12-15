# Lampeggio a velocità variabile

> La manopola regola la frequenza di lampeggio di un LED da 0,50 a 10,00 Hz. Lettura, commutazione e stampa sono tre attività non bloccanti nello stesso ciclo, quindi la nuova velocità ha effetto subito.

## Obiettivo e prerequisiti

Regolare con il potenziometro la frequenza di lampeggio di un LED da 0,50 a 10,00 Hz, senza bloccare il programma. Leggi prima la [guida associata](../../05-Dal-potenziometro-alle-uscite.md) e, se non l'hai ancora fatto, la [guida agli ambienti](../../../01-Introduzione-ESP32/02-Ambienti-di-sviluppo.md).

## File e dipendenze

- [Programma C++](cpp/cpp.ino) e [circuito Wokwi C++](cpp/diagram.json).
- [Programma MicroPython](micropython/main.py) e [circuito Wokwi MicroPython](micropython/diagram.json).
- C++: core Arduino-ESP32, nessuna libreria esterna.
- MicroPython: firmware per ESP32 generico (ESP32-WROOM-32), moduli `machine` e `time` inclusi.

## Materiali e collegamenti

Scheda **ESP32 DEVKIT V1** con cavo USB dati, breadboard, cavetti e un potenziometro lineare da 10 kΩ, un LED e una resistenza da 220 Ω.

![Potenziometro su D34 e un LED su D18](../../img/05-05-collegamento-un-led.svg)

*Schema di collegamento sulla DEVKIT V1.*

| Da | A |
| --- | --- |
| Potenziometro, estremo VCC | 3V3 |
| Potenziometro, cursore SIG | D34 (GPIO 34) |
| Potenziometro, estremo GND | GND |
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

1. Avvia con la manopola a zero: il LED lampeggia lentamente, 1 s acceso e 1 s spento; la stampa è `0,0.50,1000`.
2. Porta la manopola a metà: circa `2048,5.25,95`, il LED lampeggia rapidamente.
3. Porta la manopola al massimo: `4095,10.00,50`.
4. Gira la manopola mentre il LED è acceso nel lampeggio lento: la nuova velocità ha effetto subito, senza aspettare la fine del secondo.
5. Conta i lampi in 10 s con la manopola a un quarto (circa 2,9 Hz): dovresti contarne circa 29.

Il grafico mostra un possibile andamento della prova. La manopola resta a zero per 3 s, poi passa di colpo al massimo e dopo mezzo secondo torna a metà:

![Codice del potenziometro e stato del LED nel tempo: lampeggio lento a 0,5 Hz, poi 10 Hz, poi 5,25 Hz](img/andamento-lampeggio.svg)

*Andamento del lampeggio: in alto il codice letto, in basso lo stato del LED su D18.*

- **Da 0 a 3000 ms:** la manopola è a zero e il LED lampeggia a 0,50 Hz, cioè 1000 ms acceso e 1000 ms spento.
- **A 3000 ms:** la manopola va al massimo. Il LED stava spento da 1000 ms, quindi, appena il programma legge il nuovo valore, il semiperiodo di 50 ms risulta già scaduto e il LED si riaccende subito. Con `delay(1000)` avrebbe dovuto finire l'attesa in corso.
- **Da 3000 a 3500 ms:** 10 Hz, con lampi di 50 ms.
- **Da 3500 ms:** la manopola è a metà; il lampeggio scende a 5,25 Hz, con semiperiodo di 95 ms.

I tempi sono quelli calcolati simulando il programma sul computer. Sulla scheda reale, e anche in Wokwi, possono variare di qualche millisecondo.

> **Attenzione:** le frequenze fra 3 e 30 lampi al secondo possono disturbare le persone con epilessia fotosensibile. Non puntare il LED negli occhi e avvisa chi è vicino.

## Come funziona

Tre attività condividono il `loop()`: la lettura ogni 20 ms, che calcola frequenza e semiperiodo; la commutazione del LED, quando è trascorso un semiperiodo; la stampa ogni 500 ms. La frequenza è mappata linearmente in centesimi di hertz, e il semiperiodo vale `50000 / frequenza`. Così la manopola produce un aumento di velocità uniforme lungo tutta la corsa.

## Modifica autonoma

Sostituisci la mappatura con quella lineare nel semiperiodo, `half = 1000 - code * 950 / 4095`, e confronta come cambia la sensazione di velocità lungo la corsa.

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
