/* config.h
 * Project-wide configuration for the ATmega32A speech-recognition firmware.
 */
#ifndef CONFIG_H
#define CONFIG_H

#include <avr/io.h>

/* ---------- Clock ---------- */
#define F_CPU            11059200UL

/* ---------- Audio sampling ---------- */
#define SAMPLE_RATE      8000UL
#define FRAME_SIZE       128
#define MAX_FRAMES       48

/* Lower threshold so a NORMAL speaking voice triggers reliably without
 * forcing the user to shout.  Shouting changes the feature vector and
 * breaks recognition because training was done at normal volume.
 *
 * MUST equal the VAD_THRESHOLD constant in record_and_train.py.
 */
#define VAD_THRESHOLD    30
#define VAD_HANGOVER     6

/* ---------- Vocabulary ---------- */
#define NUM_WORDS        8
#define WORD_NAME_LEN    8
#define FV_LEN           8

#define TEMPLATES_PER_WORD 20

/* ---------- ADC / Microphone ---------- */
#define MIC_ADC_CHANNEL  1            /* ADC1 = PA1 */

/* ---------- LED outputs ---------- */
#define LED_MASK_B       0x0F         /* PB0..PB3 */
#define LED_MASK_A       0x3C         /* PA2..PA5 */
#define LED_ACTIVE_LOW   1

/* ---------- Trigger button ---------- */
#define BTN_BIT          PD2          /* SW2 */

/* ---------- LCD (HD44780, 4-bit, all pins on PORTC) ---------- */
#define LCD_PORT         PORTC
#define LCD_DDR          DDRC
#define LCD_EN_BIT       PC0
#define LCD_RW_BIT       PC1
#define LCD_RS_BIT       PC2
#define LCD_DATA_MASK    0xF0

/* ---------- UART ---------- */
#define UART_BAUD        9600UL

#endif /* CONFIG_H */