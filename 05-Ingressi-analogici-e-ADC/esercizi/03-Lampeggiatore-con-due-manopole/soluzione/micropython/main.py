from machine import ADC, Pin
from time import sleep_ms, ticks_ms, ticks_diff

# P1 regola la frequenza (1..10 Hz), P2 il duty cycle (10..90 %).
SAMPLE_MS = 20
REPORT_MS = 500

freq_adc = ADC(Pin(34), atten=ADC.ATTN_11DB)
duty_adc = ADC(Pin(35), atten=ADC.ATTN_11DB)
led = Pin(18, Pin.OUT, value=0)
period_ms = 1000
on_ms = 500
frequency_dhz = 10      # Frequenza in decimi di hertz.
duty_percent = 50
led_on = False
print('frequenza_Hz,duty_%,acceso_ms,spento_ms')
last_sample = last_report = phase_start = ticks_ms()

while True:
    now = ticks_ms()
    if ticks_diff(now, last_sample) >= SAMPLE_MS:
        last_sample = now
        frequency_dhz = 10 + (freq_adc.read_u16() >> 4) * 90 // 4095  # 1,0..10,0 Hz
        duty_percent = 10 + (duty_adc.read_u16() >> 4) * 80 // 4095   # 10..90 %
        period_ms = 10000 // frequency_dhz                            # 1000 / f
        on_ms = period_ms * duty_percent // 100
    # Due fasi: acceso per on_ms, spento per il resto del periodo.
    phase_ms = on_ms if led_on else period_ms - on_ms
    if ticks_diff(now, phase_start) >= phase_ms:
        phase_start = now
        led_on = not led_on
        led.value(1 if led_on else 0)
    if ticks_diff(now, last_report) >= REPORT_MS:
        last_report = now
        print('%d.%d,%d,%d,%d' % (frequency_dhz // 10, frequency_dhz % 10,
                                  duty_percent, on_ms, period_ms - on_ms))
    sleep_ms(1)
