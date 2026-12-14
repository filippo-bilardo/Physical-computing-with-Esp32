from machine import ADC, Pin
from time import sleep_ms, ticks_ms, ticks_diff

# Voltmetro didattico: media di 16 campioni e taratura a due punti.
SAMPLE_MS = 10
SAMPLES = 16
# Punti di taratura: sostituisci con le TUE misure (codice medio, mV del multimetro).
C1, MV1 = 560, 500
C2, MV2 = 2420, 2000

pot = ADC(Pin(34), atten=ADC.ATTN_11DB)


def div_trunc(a, b):
    # Divisione intera troncata verso zero, come in C++.
    q = abs(a) // abs(b)
    return q if (a >= 0) == (b > 0) else -q


def calibrated_mv(code):
    return MV1 + div_trunc((code - C1) * (MV2 - MV1), C2 - C1)


def platform_mv():
    try:
        return pot.read_uv() // 1000
    except AttributeError:
        return -1


total = 0
count = 0
print('codice_medio,mV_taratura,mV_piattaforma,zona')
last_sample = ticks_ms()

while True:
    now = ticks_ms()
    if ticks_diff(now, last_sample) >= SAMPLE_MS:
        last_sample = now
        total += pot.read_u16() >> 4
        count += 1
        if count == SAMPLES:
            average = total // SAMPLES
            total = 0
            count = 0
            # La retta e' verificata solo fra i due punti di taratura.
            zone = 'tarata' if C1 <= average <= C2 else 'fuori'
            print(average, calibrated_mv(average), platform_mv(), zone, sep=',')
    sleep_ms(1)
