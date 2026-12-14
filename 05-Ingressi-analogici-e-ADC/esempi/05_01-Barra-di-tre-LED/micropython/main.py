from machine import ADC, Pin
from time import sleep_ms, ticks_ms, ticks_diff

# Il potenziometro accende uno, due o tre LED.
THRESHOLDS = (1024, 2048, 3072)  # Ingresso nei livelli 1, 2, 3.
H = 40                           # Isteresi su ogni soglia (1..511).
SAMPLE_MS = 20

pot = ADC(Pin(34), atten=ADC.ATTN_11DB)
leds = [Pin(p, Pin.OUT, value=0) for p in (18, 19, 21)]  # Verde, giallo, rosso.
level = 0           # LED accesi, da 0 a 3.
printed_level = -1  # Forza la prima stampa.
print('codice,livello')
last_sample = ticks_ms()

while True:
    now = ticks_ms()
    if ticks_diff(now, last_sample) >= SAMPLE_MS:
        last_sample = now
        code = pot.read_u16() >> 4
        # while e non if: una rotazione rapida puo' superare piu' soglie.
        while level < len(leds) and code >= THRESHOLDS[level] + H:
            level += 1
        while level > 0 and code <= THRESHOLDS[level - 1] - H:
            level -= 1
        for i, led in enumerate(leds):
            led.value(1 if i < level else 0)
        if level != printed_level:  # Stampa solo i cambi di livello.
            print(code, level, sep=',')
            printed_level = level
    sleep_ms(1)
