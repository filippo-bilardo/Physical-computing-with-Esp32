from machine import ADC, Pin
from time import sleep_ms, ticks_ms, ticks_diff

# Allarme con soglia regolabile e isteresi.
H = 100             # Semibanda di isteresi, in codici (1..2047).
SAMPLE_MS = 20
REPORT_MS = 500

signal_adc = ADC(Pin(34), atten=ADC.ATTN_11DB)   # P1: segnale.
setting_adc = ADC(Pin(35), atten=ADC.ATTN_11DB)  # P2: regolazione della soglia.
led = Pin(18, Pin.OUT, value=0)                  # LED di allarme.
alarm_on = False
signal_code = 0
threshold = 0
print('segnale,soglia,bassa,alta,allarme')
last_sample = ticks_ms()
last_report = last_sample

while True:
    now = ticks_ms()
    if ticks_diff(now, last_sample) >= SAMPLE_MS:
        last_sample = now
        signal_code = signal_adc.read_u16() >> 4
        setting = setting_adc.read_u16() >> 4
        # Centro fra H e 4095 - H: i due limiti restano sempre nella scala.
        threshold = H + setting * (4095 - 2 * H) // 4095
        if not alarm_on and signal_code >= threshold + H:
            alarm_on = True
        elif alarm_on and signal_code <= threshold - H:
            alarm_on = False
        led.value(1 if alarm_on else 0)
    if ticks_diff(now, last_report) >= REPORT_MS:
        last_report = now
        print(signal_code, threshold, threshold - H, threshold + H,
              1 if alarm_on else 0, sep=',')
    sleep_ms(1)
