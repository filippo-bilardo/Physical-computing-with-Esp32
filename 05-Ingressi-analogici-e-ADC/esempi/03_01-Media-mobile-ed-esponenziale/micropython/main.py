from machine import ADC, Pin
from time import sleep_ms, ticks_ms, ticks_diff

# Media mobile e filtro esponenziale applicati agli stessi campioni.
SAMPLE_MS = 20
N = 8               # Campioni della media mobile.
SHIFT = 3           # Filtro esponenziale con alfa = 1/8.
TEST_NOISE = False  # True: aggiunge rumore di prova (utile in Wokwi).
NOISE = 40          # Ampiezza massima del rumore di prova.

pot = ADC(Pin(34), atten=ADC.ATTN_11DB)
window = [0] * N    # Ultimi N campioni (buffer circolare).
slot = 0            # Posizione del campione piu' vecchio.
total = 0           # Somma dei campioni nel buffer.
acc = 0             # Filtro esponenziale moltiplicato per 8.
started = False
seed = 12345


def test_noise():
    global seed
    seed = (seed * 1103515245 + 12345) & 0xFFFFFFFF  # Pseudocasuale semplice.
    return (seed >> 16) % (2 * NOISE + 1) - NOISE


last_sample = ticks_ms()

while True:
    now = ticks_ms()
    if ticks_diff(now, last_sample) >= SAMPLE_MS:
        last_sample = now
        raw = pot.read_u16() >> 4
        if TEST_NOISE:
            raw = max(0, min(4095, raw + test_noise()))
        if not started:          # Il primo campione riempie i filtri.
            window = [raw] * N
            total = raw * N
            acc = raw << SHIFT
            started = True
        total += raw - window[slot]  # Entra il nuovo, esce il piu' vecchio.
        window[slot] = raw
        slot = (slot + 1) % N
        acc += raw - (acc >> SHIFT)  # y = y + (x - y) / 8, con soli interi.
        print('grezzo:%d,media_mobile:%d,esponenziale:%d'
              % (raw, total // N, acc >> SHIFT))
    sleep_ms(1)
