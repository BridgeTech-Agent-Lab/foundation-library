/* SPDX-License-Identifier: MPL-2.0 */
#ifndef FOUNDATION_LIBRARY_BITCRUSHER_H
#define FOUNDATION_LIBRARY_BITCRUSHER_H

#include <stdint.h>

#include "foundation_library/effect.h"

enum {
    FOUNDATION_LIBRARY_BITCRUSHER_PARAM_BITS = 0,
    FOUNDATION_LIBRARY_BITCRUSHER_PARAM_SAMPLE_HOLD = 1,
    FOUNDATION_LIBRARY_BITCRUSHER_PARAM_MIX = 2,
    FOUNDATION_LIBRARY_BITCRUSHER_PARAM_LEVEL = 3,
    FOUNDATION_LIBRARY_BITCRUSHER_MIN_BITS = 1,
    FOUNDATION_LIBRARY_BITCRUSHER_MAX_BITS = 24,
    FOUNDATION_LIBRARY_BITCRUSHER_MIN_SAMPLE_HOLD = 1,
    FOUNDATION_LIBRARY_BITCRUSHER_MAX_SAMPLE_HOLD = 64,
    FOUNDATION_LIBRARY_BITCRUSHER_MIN_MIX = 0,
    FOUNDATION_LIBRARY_BITCRUSHER_MAX_MIX = 127,
    FOUNDATION_LIBRARY_BITCRUSHER_MIN_LEVEL = 0,
    FOUNDATION_LIBRARY_BITCRUSHER_MAX_LEVEL = 127
};

typedef struct {
    uint8_t bits;
    uint8_t sample_hold;
    uint8_t mix;
    uint8_t level;
    uint8_t hold_phase;
    int32_t held_left;
    int32_t held_right;
} FoundationLibraryBitCrusher;

static inline int32_t foundation_library_bitcrusher_quantize(
    int32_t sample, uint8_t bits)
{
    uint8_t shift;
    uint32_t step_mask;
    uint32_t half_step;
    uint32_t magnitude;
    uint32_t quantized;

    if (bits >= FOUNDATION_LIBRARY_AUDIO_BITS)
        return foundation_library_clamp_audio(sample);
    if (bits < FOUNDATION_LIBRARY_BITCRUSHER_MIN_BITS)
        bits = FOUNDATION_LIBRARY_BITCRUSHER_MIN_BITS;
    shift = (uint8_t)(FOUNDATION_LIBRARY_AUDIO_BITS - bits);
    step_mask = (1u << shift) - 1u;
    half_step = 1u << (shift - 1u);
    magnitude = sample < 0
        ? (uint32_t)(-(sample + 1)) + 1u : (uint32_t)sample;
    quantized = (magnitude + half_step) & ~step_mask;
    /* Keep every nonzero input audible at the first mid-rise level. */
    if (sample != 0 && quantized == 0u)
        quantized = half_step;

    if (sample < 0) {
        if (quantized > 0x00800000u)
            quantized = 0x00800000u;
        return -(int32_t)quantized;
    }
    if (quantized > (uint32_t)FOUNDATION_LIBRARY_AUDIO_MAX)
        quantized = (uint32_t)FOUNDATION_LIBRARY_AUDIO_MAX;
    return (int32_t)quantized;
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
    crusher->sample_hold = 1u;
    crusher->mix = 127u;
    crusher->level = 127u;
    crusher->hold_phase = 0u;
    crusher->held_left = 0;
    crusher->held_right = 0;
}

static inline void foundation_library_bitcrusher_reset(void *state)
{
    FoundationLibraryBitCrusher *crusher =
        (FoundationLibraryBitCrusher *)state;
    if (!crusher)
        return;
    crusher->hold_phase = 0u;
    crusher->held_left = 0;
    crusher->held_right = 0;
}

static inline int32_t foundation_library_bitcrusher_mix(
    int32_t dry, int32_t crushed, uint8_t mix)
{
    int32_t difference = crushed - dry;
    return foundation_library_clamp_audio(
        (int64_t)dry + ((int32_t)(difference * (int32_t)mix) / 127));
}

static inline int32_t foundation_library_bitcrusher_level(
    int32_t sample, uint8_t level)
{
    return foundation_library_clamp_audio(
        ((int32_t)(sample * (int32_t)level)) / 127);
}

static inline void foundation_library_bitcrusher_process(
    void *state, int32_t *left, int32_t *right, uint32_t frames)
{
    FoundationLibraryBitCrusher *crusher =
        (FoundationLibraryBitCrusher *)state;
    uint8_t bits;
    uint8_t sample_hold;
    uint8_t mix;
    uint8_t level;

    if (!crusher || !left || !right)
        return;
    bits = crusher->bits < FOUNDATION_LIBRARY_BITCRUSHER_MIN_BITS
        ? FOUNDATION_LIBRARY_BITCRUSHER_MIN_BITS : crusher->bits;
    if (bits > FOUNDATION_LIBRARY_BITCRUSHER_MAX_BITS)
        bits = FOUNDATION_LIBRARY_BITCRUSHER_MAX_BITS;
    sample_hold = crusher->sample_hold
        < FOUNDATION_LIBRARY_BITCRUSHER_MIN_SAMPLE_HOLD
        ? FOUNDATION_LIBRARY_BITCRUSHER_MIN_SAMPLE_HOLD : crusher->sample_hold;
    if (sample_hold > FOUNDATION_LIBRARY_BITCRUSHER_MAX_SAMPLE_HOLD)
        sample_hold = FOUNDATION_LIBRARY_BITCRUSHER_MAX_SAMPLE_HOLD;
    mix = crusher->mix > FOUNDATION_LIBRARY_BITCRUSHER_MAX_MIX
        ? FOUNDATION_LIBRARY_BITCRUSHER_MAX_MIX : crusher->mix;
    level = crusher->level > FOUNDATION_LIBRARY_BITCRUSHER_MAX_LEVEL
        ? FOUNDATION_LIBRARY_BITCRUSHER_MAX_LEVEL : crusher->level;

    for (uint32_t index = 0; index < frames; ++index) {
        if (crusher->hold_phase == 0u) {
            crusher->held_left =
                foundation_library_bitcrusher_quantize(left[index], bits);
            crusher->held_right =
                foundation_library_bitcrusher_quantize(right[index], bits);
        }
        left[index] = foundation_library_bitcrusher_level(
            foundation_library_bitcrusher_mix(left[index], crusher->held_left,
                                              mix), level);
        right[index] = foundation_library_bitcrusher_level(
            foundation_library_bitcrusher_mix(right[index], crusher->held_right,
                                              mix), level);
        ++crusher->hold_phase;
        if (crusher->hold_phase >= sample_hold)
            crusher->hold_phase = 0u;
    }
}

static const FoundationLibraryParameter
    foundation_library_bitcrusher_parameters[] = {
        {"BITS", "bits", FOUNDATION_LIBRARY_BITCRUSHER_MIN_BITS,
         FOUNDATION_LIBRARY_BITCRUSHER_MAX_BITS, 12},
        {"SAMPLE_HOLD", "frames",
         FOUNDATION_LIBRARY_BITCRUSHER_MIN_SAMPLE_HOLD,
         FOUNDATION_LIBRARY_BITCRUSHER_MAX_SAMPLE_HOLD, 1},
        {"MIX", "percent", FOUNDATION_LIBRARY_BITCRUSHER_MIN_MIX,
         FOUNDATION_LIBRARY_BITCRUSHER_MAX_MIX, 127},
        {"LEVEL", "percent", FOUNDATION_LIBRARY_BITCRUSHER_MIN_LEVEL,
         FOUNDATION_LIBRARY_BITCRUSHER_MAX_LEVEL, 127},
    };

static const FoundationLibraryEffect foundation_library_bitcrusher_effect = {
    "bitcrusher",
    "Bit Crusher",
    4u,
    foundation_library_bitcrusher_parameters,
    (uint16_t)sizeof(FoundationLibraryBitCrusher),
    foundation_library_bitcrusher_init,
    foundation_library_bitcrusher_reset,
    foundation_library_bitcrusher_process,
};

#endif

