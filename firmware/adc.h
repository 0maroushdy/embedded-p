/* adc.h
 * Timer1-driven 8 kHz ADC sampling on PA1 (ADC1).
 *
 * The driver runs continuously: every 125 µs Timer1 fires, the ADC ISR
 * reads one 8-bit sample, and feeds it into a tiny ring whose only job is
 * to deliver complete frames of FRAME_SIZE samples to the main loop.
 *
 * No raw audio is ever buffered for more than one frame — that is how we
 * fit speech recognition into 2 KB of RAM without external memory.
 */
#ifndef ADC_H
#define ADC_H

#include <stdint.h>
#include "config.h"

/* Initialise ADC + Timer1 and globally enable interrupts. */
void adc_init(void);

/* Block until the next complete frame is available, then return a pointer
 * to it.  The pointer is valid until the next call to adc_get_frame().
 */
const uint8_t *adc_get_frame(void);

#endif
