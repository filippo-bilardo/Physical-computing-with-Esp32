from machine import ADC, Pin
from time import sleep_ms, ticks_ms, ticks_diff

# Esercitazione guidata: il potenziometro accende uno, due o tre LED.
LED_PINS = (18, 19, 21)            # Livello 1, 2 e 3.
THRESHOLDS = (1024, 2048, 3072)
USE_HYSTERESIS = True              # False: confronto con soglie semplici.
H = 50                             # Semibanda: usare valori da 1 a 511.
SAMPLE_MS = 20

adc = ADC(Pin(34), atten=ADC.ATTN_11DB)
adc.width(ADC.WIDTH_12BIT)  # Metodo di compatibilita' specifico ESP32.
leds = [Pin(p, Pin.OUT, value=0) for p in LED_PINS]
level = 0              # Numero di LED accesi, da 0 a 3.
previous_level = -1    # Forza la stampa del primo livello.


def level_without_hysteresis(code):
    result = 0
    while result < len(THRESHOLDS) and code >= THRESHOLDS[result]:
        result += 1
    return result


def level_with_hysteresis(current, code):
    # Sale o scende anche di piu' livelli in una sola lettura.
    while current < len(THRESHOLDS) and code >= THRESHOLDS[current] + H:
        current += 1
    while current > 0 and code <= THRESHOLDS[current - 1] - H:
        current -= 1
    return current


def show_level(n):
    for i, led in enumerate(leds):
        led.value(1 if i < n else 0)


print('codice,livello')
last_sample = ticks_ms()

while True:
    now = ticks_ms()
    if ticks_diff(now, last_sample) >= SAMPLE_MS:
        last_sample = now
        raw = adc.read_u16() // 16  # Scala comune 0..4095.
        if USE_HYSTERESIS:
            level = level_with_hysteresis(level, raw)
        else:
            level = level_without_hysteresis(raw)
        show_level(level)

        if level != previous_level:  # Stampa solo i cambi di livello.
            print(raw, level, sep=',')
            previous_level = level
    sleep_ms(1)
