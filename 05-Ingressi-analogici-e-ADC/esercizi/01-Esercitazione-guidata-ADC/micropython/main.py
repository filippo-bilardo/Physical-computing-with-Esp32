from machine import ADC, Pin
from time import sleep_ms, ticks_ms, ticks_diff

# Esercitazione guidata ADC: statistica di blocco, tensione calibrata e barra.
SAMPLES = 16        # Campioni per blocco.
SAMPLE_MS = 10      # Un campione ogni 10 ms nominali.
FULL_SCALE = 4095   # Codice massimo della scala comune a 12 bit.
BAR_WIDTH = 20      # Caratteri della barra.

adc = ADC(Pin(34), atten=ADC.ATTN_11DB)
adc.width(ADC.WIDTH_12BIT)  # Metodo di compatibilita' specifico ESP32.


def millivolts():
    # Conversione aggiuntiva e separata; -1 se il firmware non offre read_uv().
    try:
        return adc.read_uv() // 1000
    except AttributeError:
        return -1


def bar(code):
    filled = code * BAR_WIDTH // FULL_SCALE
    return '[' + '#' * filled + '.' * (BAR_WIDTH - filled) + ']'


total = 0
count = 0
print('media,minimo,massimo,escursione,percentuale,mV,barra')
last_sample = ticks_ms()

while True:
    now = ticks_ms()
    if ticks_diff(now, last_sample) >= SAMPLE_MS:
        last_sample = now
        raw = adc.read_u16() // 16  # Scala comune 0..4095.
        if count == 0:
            minimum = raw
            maximum = raw
        if raw < minimum:
            minimum = raw
        if raw > maximum:
            maximum = raw
        total += raw
        count += 1

        if count == SAMPLES:
            average = total // SAMPLES
            spread = maximum - minimum
            percent = average * 100 // FULL_SCALE
            print(average, minimum, maximum, spread, percent, millivolts(),
                  bar(average), sep=',')
            total = 0
            count = 0  # Il blocco successivo riparte da zero campioni.
    sleep_ms(1)
