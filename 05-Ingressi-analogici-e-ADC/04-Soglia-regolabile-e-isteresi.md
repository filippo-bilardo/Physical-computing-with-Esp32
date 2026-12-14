# Soglia regolabile e isteresi

## Obiettivi e prerequisiti

Prerequisiti: guide 01–03 e stato booleano dell'esercitazione 04. Imparerai a confrontare due ingressi analogici e a mantenere uno stato all'interno di una banda di isteresi.

## Teoria e collegamento con l'architettura

### Il primo potenziometro simula un sensore

Nell'[esempio completo](esempi/04_01-Soglia-regolabile-con-isteresi/README.md) un potenziometro sul GPIO 34 produce il segnale da controllare. Il secondo, sul GPIO 35, regola il centro della soglia. Il LED sul GPIO 18 indica l'allarme; la sua resistenza da 220 Ω resta necessaria.

![Collegamento di due potenziometri e di un LED con resistenza alla DOIT ESP32 DEVKIT V1](img/05-04-collegamento-soglia-isteresi.svg)

*Figura 1 – P1 (segnale) su GPIO 34, P2 (soglia) su GPIO 35, LED rosso con resistenza da 220 Ω su GPIO 18. I due potenziometri condividono 3V3 e GND.*

Il confronto è fatto in **codici ADC**, non in volt, gradi o altre unità fisiche. I due canali vengono letti uno dopo l'altro, non simultaneamente. Per una misura strumentale servirebbe anche caratterizzare la risposta dei singoli canali.

### Perché una sola soglia può far commutare continuamente

La regola semplice `allarme = segnale >= soglia` cambia stato a ogni passaggio attorno allo stesso valore. Con una soglia di 2000, una sequenza 1999, 2001, 1998, 2002 può alternare il LED senza una variazione significativa del fenomeno osservato.

L'**isteresi** usa due limiti: uno alto per accendere e uno basso per spegnere. Fra i limiti si mantiene lo stato precedente. Non è una media e non attende che il segnale resti stabile per un certo tempo: è un filtro della decisione basato su una banda e sulla memoria dello stato.

![Confronto fra soglia singola e isteresi su un segnale rumoroso](img/05-04-soglia-singola-e-isteresi.svg)

*Figura 2 – lo stesso segnale con rumore di ±60 codici. Con una soglia singola il LED commuta più volte mentre il segnale attraversa la soglia; con l'isteresi commuta una volta in salita e una in discesa.*

| Stato attuale | Condizione sul campione | Nuovo stato |
| --- | --- | --- |
| Spento | `segnale >= alta` | Acceso |
| Spento | `segnale < alta` | Spento |
| Acceso | `segnale <= bassa` | Spento |
| Acceso | `segnale > bassa` | Acceso |

La stessa regola come macchina a due stati:

```mermaid
stateDiagram-v2
    [*] --> SPENTO
    SPENTO --> ACCESO: segnale ≥ alta
    ACCESO --> SPENTO: segnale ≤ bassa
    SPENTO --> SPENTO: segnale < alta
    ACCESO --> ACCESO: segnale > bassa
```

Con centro 2000 e **semibanda H = 100 codici**, il limite basso è 1900 e quello alto è 2100. La banda totale è larga 200 codici. Non sono 200 mV: la trasformazione in tensione richiederebbe il modello di misura.

```text
Segnale:       1800  2050  2100  2050  1900
Stato LED:        0     0     1     1     0
```

![Ciclo di isteresi: accensione a 2100 e spegnimento a 1900](img/05-04-ciclo-di-isteresi.svg)

*Figura 3 – il percorso in salita (verde) e quello in discesa (blu) sono diversi. Nella banda gialla il LED conserva lo stato in cui si trovava.*

### Mantenere raggiungibili entrambi i limiti

Se il potenziometro regolasse il centro da 0 a 4095, aggiungere e sottrarre 100 potrebbe portare i limiti fuori dalla scala disponibile. Negli esempi trasformiamo quindi la regolazione grezza in un centro compreso fra 100 e 3995:

```text
centro = H + regolazione × (4095 − 2 × H) / 4095
bassa  = centro − H
alta   = centro + H
```

La divisione è intera per difetto. Con regolazione 0, centro 100 e limiti 0/200; con regolazione 4095, centro 3995 e limiti 3895/4095. Entrambi i passaggi restano raggiungibili nella scala dei codici. Nell'esempio modifica H soltanto nell'intervallo **1–2047**.

![Centro, limite alto e limite basso in funzione della regolazione di P2](img/05-04-limiti-e-regolazione.svg)

*Figura 4 – al variare della regolazione la banda si sposta lungo la scala senza mai uscire dall'intervallo 0–4095. I punti corrispondono ai valori della tabella dell'esempio.*

La soglia visualizzata è il centro trasformato, non il valore grezzo del secondo potenziometro. Muovere quel potenziometro può cambiare lo stato del LED anche se il segnale resta fermo: è il comportamento voluto di una soglia regolabile.

### Come scegliere la semibanda H

La banda di isteresi deve essere **più larga del rumore**: se a segnale fermo le letture oscillano di un'escursione `E = massimo − minimo`, serve almeno `2H > E`. In caso contrario il rumore può ancora attraversare entrambi i limiti. Una banda troppo larga, però, rende il comando “pigro”: per tornare indietro il segnale deve percorrere `2H` codici.

Esempio: a segnale fermo misuri un'escursione di 40 codici (fase 3 dell'[esercitazione guidata](esercizi/01-Esercitazione-guidata-ADC/README.md)).

```text
condizione minima:   2H > 40      →  H > 20
con margine × 2:     H = 40       →  banda totale 80 codici
```

Il margine tiene conto del fatto che l'escursione di pochi blocchi sottostima i picchi rari. Se il segnale controllato oscilla lentamente per motivi propri, come una temperatura che varia attorno alla soglia, quell'oscillazione va aggiunta al rumore nella scelta di H.

### Isteresi in hardware: il trigger di Schmitt

Lo stesso principio esiste in elettronica. Un **trigger di Schmitt** è un comparatore con retroazione positiva: la soglia di commutazione in salita è più alta di quella in discesa. Integrati come il 74HC14 lo usano per “ripulire” segnali digitali lenti o rumorosi. Nel nostro progetto l'isteresi è **software**: le due soglie sono numeri nel programma e possono essere regolate senza cambiare componenti.

L'isteresi si incontra anche negli oggetti di uso quotidiano. Un termostato può accendere il riscaldamento sotto 19,5 °C e spegnerlo sopra 20,5 °C. Qui la logica è **invertita** rispetto al nostro allarme, perché il comando si attiva quando il segnale scende, ma la banda di 1 °C ha lo stesso scopo: evitare accensioni e spegnimenti continui attorno a 20 °C.

### Varianti della regola

**Limiti indipendenti.** Non è obbligatorio partire da centro e semibanda: si possono fissare direttamente le due soglie, anche in percentuale.

```cpp
if (!alarmOn && percent >= 75) {
  alarmOn = true;
} else if (alarmOn && percent <= 70) {
  alarmOn = false;
}
```

**Logica invertita.** Per un allarme di livello basso si scambiano i ruoli: si accende con `segnale <= bassa` e si spegne con `segnale >= alta`.

**Tempo di permanenza.** L'isteresi filtra la decisione nello **spazio dei valori**. Un tempo di permanenza la filtra nel **tempo**: il cambio avviene solo se la nuova condizione resta vera per K campioni consecutivi. Le due tecniche si possono combinare.

```cpp
const int CONFIRM = 5;  // 5 campioni consecutivi, circa 100 ms con T = 20 ms
int confirmCount = 0;

// Dopo la lettura di signal e il calcolo di lower e upper:
const bool wantOn = alarmOn ? (signal > lower) : (signal >= upper);
if (wantOn != alarmOn) {
  confirmCount++;
  if (confirmCount >= CONFIRM) {
    alarmOn = wantOn;
    confirmCount = 0;
  }
} else {
  confirmCount = 0;  // La condizione non e' stata confermata: si ricomincia.
}
```

```python
CONFIRM = 5
confirm_count = 0

# Dopo la lettura di signal e il calcolo di lower e upper:
want_on = (signal > lower) if alarm_on else (signal >= upper)
if want_on != alarm_on:
    confirm_count += 1
    if confirm_count >= CONFIRM:
        alarm_on = want_on
        confirm_count = 0
else:
    confirm_count = 0
```

**Media prima del confronto.** Come nell'attività conclusiva del capitolo, la decisione può usare la media di un blocco invece del singolo campione. La media riduce il rumore e permette una banda più stretta, al prezzo del ritardo studiato nella guida 03.

### Stampare gli eventi invece dello stato

Per collaudare un comparatore è più utile registrare **quando** cambia lo stato che stamparlo continuamente. Basta confrontare lo stato nuovo con quello precedente:

```cpp
if (alarmOn != previousAlarm) {
  switches++;
  Serial.print(alarmOn ? "ACCESO" : "SPENTO");
  Serial.print(" a ");
  Serial.print(now);
  Serial.print(" ms, commutazioni: ");
  Serial.println(switches);
  previousAlarm = alarmOn;
}
```

```python
if alarm_on != previous_alarm:
    switches += 1
    print('ACCESO' if alarm_on else 'SPENTO', 'a', now, 'ms, commutazioni:', switches)
    previous_alarm = alarm_on
```

Contare le commutazioni rende **misurabile** l'effetto dell'isteresi. Con le stesse manovre lente attorno alla soglia, la soglia singola produce più commutazioni dell'isteresi, come nella figura 2.

### Perché i limiti restano sempre nella scala

La trasformazione del centro si può verificare con i due casi estremi:

```text
regolazione = 0     →  centro = H                                →  bassa = 0,          alta = 2H
regolazione = 4095  →  centro = H + 4095 × (4095 − 2H) / 4095 = 4095 − H  →  bassa = 4095 − 2H, alta = 4095
```

Fra i due estremi il centro cresce con la regolazione e la divisione intera può solo arrotondare per difetto, quindi `alta` non supera mai 4095 e `bassa` non scende sotto 0. Il limite `H ≤ 2047` garantisce che `4095 − 2H` resti almeno 1: con H più grande la banda occuperebbe l'intera scala e il centro non potrebbe più muoversi.

### Dai codici alle unità fisiche

Il confronto in codici è semplice e veloce, ma una soglia espressa in codici cambia significato se cambiano attenuazione, risoluzione o scheda. Quando la soglia ha un significato fisico, per esempio “allarme sopra 2,0 V”, ci sono due strade:

- confrontare valori già convertiti in millivolt con `analogReadMilliVolts()` o `read_uv()`, esprimendo anche H in millivolt;
- convertire una volta sola la soglia fisica in codici con la calibrazione a due punti della [guida 02](02-Risoluzione-attenuazione-e-misura.md) e confrontare i codici.

In entrambi i casi la soglia eredita l'incertezza della conversione: nella relazione dichiarala insieme al valore.

## Esempi commentati

In C++, dopo le due letture e il calcolo dei limiti:

```cpp
if (!alarmOn && signal >= upper) {
  alarmOn = true;
} else if (alarmOn && signal <= lower) {
  alarmOn = false;
}
digitalWrite(18, alarmOn ? HIGH : LOW);
```

In MicroPython:

```python
if not alarm_on and signal >= upper:
    alarm_on = True
elif alarm_on and signal <= lower:
    alarm_on = False
led.value(1 if alarm_on else 0)
```

I due casi sono alternativi. Dentro la banda non si assegna un nuovo valore all'allarme; la RAM conserva quello precedente. È una macchina a due stati. Il riavvio parte spento; alla prima lettura, dopo circa 20 ms, un segnale già oltre il limite alto lo accende, mentre un segnale nella banda mantiene lo stato iniziale.

Il ciclo acquisisce i due ingressi ogni 20 ms nominali e stampa un riepilogo ogni 200 ms, senza acquisizioni aggiuntive per la stampa. Il LED può quindi cambiare prima che compaia la successiva riga seriale. Un impulso interamente fra due campioni può non essere rilevato.

## Buone pratiche e debug

- Leggi i limiti stampati, invece di usare la sola posizione della manopola per prevedere il cambio.
- Confronta i valori nella stessa scala: non usare 32768 come soglia di codici a 12 bit.
- Il rumore più grande della banda può ancora produrre commutazioni. Isteresi, media e debounce risolvono problemi diversi.
- Se il segnale rimane nella banda dopo il riavvio, LED spento è il comportamento definito.
- Per confrontare con il caso senza isteresi, sostituisci la decisione con un solo confronto al centro; non impostare H a zero lasciando invariati i due confronti inclusivi.

## Riepilogo

- Una soglia singola commuta a ogni attraversamento, anche a causa del rumore.
- L'isteresi usa due limiti e la **memoria dello stato**: nella banda nulla cambia.
- Scegli `2H` maggiore dell'escursione del rumore, con margine; una banda troppo larga rende il comando poco sensibile.
- Isteresi (sui valori), tempo di permanenza (sul tempo) e media (sul rumore) risolvono problemi diversi e si possono combinare.
- I confronti sono in codici: per soglie fisiche servono una conversione dichiarata e la sua incertezza.

## Autovalutazione

1. **L'allarme è acceso e il segnale si trova strettamente fra i due limiti. Che cosa accade?**

   - A. Si spegne sempre.
   - B. Mantiene lo stato acceso.
   - C. Lampeggia a 50 Hz.
   - D. Si riavvia il programma.

2. **Con H = 100 codici, la banda totale è larga:**

   - A. 100 V.
   - B. 100 codici.
   - C. 200 codici.
   - D. 4095 codici in ogni caso.

3. **Perché il centro è limitato a 100–3995?**

   - A. Per mantenere i due limiti dentro 0–4095.
   - B. Per cambiare l'alimentazione del potenziometro.
   - C. Per ottenere un ADC a 16 bit.
   - D. Per eliminare la resistenza del LED.

4. **A segnale fermo misuri un'escursione di 60 codici. Quale semibanda è il minimo indispensabile?**

   - A. H = 10.
   - B. H = 20.
   - C. H maggiore di 30.
   - D. H = 2047 in ogni caso.

5. **Un termostato accende il riscaldamento sotto 19,5 °C e lo spegne sopra 20,5 °C. Il riscaldamento è acceso e la temperatura vale 20,0 °C. Che cosa succede?**

   - A. Si spegne subito.
   - B. Resta acceso.
   - C. Lampeggia.
   - D. Si accende un secondo riscaldamento.

6. **Qual è la differenza fra isteresi e tempo di permanenza?**

   - A. Nessuna: sono sinonimi.
   - B. L'isteresi separa le soglie nei valori; la permanenza richiede che la condizione duri un certo tempo.
   - C. L'isteresi funziona solo in hardware.
   - D. La permanenza elimina la necessità di campionare.

## Esercizi pratici

1. **Consegna:** fissa la soglia, sali oltre il limite alto e poi torna nella banda senza superare quello basso.

   **Risultato atteso:** il LED si accende e resta acceso nella banda; si spegne soltanto raggiungendo o scendendo sotto il limite basso.

2. **Consegna:** riavvia con il segnale nella banda, poi con segnale sopra il limite alto.

   **Risultato atteso:** nel primo caso resta spento; nel secondo si accende alla prima acquisizione utile.

3. **Consegna:** confronta H = 20, 100 e 200, regolando nuovamente il centro dopo ogni modifica.

   **Risultato atteso:** bande rispettivamente di 40, 200 e 400 codici. Aumenta l'escursione necessaria per tornare allo stato precedente; non stai filtrando temporalmente il segnale.

4. **Consegna:** aggiungi all'esempio la stampa degli eventi con il contatore delle commutazioni. Esegui le stesse manovre lente attorno alla soglia con l'isteresi e poi con un solo confronto al centro.

   **Risultato atteso:** sulla scheda reale, più commutazioni con la soglia singola. In Wokwi il segnale ideale può dare lo stesso numero nei due casi: documentalo.

5. **Consegna:** sostituisci centro e semibanda con limiti indipendenti in percentuale: accensione a 75 % o più, spegnimento a 70 % o meno.

   **Risultato atteso:** con la percentuale troncata della guida 02 il LED si accende da 3072 codici e si spegne a 2907 o meno: una banda di circa 165 codici, non centrata sul 72,5 %. La regolazione di P2 non serve più.

6. **Consegna:** aggiungi un tempo di permanenza di 5 campioni (circa 100 ms) e prova un impulso rapido della manopola oltre il limite alto.

   **Risultato atteso:** un superamento più breve di circa 100 ms non accende il LED; un superamento mantenuto sì. Misura il ritardo introdotto.

## Soluzioni dell'autovalutazione

1. **B.** Nella banda la decisione dipende dalla memoria dello stato.
2. **C.** La semibanda si estende da entrambi i lati del centro.
3. **A.** Gli estremi restano raggiungibili con i campioni della scala comune.
4. **C.** Serve `2H > 60`, quindi H > 30; nella pratica si aggiunge un margine.
5. **B.** 20,0 °C è dentro la banda: lo stato precedente (acceso) si mantiene.
6. **B.** Le due tecniche agiscono su grandezze diverse e possono essere combinate.

## Riferimenti

- [Trigger di Schmitt (Wikipedia)](https://it.wikipedia.org/wiki/Trigger_di_Schmitt).
- [Arduino-ESP32: ADC](https://docs.espressif.com/projects/arduino-esp32/en/latest/api/adc.html) e [MicroPython ESP32: ADC](https://docs.micropython.org/en/latest/esp32/quickref.html#adc-analog-to-digital-conversion).

## Navigazione del corso

- [📑 Indice generale](../README.md)
- [📂 Indice dell'esercitazione](README.md)
- [⬅️ Guida precedente](03-Campionamento-rumore-e-media.md)
- [➡️ Guida successiva: uscite analogiche, PWM e DAC](../06-Output-analogici-e-DAC/01-Uscite-analogiche-PWM-e-DAC.md)
