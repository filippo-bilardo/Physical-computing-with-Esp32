# Esercizio 03 – Lampeggiatore con due manopole

> Un esercizio guidato con due potenziometri: uno regola la frequenza di lampeggio, l’altro il duty cycle, cioè la frazione di periodo in cui il LED resta acceso. È il passo che collega il lampeggio al PWM del capitolo 06.

**Livello:** intermedio · **Durata indicativa:** 2 ore · **Guide di riferimento:** [03](../../03-Campionamento-rumore-e-filtri.md), [05](../../05-Dal-potenziometro-alle-uscite.md); temporizzazioni del capitolo 04

## Obiettivo

Realizzare un lampeggiatore regolabile con due manopole:

- **P1** regola la **frequenza**, da 1,0 a 10,0 Hz;
- **P2** regola il **duty cycle**, cioè la percentuale del periodo in cui il LED è acceso, dal 10 al 90 %.

L'esercizio generalizza l'[esempio 05_02](../../esempi/05_02-Lampeggio-a-velocita-variabile/README.md): il tempo acceso e il tempo spento non sono più uguali. È il primo passo verso il PWM del capitolo 06.

## Che cosa ti serve

- Scheda ESP32 DEVKIT V1, cavo USB dati, breadboard e cavetti.
- Due potenziometri lineari da 10 kΩ.
- Un LED e una resistenza da 220 Ω.

## Circuito

![Due potenziometri su D34 e D35 e un LED su D18](img/schema.svg)

*Figura 1 – P1 su D34 per la frequenza, P2 su D35 per il duty cycle, LED su D18.*

| Da | A |
| --- | --- |
| P1 e P2, estremi | 3V3 e GND |
| P1, cursore | D34 (GPIO 34) |
| P2, cursore | D35 (GPIO 35) |
| D18 (GPIO 18) | resistenza da 220 Ω → anodo del LED |
| Catodo del LED | GND |

In Wokwi usa il [diagramma fornito](diagram.json).

## Teoria in breve

![Due forme d'onda: 1 Hz con duty 50 % e 4 Hz con duty 25 %](img/frequenza-e-duty.svg)

*Figura 2 – frequenza e duty cycle: stesso principio, tempi diversi.*

```text
periodo (ms) = 1000 / f
acceso  (ms) = periodo · duty / 100
spento  (ms) = periodo − acceso
```

Per lavorare con interi esprimi la frequenza in **decimi di hertz**: 1,0 Hz = 10 dHz, 10,0 Hz = 100 dHz. Allora `periodo = 10000 / f_dHz`.

## Consegna

1. Leggi P1 e P2 ogni 20 ms.
2. Mappa P1 linearmente da 10 a 100 dHz e P2 linearmente da 10 a 90 %.
3. Il LED alterna una fase **accesa** lunga `acceso` ms e una **spenta** lunga `spento` ms; il cambio di una manopola ha effetto al più tardi alla fine della fase in corso.
4. Ogni 500 ms stampa `frequenza_Hz,duty_%,acceso_ms,spento_ms`, con la frequenza scritta con un decimale (per esempio `2.5`).
5. Nessun `delay()` o `sleep_ms()` lungo.

## Procedura consigliata

1. **Due letture e due mappature.** Stampa solo frequenza e duty e verifica in Wokwi i valori agli estremi delle due manopole.
2. **Calcolo dei tempi.** Aggiungi periodo, tempo acceso e tempo spento. Controlla a mano tre combinazioni con la tabella qui sotto.
3. **Lampeggio a due fasi.** Una variabile ricorda se il LED è acceso; un'altra l'inizio della fase. La durata della fase da confrontare dipende dallo stato.
4. **Scheda reale.** Verifica con un cronometro: conta i lampi in 10 s e confronta con la frequenza stampata.

| P1 | P2 | Frequenza | Duty | Acceso | Spento |
| --- | --- | --- | --- | --- | --- |
| 0 | 2048 | 1,0 Hz | 50 % | 500 ms | 500 ms |
| 4095 | 0 | 10,0 Hz | 10 % | 10 ms | 90 ms |
| 4095 | 4095 | 10,0 Hz | 90 % | 90 ms | 10 ms |
| 1365 | 1024 | da calcolare | da calcolare | da calcolare | da calcolare |

<details>
<summary>Suggerimento: il lampeggio a due fasi</summary>

```text
durata = (LED acceso) ? acceso_ms : spento_ms
se (adesso − inizio_fase ≥ durata):
    inizio_fase = adesso
    inverti il LED
```

</details>

## Prove di accettazione

| N. | Azione | Risultato atteso |
| --- | --- | --- |
| 1 | P1 = 0, P2 a metà | `1.0,50,500,500`, lampeggio regolare a 1 Hz |
| 2 | P1 al massimo, P2 a zero | `10.0,10,10,90`, lampi brevissimi |
| 3 | P1 al massimo, P2 al massimo | `10.0,90,90,10`, LED quasi sempre acceso |
| 4 | Conteggio dei lampi in 10 s con P1 a metà | Circa 55 lampi (5,5 Hz) |
| 5 | Rotazione di P2 durante un lampeggio lento | Il nuovo duty si applica dalla fase successiva |

## Estensioni facoltative

- **Verso il PWM.** Porta la frequenza massima a 100 Hz (1000 dHz) e osserva il LED con P2 a 10 % e a 90 %: oltre una certa frequenza i lampi non si distinguono più e cambia solo la luminosità apparente. Annota da quale frequenza succede.
- Aggiungi un filtro esponenziale sulle due letture per stabilizzare le stampe sulla scheda reale.
- Fai stampare la frequenza in giri al minuto (lampi al minuto).

## Criteri di valutazione

| Criterio | Punti |
| --- | --- |
| Mappature corrette, solo interi | 2 |
| Lampeggio a due fasi senza blocchi | 4 |
| Stampa periodica nel formato richiesto | 2 |
| Prove su scheda reale e osservazioni sull'estensione PWM | 2 |

## Soluzione

Prova a risolvere l'esercizio da solo prima di aprire la soluzione: [C++](soluzione/cpp/cpp.ino) · [MicroPython](soluzione/micropython/main.py).

Le due versioni sono state verificate sul computer con ADC simulato e producono le stesse stampe e le stesse commutazioni. Compilazione con il core ESP32, prova in Wokwi e collaudo su scheda: **da eseguire**.

## Navigazione del corso

- [📑 Indice generale](../../../README.md)
- [📂 Indice dell'esercitazione](../../README.md)
- [📝 Elenco degli esercizi](../README.md)
- [⬅️ Esercizio precedente](../02-Barra-di-LED-con-modalita/README.md)
- [➡️ Esercizio successivo](../04-Allarme-a-tre-stati/README.md)
