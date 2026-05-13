/* classifier.c ? 1-NN over template table [word][rep][feature] with
 * per-feature weights.
 *
 * Weights chosen from empirical analysis of training/test data on the
 * MAX9814 + ATmega32A combination:
 *   - Energy features are useless because the MAX9814's AGC normalises
 *     output amplitude regardless of input loudness.  Weight = 0.
 *   - Peak position (fv[6]) is too noisy.  Weight = 0.
 *   - ZCR (mean + peak) survives AGC because it depends on signal shape,
 *     not amplitude.  Strong weight.
 *   - Duration discriminates well between short words (ON, UP) and long
 *     words (START, RIGHT).  Moderate weight to avoid one feature
 *     dominating the distance.
 */
#include "classifier.h"
#include "config.h"
#include "templates.h"
#include <avr/pgmspace.h>

static const uint8_t feature_weights[FV_LEN] = {
    /* fv[0] energy mean   */ 0,   /* AGC kills energy variance ? drop */
    /* fv[1] energy peak   */ 0,
    /* fv[2] energy disp   */ 0,
    /* fv[3] ZCR mean      */ 4,   /* main vowel/consonant character    */
    /* fv[4] ZCR peak      */ 4,   /* fricative signature (/f/, /s/)    */
    /* fv[5] ZCR disp      */ 2,
    /* fv[6] peak position */ 0,   /* random noise on this hardware     */
    /* fv[7] duration      */ 3,   /* word length, weighted moderately  */
};

uint8_t classify(const uint8_t *fv, uint16_t reject_threshold,
                 uint16_t *out_dist)
{
    uint16_t best     = 0xFFFF;
    uint8_t  best_idx = 0xFF;

    for (uint8_t w = 0; w < NUM_WORDS; ++w) {
        for (uint8_t t = 0; t < TEMPLATES_PER_WORD; ++t) {
            uint16_t dist = 0;
            for (uint8_t i = 0; i < FV_LEN; ++i) {
                uint8_t wt = feature_weights[i];
                if (wt == 0) continue;
                int16_t a = fv[i];
                int16_t b = pgm_read_byte(&word_templates[w][t][i]);
                int16_t d = a - b;
                dist += wt * (uint16_t)(d * d);
                if (dist >= best) break;
            }
            if (dist < best) {
                best     = dist;
                best_idx = w;
            }
        }
    }

    if (out_dist) *out_dist = best;
    if (reject_threshold && best > reject_threshold) return 0xFF;
    return best_idx;
}