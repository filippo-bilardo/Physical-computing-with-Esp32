# Esercizio 02 – Barra di LED con modalità

> Un esercizio guidato che estende la barra di LED a quattro elementi e aggiunge un pulsante per passare dalla modalità barra alla modalità punto. Unisce soglie con isteresi, debounce e uscite calcolate da una tabella.

**Livello:** intermedio · **Durata indicativa:** 2 ore · **Guide di riferimento:** [04](../../04-Soglia-regolabile-e-isteresi.md), [05](../../05-Dal-potenziometro-alle-uscite.md); debounce del capitolo 03

## Obiettivo

Estendere la barra dell'[esempio 05_01](../../esempi/05_01-Barra-di-tre-LED/README.md) a **quattro LED** e aggiungere un **pulsante** che cambia il modo di visualizzazione:

- in modalità **barra** sono accesi tutti i LED fino al livello raggiunto;
- in modalità **punto** è acceso solo il LED del livello raggiunto.

L'esercizio unisce tre tecniche: soglie con isteresi, lettura di un pulsante con debounce e uscite calcolate da una tabella.

## Che cosa ti serve

- Scheda ESP32 DEVKIT V1, cavo USB dati, breadboard e cavetti.
- Un potenziometro lineare da 10 kΩ.
- Quattro LED (due verdi, un giallo, un rosso) e quattro resistenze da 220 Ω.
- Un pulsante normalmente aperto.

## Circuito

![Potenziometro su D34, quattro LED su D18, D19, D21 e D22, pulsante su D23](img/schema.svg)

*Figura 1 – quattro LED con la propria resistenza e un pulsante fra D23 e GND.*

| Da | A |
| --- | --- |
| Potenziometro, estremi | 3V3 e GND |
| Potenziometro, cursore | D34 (GPIO 34) |
| D18, D19, D21, D22 | resistenza da 220 Ω → anodo LED 1, 2, 3, 4 |
| Catodi dei LED | GND |
| D23 (GPIO 23) | un contatto del pulsante |
| Altro contatto del pulsante | GND |

Il pulsante non ha una resistenza esterna: usa il **pull-up interno** del GPIO 23, quindi a riposo legge 1 e premuto legge 0. In Wokwi usa il [diagramma fornito](diagram.json): puoi premere il pulsante con il mouse o tenendo premuto il tasto **Q**.

## Consegna

1. Quattro soglie equidistanti: **819, 1638, 2457, 3276**, con isteresi H = 40 su ciascuna.
2. Il programma esegue un giro ogni 20 ms (`delay(20)`); il livello va da 0 a 4 e un salto rapido della manopola deve poter cambiare più livelli in un solo campione.
3. All'avvio la modalità è **barra**.
4. Ogni **pressione** del pulsante (non il rilascio, non la pressione mantenuta) cambia modalità; per filtrare i rimbalzi un nuovo livello del pulsante è valido solo se due letture consecutive, a 20 ms di distanza, sono uguali.
5. Il cambio di modalità aggiorna subito i LED, anche se la manopola è ferma.
6. Il programma stampa l'intestazione `evento,codice,livello,modalita` e poi una riga solo quando cambia qualcosa: per esempio `livello,1700,2,barra` quando cambia il livello, `modalita,-,2,punto` quando cambia la modalità.
7. Nessuna attesa più lunga di 20 ms: il pulsante deve rispondere anche mentre giri la manopola.

![Accensione dei LED per i livelli da 0 a 4 nelle modalità barra e punto](img/modalita.svg)

*Figura 2 – la stessa scala di livelli mostrata nelle due modalità.*

## Procedura consigliata

1. **Barra a quattro LED.** Parti dall'esempio 05_01 e porta gli array a quattro elementi. Verifica in Wokwi le soglie in salita e in discesa.
2. **Funzione di visualizzazione.** Sposta l'accensione dei LED in una funzione `showLevel()` che usa il livello e la modalità. Per ora la modalità è una costante.
3. **Pulsante.** Aggiungi la lettura del pulsante con il filtro delle due letture uguali e fai cambiare la modalità sul fronte di pressione.
4. **Stampe.** Aggiungi le righe di evento e controlla che nessuna riga venga ripetuta senza motivo.
5. **Scheda reale.** Monta il circuito e ripeti le prove. Fermati vicino a una soglia: i LED non devono tremolare.

<details>
<summary>Suggerimento 1: barra o punto in una riga</summary>

Per il LED di indice `i` (da 0 a 3): in modalità barra è acceso se `i < level`, in modalità punto se `i == level - 1`. Con il livello 0 in modalità punto non si accende nulla.

</details>

<details>
<summary>Suggerimento 2: il debounce</summary>

Servono due variabili: la lettura del giro precedente e lo stato stabile. Se la lettura attuale è uguale a quella del giro precedente (quindi è rimasta ferma per 20 ms) ma diversa dallo stato stabile, aggiorni lo stato stabile; se il nuovo stato è "premuto" (LOW), hai trovato un fronte di pressione. I rimbalzi durano pochi millisecondi e non superano questo controllo.

</details>

## Prove di accettazione

| N. | Azione | Risultato atteso |
| --- | --- | --- |
| 1 | Manopola a 0, avvio | Tutti i LED spenti, modalità barra |
| 2 | Manopola lentamente verso l'alto | I LED si accendono a 859, 1678, 2497 e 3316 |
| 3 | Manopola lentamente verso il basso | I LED si spengono a 3236, 2417, 1598 e 779 |
| 4 | Livello 2, una pressione | Resta acceso solo il LED 2; stampa `modalita,-,2,punto` |
| 5 | Pressione mantenuta per 3 s | Un solo cambio di modalità |
| 6 | Pressione breve con rimbalzi (scheda reale) | Un solo cambio di modalità |
| 7 | Manopola ferma vicino a una soglia (scheda reale) | Nessun tremolio |

## Estensioni facoltative

- Aggiungi una terza modalità, **inversa**, in cui i LED accesi indicano lo spazio che manca al massimo.
- Una **pressione lunga** (oltre 1 s) spegne tutti i LED; una pressione breve li riaccende nella modalità precedente.
- Calcola le soglie con un ciclo a partire dal numero di LED, invece di scriverle nella tabella.

## Criteri di valutazione

| Criterio | Punti |
| --- | --- |
| Livelli corretti con isteresi su quattro soglie | 3 |
| Pulsante: fronte di pressione e debounce corretti | 3 |
| Visualizzazione separata dal calcolo del livello | 2 |
| Stampe solo sui cambiamenti, prove documentate | 2 |

## Soluzione

Prova a risolvere l'esercizio da solo prima di aprire la soluzione: [C++](soluzione/cpp/cpp.ino) · [MicroPython](soluzione/micropython/main.py).

Le due versioni sono state verificate sul computer simulando manopola e pulsante, rimbalzi compresi, e producono le stesse stampe e le stesse commutazioni. Compilazione con il core ESP32, prova in Wokwi e collaudo su scheda: **da eseguire**.

## Navigazione del corso

- [📑 Indice generale](../../../README.md)
- [📂 Indice dell'esercitazione](../../README.md)
- [📝 Elenco degli esercizi](../README.md)
- [⬅️ Esercizio precedente](../01-Voltmetro-con-taratura/README.md)
- [➡️ Esercizio successivo](../03-Lampeggiatore-con-due-manopole/README.md)
