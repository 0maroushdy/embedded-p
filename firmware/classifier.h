/* classifier.h
 * Nearest-template classifier.
 * Templates live in Flash (PROGMEM) so they don't eat any RAM.
 */
#ifndef CLASSIFIER_H
#define CLASSIFIER_H

#include <stdint.h>

/* Returns the index (0..NUM_WORDS-1) of the closest template,
 * and writes the squared distance to *out_dist if non-NULL.
 * If the best distance exceeds `reject_threshold`, returns 0xFF (= unknown).
 */
uint8_t classify(const uint8_t *fv, uint16_t reject_threshold,
                 uint16_t *out_dist);

#endif
