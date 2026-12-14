from machine import ADC, Pin
from time import sleep_ms, ticks_ms, ticks_diff

# La manopola regola la frequenza di lampeggio da 0,50 a 10,00 Hz.
F_MIN_CHZ = 50      # 0,50 Hz, in centesimi di hertz.
F_MAX_CHZ = 1000    # 10,00 Hz.
SAMPLE_MS = 20
REPORT_MS = 500

pot = ADC(Pin(34), atten=ADC.ATTN_11DB)
led = Pin(18, Pin.OUT, value=0)
code = 0
frequency_chz = F_MIN_CHZ
half_period_ms = 1000   # Tempo acceso e tempo spento.
led_on = False
print('codice,frequenza_Hz,semiperiodo_ms')
last_sample = last_toggle = last_report = ticks_ms()

while True:
    now = ticks_ms()
    if ticks_diff(now, last_sample) >= SAMPLE_MS:        # 1. Leggi la manopola.
        last_sample = now
        code = pot.read_u16() >> 4
        frequency_chz = F_MIN_CHZ + code * (F_MAX_CHZ - F_MIN_CHZ) // 4095
        half_period_ms = 50000 // frequency_chz          # 1000 ms / (2 f).
    if ticks_diff(now, last_toggle) >= half_period_ms:   # 2. Commuta il LED.
        last_toggle = now
        led_on = not led_on
        led.value(1 if led_on else 0)
    if ticks_diff(now, last_report) >= REPORT_MS:        # 3. Stampa il riepilogo.
        last_report = now
        print('%d,%d.%02d,%d' % (code, frequency_chz // 100, frequency_chz % 100,
                                 half_period_ms))
    sleep_ms(1)
