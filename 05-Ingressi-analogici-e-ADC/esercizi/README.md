# Esercizi del capitolo 05

Quattro esercizi di difficoltà crescente. Ognuno parte da un circuito pronto per Wokwi e si conclude sulla scheda **ESP32 DEVKIT V1** reale: tutti i componenti sono comuni e si montano su breadboard.

| N. | Esercizio | Livello | Componenti | Concetti |
| --- | --- | --- | --- | --- |
| 01 | [Voltmetro con taratura](01-Voltmetro-con-taratura/README.md) | base | 1 potenziometro, multimetro | media a blocchi, conversione in millivolt, taratura a due punti |
| 02 | [Barra di LED con modalità](02-Barra-di-LED-con-modalita/README.md) | intermedio | 1 potenziometro, 4 LED, 1 pulsante | soglie multiple con isteresi, debounce, tabelle |
| 03 | [Lampeggiatore con due manopole](03-Lampeggiatore-con-due-manopole/README.md) | intermedio | 2 potenziometri, 1 LED | mappature, frequenza e duty cycle, attività non bloccanti |
| 04 | [Allarme a tre stati](04-Allarme-a-tre-stati/README.md) | avanzato | 1 potenziometro, 2 LED | macchina a stati, isteresi, tempo di conferma |

<table>
<tr>
<td><img src="01-Voltmetro-con-taratura/img/procedura.svg" alt="Procedura di taratura" width="380"></td>
<td><img src="02-Barra-di-LED-con-modalita/img/modalita.svg" alt="Modalità barra e punto" width="380"></td>
</tr>
<tr>
<td><img src="03-Lampeggiatore-con-due-manopole/img/frequenza-e-duty.svg" alt="Frequenza e duty cycle" width="380"></td>
<td><img src="04-Allarme-a-tre-stati/img/stati.svg" alt="Stati dell'allarme" width="380"></td>
</tr>
</table>

## Come sono organizzati

Ogni cartella contiene:

- `README.md`: obiettivo, circuito con schema e tabella dei collegamenti, consegna, procedura, suggerimenti a scomparsa, prove di accettazione, estensioni e criteri di valutazione;
- `diagram.json`: il circuito per Wokwi, uguale per C++ e MicroPython;
- `img/`: schemi e figure dell'esercizio;
- `soluzione/`: una soluzione in C++ e una in MicroPython, ciascuna con il proprio `diagram.json`.

## Come lavorare

1. **Leggi la consegna e le guide di riferimento** indicate in cima al README.
2. **Simula in Wokwi.** Crea un progetto [Arduino ESP32](https://wokwi.com/projects/new/esp32) o [MicroPython ESP32](https://wokwi.com/projects/new/micropython-esp32), incolla il `diagram.json` dell'esercizio nella scheda `diagram.json` e scrivi il programma in `sketch.ino` o `main.py`. Procedi per piccoli passi e prova dopo ogni passo.
3. **Passa alla scheda reale.** Monta il circuito a scheda scollegata, seguendo la tabella dei collegamenti, e ripeti le prove di accettazione. Annota le differenze rispetto alla simulazione: rumore, zone morte, tempi.
4. **Confronta con la soluzione solo alla fine.** Una soluzione diversa dalla tua può essere altrettanto corretta: conta che superi le prove di accettazione.

## Che cosa consegnare

- il programma, commentato, in almeno uno dei due linguaggi;
- il link al progetto Wokwi salvato;
- la tabella delle prove di accettazione compilata, con le osservazioni sulla scheda reale;
- una breve relazione (mezza pagina): che cosa hai imparato, quali problemi hai incontrato e come li hai risolti.

## Navigazione del corso

- [📑 Indice generale](../../README.md)
- [📂 Indice dell'esercitazione](../README.md)
