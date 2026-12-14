from machine import ADC, Pin
from time import sleep_ms, ticks_ms, ticks_diff

# Allarme a tre stati: NORMALE, PREALLARME, ALLARME.
PRE_ON, PRE_OFF = 2500, 2400        # Isteresi del preallarme.
ALARM_ON, ALARM_OFF = 3500, 3400    # Isteresi dell'allarme.
CONFIRM_MS = 1000                   # Permanenza per confermare l'allarme.
BLINK_MS = 250                      # Lampeggio del rosso in preallarme.
SAMPLE_MS = 20
NORMAL, PRE_ALARM, ALARM = 'NORMALE', 'PREALLARME', 'ALLARME'

pot = ADC(Pin(34), atten=ADC.ATTN_11DB)   # Simula un sensore di livello.
green = Pin(19, Pin.OUT, value=0)
red = Pin(18, Pin.OUT, value=0)
state = NORMAL
above = False
above_since = 0     # Inizio della permanenza sopra ALARM_ON.
red_blink = False
print('tempo_ms,codice,stato')
last_sample = last_blink = ticks_ms()

while True:
    now = ticks_ms()
    if ticks_diff(now, last_sample) >= SAMPLE_MS:
        last_sample = now
        code = pot.read_u16() >> 4
        if code >= ALARM_ON:                  # Misura da quanto tempo e' alto.
            if not above:
                above = True
                above_since = now
        else:
            above = False
        previous = state
        if state == NORMAL:
            if code >= PRE_ON:
                state = PRE_ALARM
        elif state == PRE_ALARM:
            if above and ticks_diff(now, above_since) >= CONFIRM_MS:
                state = ALARM
            elif code <= PRE_OFF:
                state = NORMAL
        elif code <= ALARM_OFF:               # Stato ALARM.
            state = PRE_ALARM
        if state != previous:
            print(now, code, state, sep=',')
    if ticks_diff(now, last_blink) >= BLINK_MS:
        last_blink = now
        red_blink = not red_blink
    green.value(1 if state == NORMAL else 0)
    red.value(1 if state == ALARM or (state == PRE_ALARM and red_blink) else 0)
    sleep_ms(1)
