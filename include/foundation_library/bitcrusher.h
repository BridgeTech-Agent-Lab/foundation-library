/* SPDX-License-Identifier: MPL-2.0 */
#ifndef FOUNDATION_LIBRARY_BITCRUSHER_H
#define FOUNDATION_LIBRARY_BITCRUSHER_H

#include <stdint.h>

#include "foundation_library/effect.h"

enum {
    FOUNDATION_LIBRARY_BITCRUSHER_MIN_BITS = 1,
    FOUNDATION_LIBRARY_BITCRUSHER_MAX_BITS = 24,
    FOUNDATION_LIBRARY_BITCRUSHER_MIN_RATE = 1,
    FOUNDATION_LIBRARY_BITCRUSHER_MAX_RATE = 64
};

typedef struct {
    uint8_t bits;
    uint8_t rate;
    uint8_t hold;
    int32_t held_left;
    int32_t held_right;
} FoundationLibraryBitCrusher;

static inline int32_t foundation_library_bitcrusher_quantize(
    int32_t sample, uint8_t bits)
{
    uint8_t shift = (uint8_t)(FOUNDATION_LIBRARY_AUDIO_BITS - bits);
    uint32_t mask = shift == 0u ? UINT32_MAX : ~((1u << shift) - 1u);
    return (int32_t)((uint32_t)sample & mask);
}

static inline void foundation_library_bitcrusher_init(
    void *state, uint32_t sample_rate)
{
    FoundationLibraryBitCrusher *crusher =
        (FoundationLibraryBitCrusher *)state;
    (void)sample_rate;
    if (!crusher)
        return;
    crusher->bits = 12u;
    crusher->rate = 1u;
    crusher->hold = 0u;
    crusher->held_left = 0;
    crusher->held_right = 0;
}

static inline void foundation_library_bitcrusher_reset(void *state)
{
    FoundationLibraryBitCrusher *crusher =
        (FoundationLibraryBitCrusher *)state;
    if (!crusher)
        return;
    crusher->hold = 0u;
    crusher->held_left = 0;
    crusher->held_right = 0;
}

static inline void foundation_library_bitcrusher_process(
    void *state, int32_t *left, int32_t *right, uint32_t frames)
{
    FoundationLibraryBitCrusher *crusher =
        (FoundationLibraryBitCrusher *)state;
    uint8_t bits;
    uint8_t rate;

    if (!crusher || !left || !right)
        return;
    bits = crusher->bits < FOUNDATION_LIBRARY_BITCRUSHER_MIN_BITS
        ? FOUNDATION_LIBRARY_BITCRUSHER_MIN_BITS : crusher->bits;
    if (bits > FOUNDATION_LIBRARY_BITCRUSHER_MAX_BITS)
        bits = FOUNDATION_LIBRARY_BITCRUSHER_MAX_BITS;
    rate = crusher->rate < FOUNDATION_LIBRARY_BITCRUSHER_MIN_RATE
        ? FOUNDATION_LIBRARY_BITCRUSHER_MIN_RATE : crusher->rate;
    if (rate > FOUNDATION_LIBRARY_BITCRUSHER_MAX_RATE)
        rate = FOUNDATION_LIBRARY_BITCRUSHER_MAX_RATE;

    for (uint32_t index = 0; index < frames; ++index) {
        if (crusher->hold == 0u) {
            crusher->held_left =
                foundation_library_bitcrusher_quantize(left[index], bits);
            crusher->held_right =
                foundation_library_bitcrusher_quantize(right[index], bits);
        }
        left[index] = crusher->held_left;
        right[index] = crusher->held_right;
        crusher->hold = (uint8_t)((crusher->hold + 1u) % rate);
    }
}

static const FoundationLibraryParameter
    foundation_library_bitcrusher_parameters[] = {
        {"BITS", "bits", FOUNDATION_LIBRARY_BITCRUSHER_MIN_BITS,
         FOUNDATION_LIBRARY_BITCRUSHER_MAX_BITS, 12},
        {"RATE", "x", FOUNDATION_LIBRARY_BITCRUSHER_MIN_RATE,
         FOUNDATION_LIBRARY_BITCRUSHER_MAX_RATE, 1},
    };

static const FoundationLibraryEffect foundation_library_bitcrusher_effect = {
    "bitcrusher",
    "Bit Crusher",
    2u,
    foundation_library_bitcrusher_parameters,
    (uint16_t)sizeof(FoundationLibraryBitCrusher),
    foundation_library_bitcrusher_init,
    foundation_library_bitcrusher_reset,
    foundation_library_bitcrusher_process,
};

#endif

