from machine import ADC, Pin
from time import sleep_ms, ticks_ms, ticks_diff

# Esercitazione guidata: il potenziometro regola la velocita' di lampeggio.
SAMPLE_MS = 20      # Lettura del potenziometro.
REPORT_MS = 500     # Riepilogo sulla console.
SLOW_MS = 1000      # Semiperiodo con manopola al minimo.
FAST_MS = 50        # Semiperiodo con manopola al massimo.

adc = ADC(Pin(34), atten=ADC.ATTN_11DB)
adc.width(ADC.WIDTH_12BIT)  # Metodo di compatibilita' specifico ESP32.
led = Pin(18, Pin.OUT, value=0)


def half_period_from_code(code):
    # Codice 0 -> SLOW_MS, codice 4095 -> FAST_MS, con andamento lineare.
    return SLOW_MS - code * (SLOW_MS - FAST_MS) // 4095


half_period = SLOW_MS  # Tempo acceso (e tempo spento) in ms.
raw = 0
led_on = False
print('codice,semiperiodo_ms,lampeggi_al_minuto')
last_sample = last_toggle = last_report = ticks_ms()

while True:
    now = ticks_ms()

    if ticks_diff(now, last_sample) >= SAMPLE_MS:      # 1. Leggi la manopola.
        last_sample = now
        raw = adc.read_u16() // 16  # Scala comune 0..4095.
        half_period = half_period_from_code(raw)

    if ticks_diff(now, last_toggle) >= half_period:    # 2. Commuta il LED.
        last_toggle = now
        led_on = not led_on
        led.value(1 if led_on else 0)

    if ticks_diff(now, last_report) >= REPORT_MS:      # 3. Stampa il riepilogo.
        last_report = now
        print(raw, half_period, 60000 // (2 * half_period), sep=',')
    sleep_ms(1)
