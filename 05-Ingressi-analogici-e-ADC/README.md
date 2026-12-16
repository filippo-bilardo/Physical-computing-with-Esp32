# 05 · Ingressi analogici e ADC

![Copertina del capitolo 05: Ingressi analogici e ADC](img/05-00-copertina.svg)

Trasforma la posizione di una manopola in un numero e usalo per prendere decisioni. Collega un potenziometro alla scheda ESP32 DEVKIT V1, scopri come lavora il convertitore analogico-digitale, riduci il rumore con i filtri, costruisci soglie con isteresi e regola con la manopola LED e lampeggi.

![Catena di acquisizione dalla manopola al programma](img/05-01-catena-di-acquisizione.svg)

## Obiettivi didattici

1. **Capire la conversione analogico-digitale:** il ruolo di ADC e DAC fra il mondo fisico e il processore, dal potenziometro come partitore di tensione al codice a 12 bit, con risoluzione e attenuazione.
2. **Leggere un ingresso analogico** sull'ESP32 in C++ e in MicroPython, scegliendo pin ADC1 sicuri.
3. **Valutare la qualità di una misura:** rumore, taratura con il multimetro, differenza fra risoluzione e accuratezza.
4. **Stabilizzare il segnale** con un campionamento regolare e con i filtri: media a blocchi, media mobile, filtro esponenziale.
5. **Trasformare una misura in decisioni affidabili:** soglie con isteresi, tempo di conferma, LED e lampeggi regolati dalla manopola.
6. **Passare dalla simulazione alla realtà:** provare in Wokwi e verificare sulla scheda lo stesso circuito e lo stesso programma.

## Prerequisiti e risultati attesi

**Prerequisiti:** esercitazioni 01–04: uscite e ingressi digitali, pull-up e debounce, monitor seriale, temporizzazioni con `millis()` / `ticks_ms()` e macchine a stati.

Al termine saprai:

- spiegare il potenziometro come partitore di tensione e collegarlo in sicurezza a un pin ADC1;
- leggere l'ADC in C++ (`analogRead()`) e in MicroPython (`ADC.read_u16()`) sulla stessa scala da 0 a 4095;
- calcolare risoluzione e LSB, spiegare l'attenuazione e distinguere millivolt ideali e calibrati;
- tarare una lettura con due misure del multimetro;
- campionare a intervalli regolari e filtrare con media a blocchi, media mobile e filtro esponenziale;
- trasformare una misura in una decisione con soglie, isteresi e tempo di conferma;
- mappare il codice su LED e tempi senza bloccare il programma.

## Materiali e ambienti

| Componente | Quantità | Usato in |
| --- | --- | --- |
| Scheda **ESP32 DEVKIT V1** (ESP32-WROOM-32) e cavo USB dati | 1 | tutto il capitolo |
| Breadboard (meglio due affiancate) e cavetti | — | tutto il capitolo |
| Potenziometro lineare da 10 kΩ (B10K) | 2 | esempi 01–05, esercizi |
| LED (verde, giallo, rosso) | 4 | esempi 04_01, 05_01, 05_02, 05_03, esercizi 02–04 |
| Resistenze da 220 Ω | 4 | una per ogni LED |
| Pulsante normalmente aperto | 1 | esercizio 02 |
| Multimetro digitale | 1 | guida 02, esempio 02_01, esercizio 01 |

**Simulazione:** ogni esempio ed esercizio ha un `diagram.json` per [Wokwi](https://wokwi.com) con la scheda `wokwi-esp32-devkit-v1`, gli stessi componenti e gli stessi pin del montaggio reale. Il programma che funziona in Wokwi si carica sulla scheda senza modifiche.

**Scheda reale:** C++ con Arduino IDE e core Arduino-ESP32 (scheda *DOIT ESP32 DEVKIT V1*); MicroPython con Thonny e firmware ESP32. La [guida agli ambienti](../01-Introduzione-ESP32/02-Ambienti-di-sviluppo.md) spiega l'installazione; la [guida al monitor seriale](../01-Introduzione-ESP32/07-Monitor-seriale.md) spiega come leggere le stampe e tracciarne il grafico.

### Pin usati nel capitolo

| Pin della DEVKIT V1 | GPIO | Funzione |
| --- | --- | --- |
| D34 | 34 | cursore del potenziometro P1 (ADC1, solo ingresso) |
| D35 | 35 | cursore del potenziometro P2 (ADC1, solo ingresso) |
| D18, D19, D21, D22 | 18, 19, 21, 22 | LED, ciascuno con 220 Ω verso GND |
| D23 | 23 | pulsante verso GND, con pull-up interno |
| 3V3 e GND | — | alimentazione dei potenziometri: **mai 5 V o VIN** |

![Pin con funzione ADC sulla DEVKIT V1](img/05-01-pin-adc-devkit-v1.svg)

## Guide teoriche

0. [ADC, DAC e mondo reale](00-ADC-DAC-e-mondo-reale.md): guida introduttiva; catena sensore → ADC → processore → DAC → attuatore, che cosa permettono ADC, DAC e PWM, risorse della DEVKIT V1, adattamento dei segnali.
1. [Potenziometro e ADC](01-Potenziometro-e-ADC.md): segnali analogici, partitore, pin ADC1 e ADC2, conversione SAR, prima lettura.
2. [Risoluzione, attenuazione e misura](02-Risoluzione-attenuazione-e-misura.md): LSB, attenuazione, caratteristica reale, millivolt ideali e calibrati, taratura a due punti.
3. [Campionamento, rumore e filtri](03-Campionamento-rumore-e-filtri.md): periodo di campionamento, origini del rumore, media a blocchi, media mobile, filtro esponenziale.
4. [Soglia regolabile e isteresi](04-Soglia-regolabile-e-isteresi.md): sfarfallio, isteresi, soglia regolata da un secondo potenziometro, tempo di conferma.
5. [Dal potenziometro alle uscite](05-Dal-potenziometro-alle-uscite.md): mappatura lineare, barra di LED, lampeggio a velocità variabile.

Ogni guida contiene teoria con figure e schemi, frammenti C++ e MicroPython, tabella di debug, domande con soluzioni ed esercizi pratici.

## Esempi completi

| Esempio | Guida | Circuito | Implementazioni |
| --- | --- | --- | --- |
| [Lettura del potenziometro](esempi/01_01-Lettura-del-potenziometro/README.md) | 01 | P1 | C++ e MicroPython |
| [Codice, percentuale e millivolt](esempi/02_01-Codice-percentuale-e-millivolt/README.md) | 02 | P1, multimetro | C++ e MicroPython |
| [Media mobile e filtro esponenziale](esempi/03_01-Media-mobile-ed-esponenziale/README.md) | 03 | P1 | C++ e MicroPython |
| [Soglia regolabile con isteresi](esempi/04_01-Soglia-con-isteresi/README.md) | 04 | P1, P2, 1 LED | C++ e MicroPython |
| [Barra di tre LED](esempi/05_01-Barra-di-tre-LED/README.md) | 05 | P1, 3 LED | C++ e MicroPython |
| [Lampeggio a velocità variabile](esempi/05_02-Lampeggio-a-velocita-variabile/README.md) | 05 | P1, 1 LED | C++ e MicroPython |
| [Luminosità del LED con il potenziometro](esempi/05_03-Luminosita-con-potenziometro/README.md) | 05 | P1, 1 LED | C++ e MicroPython |

Ogni esempio include `diagram.json` per Wokwi, lo schema di collegamento, le istruzioni per Wokwi e per la scheda reale e una prova guidata con il risultato atteso.

## Esercizi

| N. | Esercizio | Livello |
| --- | --- | --- |
| 01 | [Voltmetro con taratura](esercizi/01-Voltmetro-con-taratura/README.md) | base |
| 02 | [Barra di LED con modalità](esercizi/02-Barra-di-LED-con-modalita/README.md) | intermedio |
| 03 | [Lampeggiatore con due manopole](esercizi/03-Lampeggiatore-con-due-manopole/README.md) | intermedio |
| 04 | [Allarme a tre stati](esercizi/04-Allarme-a-tre-stati/README.md) | avanzato |

Il [README degli esercizi](esercizi/README.md) spiega come lavorare e che cosa consegnare.

## Percorso pratico guidato

1. Leggi la guida introduttiva 00 e la guida 01. In Wokwi esegui l'esempio 01_01: porta la manopola agli estremi e a metà e annota i valori.
2. Monta lo stesso circuito sulla scheda reale. Confronta i valori agli estremi con quelli di Wokwi e osserva il rumore a manopola ferma.
3. Leggi la guida 02 ed esegui l'esempio 02_01 con il multimetro: confronta millivolt ideali, calibrati e misurati.
4. Leggi la guida 03. Esegui l'esempio 03_01 in Wokwi con il rumore di prova e sulla scheda con il Serial Plotter.
5. Leggi la guida 04. Monta il secondo potenziometro e il LED ed esegui l'esempio 04_01; prova a togliere l'isteresi.
6. Leggi la guida 05. Esegui la barra di tre LED e il lampeggio a velocità variabile.
7. Svolgi gli esercizi, dal 01 al 04.

## Attività autonoma conclusiva

**Consegna:** costruisci un **indicatore di livello con allarme**. Il potenziometro P1 simula il sensore; tre LED mostrano il livello come barra con isteresi; quando il livello resta sopra una soglia regolata con P2 per almeno 2 s, il LED più alto lampeggia velocemente. Il monitor seriale stampa una riga per ogni evento.

**Risultato atteso:** nessun tremolio vicino alle soglie, la soglia regolabile raggiungibile agli estremi di P2, l'allarme che non scatta per superamenti brevi. Consegna i due programmi, il link Wokwi e le prove su scheda reale.

## Verifica dell'apprendimento

Spiega con parole tue la differenza fra codice e tensione, fra risoluzione e accuratezza, fra rumore casuale ed errore sistematico. Spiega perché una soglia sola fa sfarfallare un'uscita e come l'isteresi lo impedisce. Non descrivere `read_u16() >> 4` come un aumento di precisione, né `analogReadMilliVolts()` come uno strumento certificato.

## Stato dei materiali e delle prove

Guide, figure, programmi e diagrammi Wokwi sono forniti per tutti gli esempi ed esercizi, in C++ e in MicroPython.

Controlli eseguiti sul computer il **15 dicembre 2026**:

- tutti i 10 programmi C++ sono stati compilati con g++, sostituendo le API Arduino con simulazioni, senza avvisi;
- i 10 programmi MicroPython sono stati eseguiti con `machine` e `time` simulati;
- per ogni programma lo stesso andamento della manopola (e del pulsante, con rimbalzi) ha prodotto in C++ e in MicroPython le stesse stampe e le stesse commutazioni dei LED;
- i 24 file `diagram.json` sono JSON validi e i collegamenti relativi del capitolo sono stati controllati.

Le figure della risposta al gradino e dell'andamento dell'allarme sono state tracciate da queste simulazioni. **La compilazione con il core ESP32, le prove in Wokwi e il collaudo sulla scheda reale sono da eseguire**: registra ambiente, versioni e risultati nelle tabelle dei README degli esempi.

## Navigazione del corso

- [📑 Indice generale](../README.md)
- [⬅️ Esercitazione precedente](../04-Tempo-e-macchine-a-stati/README.md)
- [➡️ Esercitazione successiva](../06-Output-analogici-e-DAC/README.md)
