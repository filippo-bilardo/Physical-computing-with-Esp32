from machine import ADC, Pin
from time import sleep_ms

# Lettura del potenziometro: un codice ADC ogni 200 ms.
SAMPLE_MS = 200
pot = ADC(Pin(34), atten=ADC.ATTN_11DB)  # GPIO 34, canale dell'ADC1.
print('codice')

while True:
    code = pot.read_u16() >> 4  # Da 0..65535 a 0..4095.
    print(code)
    sleep_ms(SAMPLE_MS)         # Attende il campione successivo.
