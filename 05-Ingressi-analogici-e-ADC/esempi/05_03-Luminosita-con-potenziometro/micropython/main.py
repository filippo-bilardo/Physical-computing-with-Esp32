from machine import ADC, Pin, PWM
from time import sleep_ms

# La manopola regola la luminosità del LED con il PWM.
PWM_FREQ_HZ = 5000   # 5 kHz: nessuno sfarfallio visibile.
DUTY_MAX = 255       # Stessa scala a 8 bit della versione C++.
SAMPLE_MS = 100

pot = ADC(Pin(34), atten=ADC.ATTN_11DB)          # GPIO 34, canale dell'ADC1.
led = PWM(Pin(18), freq=PWM_FREQ_HZ, duty_u16=0)  # GPIO 18, uscita PWM.
print('codice,duty,percentuale')

while True:
    code = pot.read_u16() >> 4            # Da 0..65535 a 0..4095.
    duty = code * DUTY_MAX // 4095        # Da 0..4095 a 0..255.
    led.duty_u16(duty * 257)              # 255 × 257 = 65535, il massimo.
    print('%d,%d,%d' % (code, duty, duty * 100 // DUTY_MAX))
    sleep_ms(SAMPLE_MS)                   # Il PWM continua anche durante l'attesa.
