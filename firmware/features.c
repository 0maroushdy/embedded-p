/* features.c
 * All math is integer / fixed-point — no floats are linked, which saves
 * ~2 KB of Flash and a lot of CPU time on the ATmega32A.
 *
 * Summary vector layout (FV_LEN = 8):
 *   fv[0] = mean energy across active frames
 *   fv[1] = peak energy
 *   fv[2] = standard deviation of energy (approx., L1 dispersion)
 *   fv[3] = mean ZCR across active frames
 *   fv[4] = peak ZCR
 *   fv[5] = std ZCR (L1)
 *   fv[6] = position of peak energy (0..255 normalised)
 *   fv[7] = duration of active region in frames * 4 (0..255)
 */
#include "features.h"

void features_per_frame(const uint8_t *s, FrameFeat *out)
{
    /* DC estimate: mean of the frame. */
    uint16_t sum = 0;
    for (uint16_t i = 0; i < FRAME_SIZE; ++i) sum += s[i];
    uint8_t dc = (uint8_t)(sum / FRAME_SIZE);

    uint16_t energy_sum = 0;
    uint8_t  zcr = 0;
    int8_t   prev_sign = 0;

    for (uint16_t i = 0; i < FRAME_SIZE; ++i) {
        int16_t centred = (int16_t)s[i] - (int16_t)dc;
        /* L1 energy — cheap and works fine for VAD + matching. */
        energy_sum += (centred < 0) ? -centred : centred;

        int8_t sign = (centred > 0) - (centred < 0);
        if (sign != 0) {
            if (prev_sign != 0 && sign != prev_sign) ++zcr;
            prev_sign = sign;
        }
    }

    /* Mean |x-dc|.  With FRAME_SIZE=128, just shift right 7. */
    out->energy = (uint8_t)(energy_sum >> 7);
    out->zcr    = zcr;
}

/* Helper: locate the active sub-sequence by trimming low-energy edges. */
static void trim_active(const FrameFeat *f, uint8_t n,
                        uint8_t *p_start, uint8_t *p_end)
{
    uint8_t s = 0, e = n;
    while (s < n     && f[s].energy   < VAD_THRESHOLD) ++s;
    while (e > s + 1 && f[e-1].energy < VAD_THRESHOLD) --e;
    *p_start = s;
    *p_end   = e;
}

void features_summarise(const FrameFeat *f, uint8_t n, uint8_t *fv)
{
    uint8_t s, e;
    trim_active(f, n, &s, &e);
    if (e <= s) { /* nothing detected */
        for (uint8_t i = 0; i < FV_LEN; ++i) fv[i] = 0;
        return;
    }

    uint16_t e_sum = 0, z_sum = 0;
    uint8_t  e_max = 0, z_max = 0, e_max_pos = s;

    for (uint8_t i = s; i < e; ++i) {
        e_sum += f[i].energy;
        z_sum += f[i].zcr;
        if (f[i].energy > e_max) { e_max = f[i].energy; e_max_pos = i; }
        if (f[i].zcr    > z_max) z_max = f[i].zcr;
    }
    uint8_t len = e - s;
    uint8_t e_mean = (uint8_t)(e_sum / len);
    uint8_t z_mean = (uint8_t)(z_sum / len);

    /* L1 dispersion — sum |x - mean| / len */
    uint16_t e_disp = 0, z_disp = 0;
    for (uint8_t i = s; i < e; ++i) {
        int16_t de = (int16_t)f[i].energy - e_mean;
        int16_t dz = (int16_t)f[i].zcr    - z_mean;
        e_disp += (de < 0) ? -de : de;
        z_disp += (dz < 0) ? -dz : dz;
    }

    fv[0] = e_mean;
    fv[1] = e_max;
    fv[2] = (uint8_t)(e_disp / len);
    fv[3] = z_mean;
    fv[4] = z_max;
    fv[5] = (uint8_t)(z_disp / len);
    /* Normalise peak position to 0..255 within the active window. */
    fv[6] = (uint8_t)(((uint16_t)(e_max_pos - s) * 255U) / (len ? len : 1));
    fv[7] = (len > 63) ? 255 : (uint8_t)(len << 2);
}
