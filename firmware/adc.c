/* adc.c — see adc.h for design notes */
#include "adc.h"
#include <avr/interrupt.h>

/* Double buffer: one is being filled by the ISR while the main loop
 * processes the other.  256 bytes total — fits easily.
 */
static volatile uint8_t  buf[2][FRAME_SIZE];
static volatile uint8_t  fill_idx = 0;          /* which buffer the ISR fills */
static volatile uint16_t sample_idx = 0;
static volatile uint8_t  ready_mask = 0;        /* bit n set => buf[n] ready  */

void adc_init(void)
{
    /* PA1 as input.  (ATmega32A has no DIDR0 register; the ADC channel
     * input buffer is not separately disable-able like on newer AVRs.)
     */
    DDRA  &= ~(1 << PA1);

    /* ADMUX: AVcc reference, left-adjust (so reading ADCH gives 8 bits),
     * channel = MIC_ADC_CHANNEL.
     */
    ADMUX = (1 << REFS0) | (1 << ADLAR) | (MIC_ADC_CHANNEL & 0x07);

    /* ADCSRA: enable ADC, enable conversion-complete interrupt,
     * prescaler /64 -> 11.0592M/64 = 172.8 kHz ADC clock,
     * 13 cycles per conversion -> ~75 µs (well under our 125 µs budget).
     */
    ADCSRA = (1 << ADEN) | (1 << ADIE)
           | (1 << ADPS2) | (1 << ADPS1);

    /* Timer1 in CTC mode, no prescaler, OCR1A = F_CPU/SAMPLE_RATE - 1
     * = 11059200/8000 - 1 = 1381  -> exact 8 kHz tick.
     */
    TCCR1A = 0;
    TCCR1B = (1 << WGM12) | (1 << CS10);
    OCR1A  = (uint16_t)(F_CPU / SAMPLE_RATE - 1UL);
    TIMSK |= (1 << OCIE1A);

    sei();
}

/* Timer1 compare match: kick off one ADC conversion. */
ISR(TIMER1_COMPA_vect)
{
    ADCSRA |= (1 << ADSC);
}

/* ADC done: store the sample and rotate buffers when full. */
ISR(ADC_vect)
{
    buf[fill_idx][sample_idx++] = ADCH;
    if (sample_idx >= FRAME_SIZE) {
        ready_mask |= (1 << fill_idx);
        fill_idx ^= 1;
        sample_idx = 0;
    }
}

const uint8_t *adc_get_frame(void)
{
    /* Wait for the buffer that is NOT currently being filled to be marked
     * ready.  This is a simple producer/consumer handshake.
     */
    uint8_t consume_idx;
    for (;;) {
        cli();
        consume_idx = fill_idx ^ 1;
        if (ready_mask & (1 << consume_idx)) {
            ready_mask &= ~(1 << consume_idx);
            sei();
            return (const uint8_t *)buf[consume_idx];
        }
        sei();
        /* spin */
    }
}
