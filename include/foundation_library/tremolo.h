/* SPDX-License-Identifier: MPL-2.0 */
#ifndef FOUNDATION_LIBRARY_TREMOLO_H
#define FOUNDATION_LIBRARY_TREMOLO_H

#include <stdint.h>

#include "foundation_library/effect.h"

enum {
    FOUNDATION_LIBRARY_TREMOLO_PARAM_RATE = 0,
    FOUNDATION_LIBRARY_TREMOLO_PARAM_DEPTH = 1,
    FOUNDATION_LIBRARY_TREMOLO_PARAM_MIX = 2,
    FOUNDATION_LIBRARY_TREMOLO_PARAM_MODE = 3,
    FOUNDATION_LIBRARY_TREMOLO_MODE_MONO = 0,
    FOUNDATION_LIBRARY_TREMOLO_MODE_STEREO = 1,
    FOUNDATION_LIBRARY_TREMOLO_MIN_RATE = 0,
    FOUNDATION_LIBRARY_TREMOLO_MAX_RATE = 127,
    FOUNDATION_LIBRARY_TREMOLO_MIN_DEPTH = 0,
    FOUNDATION_LIBRARY_TREMOLO_MAX_DEPTH = 127,
    FOUNDATION_LIBRARY_TREMOLO_MIN_MIX = 0,
    FOUNDATION_LIBRARY_TREMOLO_MAX_MIX = 127,
    FOUNDATION_LIBRARY_TREMOLO_MIN_MODE = 0,
    FOUNDATION_LIBRARY_TREMOLO_MAX_MODE = 1
};

typedef struct {
    uint32_t sample_rate;
    uint32_t phase;
    uint32_t mode_blend_q16;
    uint8_t rate;
    uint8_t depth;
    uint8_t mix;
    uint8_t mode;
} FoundationLibraryTremolo;

static inline uint32_t foundation_library_tremolo_phase_increment(
    uint32_t sample_rate, uint8_t rate)
{
    uint32_t rate_q16;
    uint32_t whole;
    uint32_t remainder;

    if (!sample_rate)
        return 0u;
    /* 0..127 maps to 1..20 Hz. Keep the phase math in 32-bit fixed point. */
    rate_q16 = 65536u + ((uint32_t)rate * 19u * 65536u) / 127u;
    whole = rate_q16 / sample_rate;
    remainder = rate_q16 % sample_rate;
    return (whole << 16) + ((remainder << 16) / sample_rate);
}

static inline uint32_t foundation_library_tremolo_triangle_unipolar(
    uint32_t phase)
{
    uint32_t ramp = phase >> 16;

    if (ramp < 32768u)
        return ramp * 2u;
    return (65535u - ramp) * 2u;
}

static inline int32_t foundation_library_tremolo_process_sample(
    const FoundationLibraryTremolo *tremolo, int32_t sample,
    uint32_t phase)
{
    uint32_t lfo = foundation_library_tremolo_triangle_unipolar(phase);
    uint32_t gain_q16 = 65536u -
        (lfo * (uint32_t)tremolo->depth) / 127u;

    return foundation_library_mul_q16(sample, gain_q16);
}

static inline int32_t foundation_library_tremolo_mix_sample(
    int32_t dry, int32_t wet, uint8_t mix)
{
    uint32_t wet_q16 = ((uint32_t)mix * 65536u) / 127u;
    uint32_t dry_q16 = 65536u - wet_q16;

    return foundation_library_clamp_audio(
        (int64_t)foundation_library_mul_q16(dry, dry_q16) +
        foundation_library_mul_q16(wet, wet_q16));
}

static inline void foundation_library_tremolo_init(
    void *state, uint32_t sample_rate)
{
    FoundationLibraryTremolo *tremolo =
        (FoundationLibraryTremolo *)state;

    if (!tremolo)
        return;
    tremolo->sample_rate = sample_rate;
    tremolo->phase = 0u;
    tremolo->mode_blend_q16 = 0u;
    tremolo->rate = 32u;
    tremolo->depth = 64u;
    tremolo->mix = 127u;
    tremolo->mode = FOUNDATION_LIBRARY_TREMOLO_MODE_MONO;
}

static inline void foundation_library_tremolo_reset(void *state)
{
    FoundationLibraryTremolo *tremolo =
        (FoundationLibraryTremolo *)state;

    if (tremolo) {
        tremolo->mix = FOUNDATION_LIBRARY_MIX_FULL;
        tremolo->phase = 0u;
        tremolo->mode_blend_q16 = tremolo->mode ==
            FOUNDATION_LIBRARY_TREMOLO_MODE_STEREO ? 65536u : 0u;
    }
}

static inline void foundation_library_tremolo_process(
    void *state, int32_t *left, int32_t *right, uint32_t frames)
{
    FoundationLibraryTremolo *tremolo =
        (FoundationLibraryTremolo *)state;
    uint32_t increment;
    uint32_t mode_target;
    uint32_t mode_step;

    if (!tremolo || !left || !right)
        return;
    increment = foundation_library_tremolo_phase_increment(
        tremolo->sample_rate, tremolo->rate);
    mode_target = tremolo->mode == FOUNDATION_LIBRARY_TREMOLO_MODE_STEREO
        ? 65536u : 0u;
    mode_step = tremolo->sample_rate / 100u;
    if (!mode_step)
        mode_step = 1u;
    mode_step = (65536u + mode_step - 1u) / mode_step;
    for (uint32_t index = 0u; index < frames; ++index) {
        int32_t dry_left = left[index];
        int32_t dry_right = right[index];
        int32_t wet_left = foundation_library_tremolo_process_sample(
            tremolo, dry_left, tremolo->phase);
        int32_t wet_right_mono = foundation_library_tremolo_process_sample(
            tremolo, dry_right, tremolo->phase);
        int32_t wet_right_stereo = foundation_library_tremolo_process_sample(
            tremolo, dry_right, tremolo->phase + 0x80000000u);
        int32_t wet_right;

        if (tremolo->mode_blend_q16 < mode_target) {
            tremolo->mode_blend_q16 += mode_step;
            if (tremolo->mode_blend_q16 > mode_target)
                tremolo->mode_blend_q16 = mode_target;
        } else if (tremolo->mode_blend_q16 > mode_target) {
            if (tremolo->mode_blend_q16 < mode_step)
                tremolo->mode_blend_q16 = mode_target;
            else
                tremolo->mode_blend_q16 -= mode_step;
        }
        wet_right = foundation_library_clamp_audio(
            (int64_t)foundation_library_mul_q16(
                wet_right_mono, 65536u - tremolo->mode_blend_q16) +
            foundation_library_mul_q16(
                wet_right_stereo, tremolo->mode_blend_q16));

        left[index] = foundation_library_tremolo_mix_sample(
            dry_left, wet_left, tremolo->mix);
        right[index] = foundation_library_tremolo_mix_sample(
            dry_right, wet_right, tremolo->mix);
        tremolo->phase += increment;
    }
}

static const FoundationLibraryParameter
    foundation_library_tremolo_parameters[] = {
        {"RATE", "Hz", FOUNDATION_LIBRARY_TREMOLO_MIN_RATE,
         FOUNDATION_LIBRARY_TREMOLO_MAX_RATE, 32},
        {"DEPTH", "amount", FOUNDATION_LIBRARY_TREMOLO_MIN_DEPTH,
         FOUNDATION_LIBRARY_TREMOLO_MAX_DEPTH, 64},
        {"MIX", "dry/wet", FOUNDATION_LIBRARY_TREMOLO_MIN_MIX,
         FOUNDATION_LIBRARY_TREMOLO_MAX_MIX, 127},
        {"MODE", "mono/stereo", FOUNDATION_LIBRARY_TREMOLO_MIN_MODE,
         FOUNDATION_LIBRARY_TREMOLO_MAX_MODE,
         FOUNDATION_LIBRARY_TREMOLO_MODE_MONO},
    };

static const FoundationLibraryCalibrationParameter
    foundation_library_tremolo_calibration_parameters[] = {
        {"mix", "MIX", "dry/wet", FOUNDATION_LIBRARY_MIX_DRY,
         FOUNDATION_LIBRARY_MIX_FULL, FOUNDATION_LIBRARY_MIX_FULL},
    };

static const FoundationLibraryCalibrationDescriptor
    foundation_library_tremolo_calibration = {
        1u, foundation_library_tremolo_calibration_parameters,
    };

static const FoundationLibraryEffect foundation_library_tremolo_effect = {
    "tremolo",
    "Stereo Tremolo",
    4u,
    foundation_library_tremolo_parameters,
    (uint16_t)sizeof(FoundationLibraryTremolo),
    foundation_library_tremolo_init,
    foundation_library_tremolo_reset,
    foundation_library_tremolo_process,
    FOUNDATION_LIBRARY_LANES_LINKED,
    &foundation_library_tremolo_calibration,
};

#endif
