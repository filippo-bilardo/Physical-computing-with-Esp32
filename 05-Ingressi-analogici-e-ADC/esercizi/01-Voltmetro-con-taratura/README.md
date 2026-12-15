# Esercizio 01 – Voltmetro con taratura

> Un esercizio guidato che trasforma l’ESP32 in un voltmetro didattico: media di 16 campioni, conversione in millivolt con una taratura a due punti ricavata dalle proprie misure e confronto con la conversione calibrata della piattaforma.

**Livello:** base · **Durata indicativa:** 2 ore · **Guide di riferimento:** [01](../../01-Potenziometro-e-ADC.md), [02](../../02-Risoluzione-attenuazione-e-misura.md), [03](../../03-Campionamento-rumore-e-filtri.md)

## Obiettivo

Costruire un voltmetro didattico che misura la tensione del cursore di un potenziometro. Il programma fa la media di 16 campioni, converte il codice in millivolt con una **taratura a due punti** ricavata dalle tue misure e la confronta con la conversione calibrata della piattaforma. Alla fine saprai dire quanto è accurata la tua ESP32, e in quale intervallo.

## Che cosa ti serve

- Scheda ESP32 DEVKIT V1, cavo USB dati, breadboard e cavetti.
- Un potenziometro lineare da 10 kΩ.
- Un multimetro digitale, solo per la parte su scheda reale.

## Circuito

![Potenziometro su D34 e multimetro fra cursore e GND](img/schema.svg)

*Figura 1 – il multimetro misura la stessa tensione che l'ADC converte.*

| Da | A |
| --- | --- |
| Potenziometro, estremo VCC | 3V3 |
| Potenziometro, cursore SIG | D34 (GPIO 34) |
| Potenziometro, estremo GND | GND |
| Multimetro, puntale rosso (V) | cursore del potenziometro |
| Multimetro, puntale nero (COM) | GND |

In Wokwi usa il [diagramma fornito](diagram.json); il simulatore non ha un multimetro.

## Consegna

Scrivi un programma, in C++ o in MicroPython (meglio in entrambi), che rispetti questi requisiti:

1. legge GPIO 34 ogni **10 ms** (basta `delay(10)` o `sleep_ms(10)`);
2. ogni **16 campioni** calcola la media intera (media a blocchi);
3. converte la media in millivolt con la retta per due punti `(C1, MV1)` e `(C2, MV2)`, dichiarati come costanti;
4. legge anche i millivolt calibrati della piattaforma (`analogReadMilliVolts()` o `read_uv()`);
5. stampa una riga per blocco nel formato `codice_medio,mV_taratura,mV_piattaforma,zona`, dove `zona` vale `tarata` se la media è fra C1 e C2, altrimenti `fuori`;
6. usa solo aritmetica intera.

## Procedura consigliata

![Le quattro fasi della taratura: punto basso, punto alto, costanti, verifica](img/procedura.svg)

*Figura 2 – le quattro fasi della taratura sulla scheda reale.*

**Fase 1 – Wokwi.** Scrivi il programma partendo dall'[esempio 01_01](../../esempi/01_01-Lettura-del-potenziometro/README.md). Aggiungi prima la media a blocchi e verifica che a manopola ferma la stampa arrivi ogni 160 ms circa. Poi aggiungi la conversione. Come punti provvisori usa quelli della guida 02: `C1 = 560, MV1 = 500, C2 = 2420, MV2 = 2000`.

**Fase 2 – Punto basso.** Sulla scheda reale porta la manopola finché il multimetro indica circa 0,5 V. Annota il codice medio stampato e la tensione del multimetro in millivolt: sono C1 e MV1.

**Fase 3 – Punto alto.** Ripeti intorno a 2,0 V per ottenere C2 e MV2. Inserisci i quattro valori nel programma e ricarica.

**Fase 4 – Verifica.** Scegli tre posizioni **diverse** da quelle usate per la taratura, due dentro la zona tarata e una fuori. Per ciascuna annota multimetro, `mV_taratura` e `mV_piattaforma`, e calcola gli errori.

| Posizione | Multimetro (mV) | mV_taratura | Errore taratura | mV_piattaforma | Errore piattaforma | Zona |
| --- | --- | --- | --- | --- | --- | --- |
| 1 | | | | | | |
| 2 | | | | | | |
| 3 | | | | | | |

<details>
<summary>Suggerimento 1: la media a blocchi</summary>

Un ciclo `for` di 16 giri: in ciascuno aggiungi un campione alla somma e attendi 10 ms. Alla fine calcoli `somma / 16` e stampi. All'inizio del blocco successivo la somma riparte da zero.

</details>

<details>
<summary>Suggerimento 2: la retta e i numeri negativi</summary>

`MV1 + (codice − C1) · (MV2 − MV1) / (C2 − C1)`. Se il codice è minore di C1 il numeratore è negativo. In C++ la divisione intera tronca verso zero; in MicroPython `//` arrotonda verso il basso, e per i negativi il risultato è diverso di 1. Se vuoi stampe identiche nei due linguaggi, scrivi in MicroPython una piccola funzione che tronchi verso zero.

</details>

<details>
<summary>Suggerimento 3: in Wokwi non c'è il multimetro</summary>

In Wokwi la tensione del cursore è esattamente `codice · 3300 / 4095` millivolt. Puoi usare questo valore come "misura" per provare la procedura, ma la taratura vera si fa solo sulla scheda.

</details>

## Prove di accettazione

| N. | Azione | Risultato atteso |
| --- | --- | --- |
| 1 | Manopola ferma | Una riga ogni 160 ms circa |
| 2 | Manopola sul punto C1 | `mV_taratura` uguale a MV1 |
| 3 | Manopola sul punto C2 | `mV_taratura` uguale a MV2 |
| 4 | Manopola all'estremo GND | `zona` vale `fuori` |
| 5 | Tre posizioni di verifica nella zona tarata | Errore entro ±30 mV rispetto al multimetro (valore indicativo: annota il tuo) |
| 6 | Confronto C++ e MicroPython | Stesse colonne e stesso formato |

## Estensioni facoltative

- Stampa la tensione in volt con tre decimali (`1,258 V`) usando solo interi: parte intera `mV / 1000`, parte decimale `mV % 1000` con gli zeri iniziali.
- Aggiungi una terza misura di taratura e usa due rette, una per metà intervallo: è una **taratura a tratti**.
- Calcola e stampa anche il minimo e il massimo di ogni blocco, per vedere il rumore.

## Criteri di valutazione

| Criterio | Punti |
| --- | --- |
| Campionamento ogni 10 ms e media a blocchi corretta | 3 |
| Conversione con la retta, solo interi, costanti con nomi chiari | 3 |
| Tabella di verifica completa con errori calcolati | 2 |
| Relazione: in quale intervallo ti fidi del voltmetro e perché | 2 |

## Soluzione

Prova a risolvere l'esercizio da solo prima di aprire la soluzione: [C++](soluzione/cpp/cpp.ino) · [MicroPython](soluzione/micropython/main.py).

Le due versioni sono state verificate sul computer con ADC simulato e producono le stesse stampe. Compilazione con il core ESP32, prova in Wokwi e collaudo su scheda: **da eseguire**.

## Navigazione del corso

- [📑 Indice generale](../../../README.md)
- [📂 Indice dell'esercitazione](../../README.md)
- [📝 Elenco degli esercizi](../README.md)
- [➡️ Esercizio successivo](../02-Barra-di-LED-con-modalita/README.md)
