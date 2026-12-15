from machine import ADC, Pin
from time import sleep_ms

# Barra di quattro LED con modalita' "barra" o "punto" scelta dal pulsante.
THRESHOLDS = (819, 1638, 2457, 3276)
H = 40              # Isteresi su ogni soglia.
LOOP_MS = 20        # Un giro ogni 20 ms.

pot = ADC(Pin(34), atten=ADC.ATTN_11DB)
button = Pin(23, Pin.IN, Pin.PULL_UP)     # Pulsante verso GND.
leds = [Pin(p, Pin.OUT, value=0) for p in (18, 19, 21, 22)]
level = 0
dot_mode = False    # False = barra, True = punto.
stable_button = 1   # Livello accettato dopo il debounce.
last_reading = 1    # Lettura del giro precedente.


def show_level():
    for i, led in enumerate(leds):
        on = (i == level - 1) if dot_mode else (i < level)
        led.value(1 if on else 0)


def mode_name():
    return 'punto' if dot_mode else 'barra'


print('evento,codice,livello,modalita')

while True:
    # Pulsante: il nuovo livello vale solo se due letture consecutive,
    # a 20 ms di distanza, sono uguali (debounce). Premuto = 1 -> 0.
    reading = button.value()
    if reading == last_reading and reading != stable_button:
        stable_button = reading
        if stable_button == 0:
            dot_mode = not dot_mode
            show_level()
            print('modalita', '-', level, mode_name(), sep=',')
    last_reading = reading

    code = pot.read_u16() >> 4
    previous = level
    while level < len(leds) and code >= THRESHOLDS[level] + H:
        level += 1
    while level > 0 and code <= THRESHOLDS[level - 1] - H:
        level -= 1
    if level != previous:
        show_level()
        print('livello', code, level, mode_name(), sep=',')
    sleep_ms(LOOP_MS)
