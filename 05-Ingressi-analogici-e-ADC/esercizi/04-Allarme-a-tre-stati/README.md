# Esercizio 04 – Allarme a tre stati

> Un esercizio guidato in cui un potenziometro simula il livello di un serbatoio. Una macchina a stati con isteresi e tempo di conferma passa fra NORMALE, PREALLARME e ALLARME, ognuno con la propria segnalazione luminosa.

**Livello:** avanzato · **Durata indicativa:** 3 ore · **Guide di riferimento:** [04](../../04-Soglia-regolabile-e-isteresi.md), [05](../../05-Dal-potenziometro-alle-uscite.md); macchine a stati del capitolo 04

## Obiettivo

Un potenziometro simula un **sensore di livello** di un serbatoio. Il programma gestisce tre stati, ciascuno con la propria segnalazione:

| Stato | Significato | LED verde (D19) | LED rosso (D18) |
| --- | --- | --- | --- |
| NORMALE | livello sotto controllo | acceso | spento |
| PREALLARME | livello alto | spento | lampeggia ogni 250 ms |
| ALLARME | livello critico confermato | spento | acceso fisso |

L'esercizio riunisce isteresi, tempo di conferma, macchina a stati e temporizzazioni indipendenti in un solo programma.

## Che cosa ti serve

- Scheda ESP32 DEVKIT V1, cavo USB dati, breadboard e cavetti.
- Un potenziometro lineare da 10 kΩ.
- Un LED verde, un LED rosso e due resistenze da 220 Ω.

## Circuito

![Potenziometro su D34, LED verde su D19 e LED rosso su D18](img/schema.svg)

*Figura 1 – il potenziometro simula il sensore; i due LED mostrano lo stato.*

| Da | A |
| --- | --- |
| Potenziometro, estremi | 3V3 e GND |
| Potenziometro, cursore | D34 (GPIO 34) |
| D19 (GPIO 19) | resistenza da 220 Ω → anodo del LED verde |
| D18 (GPIO 18) | resistenza da 220 Ω → anodo del LED rosso |
| Catodi dei LED | GND |

In Wokwi usa il [diagramma fornito](diagram.json).

## Le regole

![Diagramma a tre stati con le condizioni di passaggio](img/stati.svg)

*Figura 2 – stati e transizioni: ogni passaggio ha due soglie.*

| Da | A | Condizione |
| --- | --- | --- |
| NORMALE | PREALLARME | codice ≥ 2500 |
| PREALLARME | NORMALE | codice ≤ 2400 |
| PREALLARME | ALLARME | codice ≥ 3500 **ininterrottamente per almeno 1 s** |
| ALLARME | PREALLARME | codice ≤ 3400 |

Dall'ALLARME non si torna direttamente al NORMALE: si passa sempre dal PREALLARME. Se il codice scende sotto 3500 prima che sia trascorso 1 s, il conteggio del tempo ricomincia da capo.

## Consegna

1. Campiona il potenziometro ogni 20 ms.
2. Realizza la macchina a stati con un `enum` in C++ (in MicroPython bastano tre costanti) e un `switch` o una catena di `if`.
3. Rispetta soglie, isteresi e tempo di conferma della tabella.
4. Il rosso lampeggia con un ritmo proprio (250 ms) indipendente dal campionamento.
5. A ogni cambio di stato stampa `tempo_ms,codice,stato`; nessuna stampa negli altri casi.
6. Nessun `delay()` o `sleep_ms()` lungo.

## Procedura consigliata

1. **Due stati.** Parti da NORMALE e PREALLARME con la sola isteresi 2500/2400. Verifica le transizioni in Wokwi.
2. **Terzo stato senza conferma.** Aggiungi ALLARME con le soglie 3500/3400.
3. **Tempo di conferma.** Aggiungi le variabili che ricordano se il codice è sopra 3500 e da quando.
4. **Uscite.** Calcola lo stato dei LED in base allo stato del sistema, in un solo punto del programma.
5. **Prova a tempo.** In Wokwi porta la manopola oltre 3500 per meno di un secondo e poi per più di un secondo; confronta il comportamento con la figura 3.

![Andamento simulato del codice e dello stato calcolato dalla soluzione](img/andamento.svg)

*Figura 3 – simulazione della soluzione: il primo superamento di 3500 dura 0,5 s e non basta; il secondo dura più di 1 s e attiva l'allarme.*

<details>
<summary>Suggerimento 1: il tempo di conferma</summary>

Servono due variabili: `above` (il codice è sopra 3500?) e `aboveSince` (da quando?). Quando il codice supera 3500 e `above` è falso, metti `above = true` e memorizza l'istante. Quando il codice scende sotto 3500, metti `above = false`. La transizione verso ALLARME avviene se `above` è vero e `now - aboveSince >= 1000`.

</details>

<details>
<summary>Suggerimento 2: dove accendere i LED</summary>

Non accendere i LED dentro le transizioni: ricava le uscite dallo stato a ogni giro, per esempio `verde = (stato == NORMALE)`, `rosso = (stato == ALLARME) || (stato == PREALLARME && lampeggio)`. Così le uscite sono sempre coerenti con lo stato.

</details>

## Prove di accettazione

| N. | Azione | Risultato atteso |
| --- | --- | --- |
| 1 | Avvio con la manopola a zero | NORMALE, verde acceso |
| 2 | Codice da 2450 a 2550 | PREALLARME, il rosso lampeggia |
| 3 | Codice oscillante fra 2420 e 2480 | Nessun cambio di stato |
| 4 | Codice a 3600 per 0,5 s, poi a 3000 | Resta PREALLARME |
| 5 | Codice a 3600 per 2 s | ALLARME dopo circa 1 s, rosso fisso |
| 6 | Da ALLARME, codice a 3450 | Resta ALLARME |
| 7 | Da ALLARME, codice a 2000 | Prima PREALLARME, poi NORMALE: due righe stampate |

La prova 7 produce due righe nello stesso istante o a 20 ms di distanza, a seconda di come hai scritto la macchina a stati: annota quale comportamento hai scelto e perché.

## Estensioni facoltative

- Aggiungi un pulsante di **tacitazione**: in ALLARME una pressione spegne il rosso, che si riaccende solo se si esce e si rientra nell'allarme.
- Rendi regolabile la soglia di allarme con un secondo potenziometro su D35, mantenendo i limiti in scala come nell'esempio 04_01.
- Aggiungi un buzzer che suoni solo in ALLARME (anticipazione del capitolo 06).

## Criteri di valutazione

| Criterio | Punti |
| --- | --- |
| Macchina a stati corretta, con isteresi su entrambi i passaggi | 3 |
| Tempo di conferma che riparte a ogni interruzione | 3 |
| Uscite ricavate dallo stato, lampeggio indipendente | 2 |
| Stampa degli eventi e prove documentate | 2 |

## Soluzione

Prova a risolvere l'esercizio da solo prima di aprire la soluzione: [C++](soluzione/cpp/cpp.ino) · [MicroPython](soluzione/micropython/main.py).

Le due versioni sono state verificate sul computer con ADC simulato e producono le stesse transizioni negli stessi istanti. Compilazione con il core ESP32, prova in Wokwi e collaudo su scheda: **da eseguire**.

## Navigazione del corso

- [📑 Indice generale](../../../README.md)
- [📂 Indice dell'esercitazione](../../README.md)
- [📝 Elenco degli esercizi](../README.md)
- [⬅️ Esercizio precedente](../03-Lampeggiatore-con-due-manopole/README.md)
