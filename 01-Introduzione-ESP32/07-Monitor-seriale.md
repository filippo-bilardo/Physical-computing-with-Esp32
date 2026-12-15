# Il monitor seriale

> Il monitor seriale è la finestra di dialogo fra computer e scheda. La guida spiega come aprirlo in Arduino IDE, Thonny e Wokwi, come scegliere la velocità corretta, come inviare comandi alla scheda e come trasformare i valori stampati in un grafico con il plotter.

## Obiettivi e prerequisiti

**Prerequisiti:** [guida 04](04-Arduino-IDE-e-DOIT-DevKit-V1.md) (Arduino IDE e scheda DEVKIT V1), [guida 05](05-Driver-USB-seriale.md) (driver USB-seriale) e un primo programma caricato.

Al termine saprai aprire il monitor seriale in Arduino IDE, Thonny e Wokwi, scegliere la velocità corretta, inviare un comando alla scheda e tracciare un grafico dei valori stampati.

## Che cos'è il monitor seriale

Il monitor seriale è la finestra in cui il computer mostra i caratteri che l'ESP32 invia attraverso il cavo USB, e da cui puoi inviarne alla scheda. È lo strumento più semplice per sapere che cosa sta facendo un programma: valori letti, stati, messaggi di errore.

![Percorso dei dati fra ESP32, convertitore USB-UART e computer](img/01-07-monitor-seriale.svg)

*Figura 1 – l'ESP32 parla in UART, il convertitore della scheda traduce in USB, il computer mostra i caratteri.*

La comunicazione è **seriale**: i bit viaggiano uno dopo l'altro, a una velocità fissa espressa in **baud** (bit al secondo). Nel corso usiamo sempre **115200 baud**. Programma e monitor devono usare la stessa velocità: se non coincidono compaiono caratteri senza senso.

A 115200 baud passano circa 11 500 caratteri al secondo. Sono tanti, ma non infiniti: una riga di 50 caratteri richiede circa 4 ms.

## In C++ con Arduino IDE

Nel programma:

```cpp
void setup() {
  Serial.begin(115200);          // Stessa velocità del monitor.
  Serial.println("Avvio");      // Testo e poi a capo.
}

void loop() {
  int code = analogRead(34);
  Serial.print("codice: ");      // Senza andare a capo.
  Serial.println(code);
  delay(500);
}
```

- `Serial.print()` stampa senza andare a capo, `Serial.println()` va a capo alla fine.
- Sull'ESP32 esiste anche `Serial.printf("codice: %d\n", code);`, comodo per righe con più valori.

Per aprire il monitor in **Arduino IDE 2**:

1. Carica il programma.
2. Apri **Strumenti → Monitor seriale** (oppure Ctrl+Maiusc+M, o l'icona della lente in alto a destra). Il monitor compare nella parte bassa della finestra.
3. Nel menu a destra del monitor scegli **115200 baud**.
4. Se mancano le prime righe, premi il pulsante **EN** della scheda: il programma riparte e ristampa tutto dall'inizio.

All'avvio l'ESP32 stampa alcune righe di sistema, per esempio `rst:0x1 (POWERON_RESET),boot:0x13 …`, prima di quelle del tuo programma: sono normali.

## In MicroPython con Thonny

In MicroPython basta `print()`:

```python
from machine import ADC, Pin
from time import sleep_ms

pot = ADC(Pin(34), atten=ADC.ATTN_11DB)
while True:
    print('codice:', pot.read_u16() >> 4)
    sleep_ms(500)
```

In Thonny il monitor seriale è il pannello **Shell**, in basso:

- le righe stampate compaiono nella Shell mentre il programma gira;
- **Ctrl+C** interrompe il programma e mostra il prompt `>>>` (la REPL), dove puoi scrivere istruzioni Python una alla volta;
- **Ctrl+D** riavvia MicroPython ed esegue di nuovo `main.py`.

La velocità è impostata da Thonny: non devi scegliere i baud.

## In Wokwi

Quando il diagramma collega la scheda al monitor (le connessioni `esp:TX0` e `esp:RX0` verso `$serialMonitor`, presenti in tutti gli esempi del corso), il monitor si apre da solo sotto il circuito appena avvii la simulazione. Nei progetti MicroPython lo stesso pannello è la console della REPL. Puoi scrivere nella casella in basso per inviare testo al programma.

## Inviare comandi alla scheda

Il monitor funziona anche al contrario: ciò che scrivi arriva al programma. In C++:

```cpp
if (Serial.available() > 0) {                    // È arrivato qualcosa?
  String command = Serial.readStringUntil('\n'); // Legge fino all'a capo.
  command.trim();                                // Toglie spazi e '\r'.
  if (command == "on") {
    digitalWrite(18, HIGH);
  } else if (command == "off") {
    digitalWrite(18, LOW);
  }
}
```

Nel menu del monitor di Arduino IDE scegli **A capo (NL)** come fine riga: è il carattere `'\n'` che il programma aspetta. Con "Nessun fine riga" `readStringUntil()` attende un secondo prima di restituire il testo.

In MicroPython si usa `input()`, che però **ferma il programma** finché non premi Invio:

```python
command = input('Scrivi on oppure off: ').strip()
led.value(1 if command == 'on' else 0)
```

## Il plotter: valori come grafico

Se ogni riga contiene solo numeri, puoi vederli come curve:

- **Arduino IDE 2:** Strumenti → **Plotter seriale**. Il formato `nome:valore,nome:valore` assegna un nome a ogni curva, per esempio `grezzo:2047,media:2040`.
- **Thonny:** Visualizza → **Plotter**. Mostra come curve i numeri presenti nelle righe stampate nella Shell.

Una riga per campione, sempre con le stesse colonne: è il formato usato negli esempi del [capitolo 05](../05-Ingressi-analogici-e-ADC/README.md).

## Buone pratiche e debug

| Sintomo | Causa probabile | Soluzione |
| --- | --- | --- |
| Caratteri senza senso | Velocità diversa fra programma e monitor | Imposta 115200 baud in entrambi |
| Nessuna riga | Manca `Serial.begin()`, porta sbagliata o programma bloccato | Controlla `setup()`, la porta e premi EN |
| Mancano le prime righe | Il monitor è stato aperto dopo l'avvio | Premi EN per riavviare la scheda |
| "Porta occupata" | Un altro programma usa la porta (Thonny, un secondo monitor) | Chiudi l'altro programma: una porta serve un solo programma alla volta |
| Thonny non risponde | Il programma gira e occupa la Shell | Premi Ctrl+C |
| Il comando inviato non viene riconosciuto | Fine riga sbagliato, spazi o `'\r'` in più | Scegli "A capo (NL)" e usa `trim()` / `strip()` |

Altre buone pratiche:

- **Stampa con moderazione:** una riga ogni 100–500 ms basta per leggere; stampare a ogni giro rallenta il programma e rende il testo illeggibile.
- **Dai un nome ai valori** (`codice: 2047`) o stampa un'intestazione CSV all'avvio (`codice,percentuale`).
- **Togli le stampe di debug** quando non servono più, o raccoglile sotto una costante `DEBUG`.

## Autovalutazione

1. **Il monitor mostra caratteri senza senso. Qual è la causa più probabile?**

   - A. Il cavo USB è solo di alimentazione.
   - B. La velocità del monitor è diversa da quella di `Serial.begin()`.
   - C. Il programma usa `println()` invece di `print()`.
   - D. La scheda non è alimentata.

2. **Che cosa fa Ctrl+C nella Shell di Thonny?**

   - A. Copia il testo selezionato e basta.
   - B. Interrompe il programma e mostra il prompt della REPL.
   - C. Cancella `main.py`.
   - D. Cambia la velocità della porta.

3. **Arduino IDE segnala che la porta è occupata. Che cosa controlli per primo?**

   - A. La resistenza del LED.
   - B. Che Thonny o un altro monitor non abbiano la porta aperta.
   - C. La versione del core ESP32.
   - D. La velocità di caricamento.

4. **Quale riga è adatta al Plotter seriale di Arduino IDE 2?**

   - A. `Il valore letto adesso è 2047!`
   - B. `grezzo:2047,media:2040`
   - C. `2047 mV circa, forse`
   - D. Una riga vuota dopo ogni valore.

## Esercizi pratici

1. **Velocità sbagliata.** Carica un programma che stampa a 115200 baud e apri il monitor a 9600. Descrivi che cosa vedi, poi correggi.
2. **Comandi.** Collega un LED a GPIO 18 con una resistenza da 220 Ω e completa il frammento della sezione "Inviare comandi" perché risponda `LED acceso`, `LED spento` o `Comando sconosciuto`. Provalo in Wokwi e sulla scheda.
3. **Grafico.** Stampa ogni 50 ms una riga `seno:…,coseno:…` con due onde calcolate dal programma e osservale nel Plotter seriale o nel Plotter di Thonny.

## Soluzioni dell'autovalutazione

1. **B.** Con velocità diverse i bit vengono letti nel momento sbagliato e diventano altri caratteri.
2. **B.** Ctrl+C interrompe il programma in esecuzione e restituisce il prompt `>>>`.
3. **B.** Una porta seriale può essere aperta da un solo programma alla volta.
4. **B.** Il plotter riconosce le coppie `nome:valore` separate da virgole.

## Riferimenti

- [Arduino, Serial Monitor in Arduino IDE 2](https://docs.arduino.cc/software/ide-v2/tutorials/ide-v2-serial-monitor/)
- [Arduino, Serial Plotter in Arduino IDE 2](https://docs.arduino.cc/software/ide-v2/tutorials/ide-v2-serial-plotter/)
- [Arduino, riferimento della classe Serial](https://docs.arduino.cc/language-reference/en/functions/communication/serial/)
- [Thonny e MicroPython](https://github.com/thonny/thonny/wiki/MicroPython)
- [Wokwi, monitor seriale](https://docs.wokwi.com/guides/serial-monitor)

## Navigazione del corso

- [📑 Indice generale](../README.md)
- [📂 Indice dell'esercitazione](./README.md)
- [⬅️ Guida precedente](06-Wokwi-e-Tinkercad.md)
- [➡️ Guida successiva](../02-Uscite-digitali-e-LED/01-Circuiti-LED-e-resistenze.md)
