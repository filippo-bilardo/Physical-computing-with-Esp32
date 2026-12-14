from machine import ADC, Pin
from time import sleep_ms, ticks_ms, ticks_diff

# Lettura del potenziometro: un codice ADC ogni 200 ms.
SAMPLE_MS = 200
pot = ADC(Pin(34), atten=ADC.ATTN_11DB)  # GPIO 34, canale dell'ADC1.
print('codice')
last_sample = ticks_ms()

while True:
    now = ticks_ms()
    if ticks_diff(now, last_sample) >= SAMPLE_MS:
        last_sample = now
        code = pot.read_u16() >> 4  # Da 0..65535 a 0..4095.
        print(code)
    sleep_ms(1)
