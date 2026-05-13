/* features.h
 * Two-stage feature extraction:
 *   1) Per frame  -> 1-byte energy + 1-byte zero-crossing-rate.
 *   2) Per word   -> 8-element summary vector built from the frame stream.
 *
 * The summary vector is what the classifier compares against templates.
 * Keeping it short (FV_LEN=8) makes templates tiny and matching cheap.
 */
#ifndef FEATURES_H
#define FEATURES_H

#include <stdint.h>
#include "config.h"

typedef struct {
    uint8_t energy;   /* 0..255 — mean |x - dc| over the frame */
    uint8_t zcr;      /* 0..255 — sign changes of (x - dc) per frame */
} FrameFeat;

/* Compute per-frame features from one raw frame of FRAME_SIZE samples. */
void features_per_frame(const uint8_t *samples, FrameFeat *out);

/* Build the FV_LEN-element summary vector from a sequence of frame features.
 * `n` is the number of valid frames (1..MAX_FRAMES).
 * Output is written as 8-bit integers to `fv`.
 */
void features_summarise(const FrameFeat *frames, uint8_t n, uint8_t *fv);

#endif
