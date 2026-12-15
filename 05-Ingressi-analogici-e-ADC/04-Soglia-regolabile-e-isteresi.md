# Soglia regolabile e isteresi

> La guida trasforma una misura in una decisione sì/no. Mostra perché una soglia sola fa sfarfallare l’uscita in presenza di rumore e come lo risolve l’isteresi con due limiti e una memoria. Aggiunge una soglia regolabile con un secondo potenziometro e un tempo di conferma contro i picchi brevi.

## Obiettivi e prerequisiti

**Prerequisiti:** guide [01](01-Potenziometro-e-ADC.md)–[03](03-Campionamento-rumore-e-filtri.md); macchine a stati del capitolo 04.

Al termine di questa guida saprai:

- trasformare una grandezza analogica in una decisione sì/no con una soglia;
- spiegare perché una soglia sola fa "sfarfallare" l'uscita in presenza di rumore;
- realizzare l'isteresi con due limiti e una variabile di stato;
- rendere la soglia regolabile con un secondo potenziometro senza uscire dalla scala;
- aggiungere un tempo di conferma, per ignorare i picchi brevi.

## Teoria e collegamento con l'architettura

### Dalla misura alla decisione

Molti dispositivi trasformano una misura in un comando acceso/spento: il termostato accende la caldaia sotto i 20 °C, il crepuscolare accende la luce quando fa buio, una pompa si ferma quando il serbatoio è pieno. La regola più semplice è una **soglia**:

```cpp
alarmOn = (code >= threshold);
```

Funziona finché il segnale è lontano dalla soglia. Quando ci passa vicino, però, il rumore lo spinge sopra e sotto molte volte di seguito: l'uscita **sfarfalla**, cioè si accende e si spegne rapidamente. Un LED tremola, un relè vibra, un motore parte e si ferma, e i contatti si consumano.

![Segnale rumoroso vicino alla soglia: con una soglia sola l'uscita cambia 15 volte, con l'isteresi una](img/05-04-sfarfallio-e-isteresi.svg)

*Figura 1 – lo stesso segnale rumoroso confrontato con una soglia e con l'isteresi (dati simulati).*

Nella simulazione della figura il segnale sale lentamente da 1900 a 2200 con un rumore di ±70 codici. Con la sola soglia a 2048 l'uscita cambia 15 volte; con l'isteresi una volta sola.

### Isteresi: due limiti e una memoria

L'**isteresi** usa due limiti al posto di uno:

- si **accende** quando il segnale raggiunge il limite **alto**, `soglia + H`;
- si **spegne** quando il segnale scende al limite **basso**, `soglia − H`;
- **in mezzo non cambia nulla:** l'uscita ricorda lo stato precedente.

```cpp
if (!alarmOn && code >= threshold + H) {
  alarmOn = true;
} else if (alarmOn && code <= threshold - H) {
  alarmOn = false;
}
```

La variabile `alarmOn` è la **memoria** del sistema: è una macchina a due stati, come quelle del capitolo 04.

![Ciclo di isteresi: salendo si accende a soglia + H, scendendo si spegne a soglia − H](img/05-04-ciclo-di-isteresi.svg)

*Figura 2 – il ciclo di isteresi: il percorso in salita e quello in discesa sono diversi.*

```mermaid
stateDiagram-v2
    [*] --> Spento
    Spento --> Acceso: codice ≥ soglia + H
    Acceso --> Spento: codice ≤ soglia − H
```

Lo stesso principio esiste in elettronica, nel **trigger di Schmitt**: un comparatore con due soglie usato, per esempio, per ripulire i fronti di un segnale digitale lento o disturbato.

### Scegliere H

La semibanda H va scelta guardando il rumore:

- **H troppo piccolo:** la banda `2H` è più stretta delle oscillazioni e lo sfarfallio torna.
- **H troppo grande:** il sistema diventa poco sensibile e bisogna girare molto la manopola per farlo commutare.

**Regola pratica:** la banda `2H` deve essere più ampia dell'escursione picco-picco del rumore, con un margine. Se a manopola ferma il codice oscilla fra 2010 e 2090 (escursione 80), H = 60–100 è una buona scelta. Puoi misurare il rumore come nell'esercizio 4 della [guida 03](03-Campionamento-rumore-e-filtri.md).

Filtro e isteresi collaborano: il filtro riduce il rumore, quindi permette un H più piccolo e un sistema più sensibile.

### Soglia regolabile con un secondo potenziometro

Nei dispositivi reali la soglia si imposta con una manopola, come la sensibilità di un crepuscolare. Con un secondo potenziometro P2 su GPIO 35 il programma legge due grandezze: il **segnale** da P1 e la **regolazione** da P2.

![Due potenziometri su D34 e D35 e un LED di allarme su D18](img/05-04-collegamento-due-potenziometri.svg)

*Figura 3 – P1 su D34 è il segnale, P2 su D35 regola la soglia, il LED su D18 segnala l'allarme.*

L'idea più semplice, `threshold = setting`, ha un difetto. Con P2 al massimo la soglia vale 4095 e il limite alto `4095 + H` non è raggiungibile: l'allarme non scatterebbe mai. Con P2 al minimo il limite basso diventa negativo e l'allarme non si spegnerebbe più.

La soluzione è comprimere la regolazione nell'intervallo da H a 4095 − H:

```cpp
threshold = H + (long)setting * (4095 - 2 * H) / 4095;
```

![Soglia, limite alto e limite basso in funzione di P2: restano sempre fra 0 e 4095](img/05-04-soglia-regolabile.svg)

*Figura 4 – con la formula compressa entrambi i limiti restano dentro la scala dell'ADC.*

Verifica agli estremi, con H = 100:

| P2 | soglia | limite basso | limite alto |
| --- | --- | --- | --- |
| 0 | 100 | 0 | 200 |
| 2048 | 2047 | 1947 | 2147 |
| 4095 | 3995 | 3895 | 4095 |

### Tempo di conferma

L'isteresi elimina lo sfarfallio dovuto al rumore piccolo. Non basta contro un **picco** isolato, per esempio un disturbo che porta il segnale oltre il limite per un solo campione. In questi casi si chiede che la condizione duri un tempo minimo, come nel debounce del capitolo 03:

```cpp
if (code >= ALARM_ON) {
  if (!above) {             // la condizione inizia ora
    above = true;
    aboveSince = now;
  }
} else {
  above = false;            // la condizione si interrompe: si ricomincia
}
bool confirmed = above && (now - aboveSince >= CONFIRM_MS);
```

Questa tecnica, con tre stati, è il cuore dell'[esercizio 04](esercizi/04-Allarme-a-tre-stati/README.md).

## Esempi commentati

L'[esempio 04_01](esempi/04_01-Soglia-con-isteresi/README.md) campiona i due potenziometri ogni 20 ms, aggiorna il LED e, ogni 25 campioni (500 ms), stampa:

```text
segnale,soglia,bassa,alta,allarme
2200,2047,1947,2147,1
```

Un contatore di campioni separa **calcolo** e **stampa**: il LED si aggiorna a ogni giro, mentre il monitor seriale riceve una riga ogni 25 giri e resta leggibile. Le colonne `bassa` e `alta` rendono visibile la banda: puoi verificare a colpo d'occhio se il segnale è dentro o fuori.

In MicroPython la struttura è identica:

```python
threshold = H + setting * (4095 - 2 * H) // 4095
if not alarm_on and signal_code >= threshold + H:
    alarm_on = True
elif alarm_on and signal_code <= threshold - H:
    alarm_on = False
led.value(1 if alarm_on else 0)
```

In Wokwi puoi riprodurre lo sfarfallio: imposta `H = 1` e porta P1 vicino alla soglia. Il simulatore non ha rumore, quindi il LED cambierà solo quando sposti la manopola di poco avanti e indietro; sulla scheda reale, con `H = 1`, il tremolio si vede anche a manopola ferma.

## Buone pratiche e debug

- **Stampa i limiti, non solo la soglia:** è il modo più rapido per capire perché il LED non cambia.
- **Verifica gli estremi:** porta P2 al minimo e al massimo e controlla che l'allarme si possa ancora accendere e spegnere.
- **Una sola assegnazione dello stato per campione:** usa `if ... else if` in modo che nello stesso campione non si accenda e si spenga.
- **Il LED non si spegne mai?** Il limite basso è sotto lo 0 o il segnale non scende abbastanza: controlla H e la formula della soglia.
- **Il LED tremola ancora?** H è più piccolo del rumore: aumentalo o filtra il segnale.
- **Unità coerenti:** segnale, soglia e H devono essere tutti codici, oppure tutti millivolt. Non mescolarli.

## Autovalutazione

1. **Perché una soglia sola fa sfarfallare l'uscita?**

   - A. Perché l'ADC è troppo lento.
   - B. Perché, vicino alla soglia, il rumore porta il segnale sopra e sotto molte volte.
   - C. Perché il LED non regge le commutazioni.
   - D. Perché la soglia cambia da sola.

2. **Soglia 2048, H = 100, allarme spento. Il segnale vale 2120. Che cosa succede?**

   - A. L'allarme si accende.
   - B. L'allarme resta spento.
   - C. L'allarme lampeggia.
   - D. Dipende dal campione precedente.

3. **Stessa soglia, allarme acceso, il segnale scende a 1990. Che cosa succede?**

   - A. L'allarme si spegne.
   - B. L'allarme resta acceso.
   - C. L'allarme si spegne e si riaccende.
   - D. Il programma segnala un errore.

4. **Perché la formula della soglia regolabile usa `4095 - 2 * H`?**

   - A. Per rendere la soglia più precisa.
   - B. Perché entrambi i limiti, alto e basso, restino fra 0 e 4095.
   - C. Per compensare la non linearità dell'ADC.
   - D. Per raddoppiare la sensibilità.

5. **A manopola ferma il codice oscilla fra 1980 e 2040. Quale H è più adatto?**

   - A. 5.
   - B. 20.
   - C. 50.
   - D. 1000.

6. **A che cosa serve il tempo di conferma?**

   - A. A rallentare il campionamento.
   - B. A ignorare un superamento che dura meno del tempo minimo.
   - C. A sostituire l'isteresi.
   - D. A calibrare l'ADC.

7. **Con H = 100 e P2 al massimo (4095), quanto valgono la soglia e il limite alto della formula compressa?**

   - A. Soglia 4095, limite alto 4195.
   - B. Soglia 3895, limite alto 3995.
   - C. Soglia 3995, limite alto 4095.
   - D. Soglia 4095, limite alto 4095.

8. **Quale circuito elettronico applica lo stesso principio dell'isteresi?**

   - A. Il partitore di tensione.
   - B. Il trigger di Schmitt.
   - C. La resistenza di pull-up.
   - D. Il DAC interno dell'ADC.

9. **Il tempo di conferma è di 500 ms. Il segnale supera il limite per 100 ms e poi torna sotto. Che cosa succede?**

   - A. L'allarme scatta subito.
   - B. L'allarme scatta dopo 500 ms.
   - C. L'allarme scatta dopo 400 ms.
   - D. L'allarme non scatta: la condizione si interrompe e il conteggio ricomincia da capo.

10. **Segnale e soglia sono in codici ADC, ma H = 100 è stato pensato in millivolt. Qual è il problema?**

    - A. Le unità non sono coerenti: 100 mV corrispondono a circa 124 codici, quindi la banda non è quella voluta.
    - B. Nessuno: codici e millivolt sono equivalenti.
    - C. H deve essere sempre negativo.
    - D. L'isteresi funziona solo con i millivolt.

## Esercizi pratici

1. **Senza isteresi.** Imposta `H = 1` e, sulla scheda reale, porta il segnale vicino alla soglia. Descrivi il comportamento del LED. Poi trova il valore minimo di H che elimina il tremolio.
2. **Allarme inverso.** Modifica l'esempio perché l'allarme si accenda quando il segnale scende sotto la soglia, come una spia di "livello basso". Scrivi le due nuove condizioni.
3. **Stampa degli eventi.** Fai in modo che il programma stampi una riga solo quando l'allarme cambia stato, con il tempo in millisecondi e il codice del segnale.
4. **Conferma.** Aggiungi all'esempio un tempo di conferma di 500 ms per l'accensione. Verifica in Wokwi che un passaggio rapido della manopola oltre il limite non accenda il LED.

## Soluzioni dell'autovalutazione

1. **B.** Il problema non è il LED né l'ADC, ma il rumore attorno al punto di commutazione.
2. **B.** Per accendersi serve raggiungere 2148; 2120 è dentro la banda e lo stato non cambia.
3. **B.** Per spegnersi serve scendere a 1948; 1990 è ancora dentro la banda.
4. **B.** La soglia resta fra H e 4095 − H, quindi `soglia ± H` non esce mai dalla scala.
5. **C.** L'escursione è 60; con H = 50 la banda è di 100 codici, più ampia del rumore. 5 e 20 sono troppo piccoli, 1000 rende il sistema insensibile.
6. **B.** Il tempo di conferma filtra i picchi brevi; l'isteresi resta necessaria per il rumore attorno alla soglia.
7. **C.** 100 + 4095 · 3895 / 4095 = 3995; il limite alto, 3995 + 100 = 4095, resta raggiungibile.
8. **B.** Il trigger di Schmitt è un comparatore con due soglie, usato per ripulire fronti lenti o disturbati.
9. **D.** La condizione deve durare senza interruzioni per 500 ms; quando si interrompe, `above` torna `false`.
10. **A.** 100 mV · 4095 / 3300 ≈ 124 codici: segnale, soglia e H vanno espressi nella stessa unità.

## Riferimenti

- [Trigger di Schmitt, voce di Wikipedia](https://it.wikipedia.org/wiki/Trigger_di_Schmitt)
- [Isteresi, voce di Wikipedia](https://it.wikipedia.org/wiki/Isteresi)
- [Arduino-ESP32, API ADC](https://docs.espressif.com/projects/arduino-esp32/en/latest/api/adc.html)

## Navigazione del corso

- [📑 Indice generale](../README.md)
- [📂 Indice dell'esercitazione](README.md)
- [⬅️ Guida precedente](03-Campionamento-rumore-e-filtri.md)
- [➡️ Guida successiva](05-Dal-potenziometro-alle-uscite.md)
