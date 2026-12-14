from machine import ADC, Pin
from time import sleep_ms, ticks_ms, ticks_diff

# Lo stesso campione espresso come codice, percentuale e tensione.
REPORT_MS = 500
pot = ADC(Pin(34), atten=ADC.ATTN_11DB)


def calibrated_mv():
    # Seconda conversione; -1 se il firmware non offre read_uv().
    try:
        return pot.read_uv() // 1000
    except AttributeError:
        return -1


print('codice,percentuale,mV_ideali,mV_calibrati')
last_report = ticks_ms()

while True:
    now = ticks_ms()
    if ticks_diff(now, last_report) >= REPORT_MS:
        last_report = now
        code = pot.read_u16() >> 4
        percent = code * 100 // 4095    # Percentuale della scala.
        ideal_mv = code * 3300 // 4095  # Ipotesi: 4095 = 3300 mV.
        print(code, percent, ideal_mv, calibrated_mv(), sep=',')
    sleep_ms(1)
