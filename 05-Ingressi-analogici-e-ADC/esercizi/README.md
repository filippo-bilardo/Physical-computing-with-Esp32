# 05 · Esercizi · Ingressi analogici e ADC

Esercitazioni guidate di laboratorio. Ogni esercitazione indica fase per fase che cosa fare, contiene schemi e figure e include tabelle da compilare, una consegna e una griglia di valutazione. I programmi sono forniti in C++ e in MicroPython, con il circuito Wokwi corrispondente.

| Esercitazione | Argomenti | Guide di riferimento | Hardware |
| --- | --- | --- | --- |
| [01 · Caratterizzare l'ADC dell'ESP32](01-Esercitazione-guidata-ADC/README.md) | partitore, rumore, curva codice–tensione, saturazione, lettura calibrata in mV | 01, 02, 03 | potenziometro, multimetro |
| [02 · Indicatore di livello a tre LED](02-Esercitazione-guidata-barra-di-LED/README.md) | zone del codice ADC, array di LED, sfarfallio ai bordi, isteresi su più soglie | 01, 02, 04 | potenziometro, 3 LED |
| [03 · Velocità di lampeggio regolata dal potenziometro](03-Esercitazione-guidata-lampeggio-variabile/README.md) | mappatura codice–tempo, `delay()` contro `millis()`, frequenza percepita, introduzione al PWM | 01, 02 | potenziometro, 1 LED |

L'ordine consigliato è 01 → 02 → 03; le esercitazioni 02 e 03 si possono svolgere anche senza multimetro.

| 01 | 02 | 03 |
| --- | --- | --- |
| ![Fasi dell'esercitazione 01](01-Esercitazione-guidata-ADC/img/fasi-esercitazione.svg) | ![Collegamento dell'esercitazione 02](02-Esercitazione-guidata-barra-di-LED/img/collegamento-tre-led.svg) | ![Mappatura dell'esercitazione 03](03-Esercitazione-guidata-lampeggio-variabile/img/mappatura-codice-velocita.svg) |

## Navigazione del corso

- [📑 Indice generale](../../README.md)
- [📂 Indice dell'esercitazione 05](../README.md)
