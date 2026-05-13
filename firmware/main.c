/* main.c — Isolated-word speech recognition on ATmega32A
 *
 * Two operating modes selected by SW1 (PD7) at boot:
 *   RECOGNISE (released): VAD-triggered capture -> classify -> LED + LCD + UART
 *   DUMP (held):          VAD-triggered capture -> per-frame CSV over UART
 */
#include "config.h"
#include "adc.h"
#include "lcd.h"
#include "uart.h"
#include "features.h"
#include "classifier.h"

#include <avr/io.h>
#include <avr/pgmspace.h>
#include <util/delay.h>
#include <string.h>

static const char *const word_names[NUM_WORDS] = {
    "ON", "OFF", "START", "STOP", "LEFT", "RIGHT", "UP", "DOWN"
};

static const struct { uint8_t port; uint8_t bit; } led_pins[NUM_WORDS] = {
    {'B', 0}, {'B', 1}, {'B', 2}, {'B', 3},
    {'A', 2}, {'A', 3}, {'A', 4}, {'A', 5},
};

/* ---------- LED control with polarity awareness ---------- */
#if LED_ACTIVE_LOW
    /* Pin LOW lights the LED; HIGH turns it off */
    #define LEDS_OFF_A()        (PORTA |=  LED_MASK_A)
    #define LEDS_OFF_B()        (PORTB |=  LED_MASK_B)
    #define LED_ON_A(b)         (PORTA &= ~(1 << (b)))
    #define LED_ON_B(b)         (PORTB &= ~(1 << (b)))
#else
    /* Pin HIGH lights the LED; LOW turns it off */
    #define LEDS_OFF_A()        (PORTA &= ~LED_MASK_A)
    #define LEDS_OFF_B()        (PORTB &= ~LED_MASK_B)
    #define LED_ON_A(b)         (PORTA |=  (1 << (b)))
    #define LED_ON_B(b)         (PORTB |=  (1 << (b)))
#endif

static void leds_init(void)
{
    DDRA |= LED_MASK_A;
    DDRB |= LED_MASK_B;
    LEDS_OFF_A();
    LEDS_OFF_B();
}

static void leds_clear(void)
{
    LEDS_OFF_A();
    LEDS_OFF_B();
}

static void led_set(uint8_t word_idx)
{
    leds_clear();
    if (word_idx >= NUM_WORDS) return;
    if (led_pins[word_idx].port == 'A') LED_ON_A(led_pins[word_idx].bit);
    else                                 LED_ON_B(led_pins[word_idx].bit);
}

static void buttons_init(void)
{
    DDRD  &= ~((1 << BTN_BIT) | (1 << PD7));
    PORTD |=  (1 << BTN_BIT) | (1 << PD7);
}

static uint8_t capture_utterance(FrameFeat *frames)
{
    for (;;) {
        const uint8_t *raw = adc_get_frame();
        FrameFeat ff;
        features_per_frame(raw, &ff);
        if (ff.energy >= VAD_THRESHOLD) {
            frames[0] = ff;
            break;
        }
        if (!(PIND & (1 << BTN_BIT))) {
            _delay_ms(20);
            const uint8_t *r2 = adc_get_frame();
            features_per_frame(r2, &frames[0]);
            break;
        }
    }

    uint8_t n = 1;
    uint8_t silence_run = 0;
    while (n < MAX_FRAMES) {
        const uint8_t *raw = adc_get_frame();
        features_per_frame(raw, &frames[n]);
        if (frames[n].energy < VAD_THRESHOLD) {
            if (++silence_run >= VAD_HANGOVER) { ++n; break; }
        } else {
            silence_run = 0;
        }
        ++n;
    }
    return n;
}

static void dump_frames_csv(const FrameFeat *frames, uint8_t n)
{
    uart_puts("---\n");
    for (uint8_t i = 0; i < n; ++i) {
        uart_put_u8(i);                uart_putc(',');
        uart_put_u8(frames[i].energy); uart_putc(',');
        uart_put_u8(frames[i].zcr);    uart_putc('\n');
    }
    uart_puts("END\n");
}

int main(void)
{
    leds_init();
    buttons_init();
    uart_init();
    lcd_init();
    adc_init();

    uint8_t dump_mode = !(PIND & (1 << PD7));

    lcd_clear();
    lcd_puts(dump_mode ? "DUMP MODE" : "READY");
    uart_puts(dump_mode ? "Mode: DUMP\n" : "Mode: RECOGNISE\n");

    FrameFeat frames[MAX_FRAMES];
    uint8_t   fv[FV_LEN];

    for (;;) {
        uint8_t n = capture_utterance(frames);

        if (dump_mode) {
            dump_frames_csv(frames, n);
            lcd_clear();
            lcd_puts("Captured: ");
            char tmp[5]; uint8_t i = 0;
            uint8_t v = n;
            if (v == 0) tmp[i++] = '0';
            else { while (v) { tmp[i++] = '0' + v % 10; v /= 10; } }
            while (i) lcd_putc(tmp[--i]);
            _delay_ms(800);
            lcd_clear(); lcd_puts("DUMP MODE");
            continue;
        }

        features_summarise(frames, n, fv);

        uint16_t dist;
        uint8_t  idx = classify(fv, /*reject*/ 0, &dist);

        led_set(idx);

        lcd_clear();
        lcd_puts(idx == 0xFF ? "?" : word_names[idx]);
        lcd_goto(1, 0); lcd_puts("d=");
        char buf[6]; uint8_t i = 0; uint16_t v = dist;
        if (v == 0) buf[i++] = '0';
        else { while (v) { buf[i++] = '0' + v % 10; v /= 10; } }
        while (i) lcd_putc(buf[--i]);

        uart_puts("frames="); uart_put_u8(n);
        uart_puts(" word=");  uart_puts(idx == 0xFF ? "?" : word_names[idx]);
        uart_puts(" dist=");  uart_put_u16(dist);
        uart_puts(" fv=");
        for (uint8_t k = 0; k < FV_LEN; ++k) {
            uart_put_u8(fv[k]); uart_putc(k == FV_LEN-1 ? '\n' : ',');
        }

        _delay_ms(1500);
    }
}
