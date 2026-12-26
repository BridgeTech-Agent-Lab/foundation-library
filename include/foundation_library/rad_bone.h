/* SPDX-License-Identifier: MPL-2.0 */
#ifndef FOUNDATION_LIBRARY_RAD_BONE_H
#define FOUNDATION_LIBRARY_RAD_BONE_H

#include <stdint.h>

#include "foundation_library/effect.h"

/* Rad Bone is a clean-room, Bad Stone-inspired six-stage phaser prototype.
 * It deliberately models behavior rather than reproducing a circuit or
 * proprietary implementation. */
enum {
    FOUNDATION_LIBRARY_RAD_BONE_PARAM_RATE = 0,
    FOUNDATION_LIBRARY_RAD_BONE_PARAM_FEEDBACK = 1,
    FOUNDATION_LIBRARY_RAD_BONE_PARAM_SHIFT = 2,
    FOUNDATION_LIBRARY_RAD_BONE_PARAM_MODE = 3,
    FOUNDATION_LIBRARY_RAD_BONE_MODE_AUTO = 0,
    FOUNDATION_LIBRARY_RAD_BONE_MODE_MANUAL = 1,
    FOUNDATION_LIBRARY_RAD_BONE_MIN_RATE = 0,
    FOUNDATION_LIBRARY_RAD_BONE_MAX_RATE = 127,
    FOUNDATION_LIBRARY_RAD_BONE_MIN_FEEDBACK = 0,
    /* Public FEEDBACK stops at the accepted high-feedback operating point.
     * The implementation still accepts 0..127 for diagnostic stress tests. */
    FOUNDATION_LIBRARY_RAD_BONE_MAX_FEEDBACK = 96,
    FOUNDATION_LIBRARY_RAD_BONE_MIN_SHIFT = 0,
    FOUNDATION_LIBRARY_RAD_BONE_MAX_SHIFT = 127,
    FOUNDATION_LIBRARY_RAD_BONE_MIN_MODE = 0,
    FOUNDATION_LIBRARY_RAD_BONE_MAX_MODE = 1,
    FOUNDATION_LIBRARY_RAD_BONE_STAGE_COUNT = 6u
};

enum {
    FOUNDATION_LIBRARY_RAD_BONE_MIN_RATE_HUNDREDTHS = 20u,
    FOUNDATION_LIBRARY_RAD_BONE_MAX_RATE_HUNDREDTHS = 1700u
};

typedef struct {
    uint32_t sample_rate;
    uint32_t lfo_phase;
    int32_t feedback_sample[2];
    int32_t stage_state[2][FOUNDATION_LIBRARY_RAD_BONE_STAGE_COUNT];
    uint8_t rate;
    uint8_t feedback;
    uint8_t shift;
    uint8_t mode;
    uint8_t phase_mix;
} FoundationLibraryRadBone;

static inline void foundation_library_rad_bone_reset(void *state);

static inline uint32_t foundation_library_rad_bone_div_u64_u32(
    uint32_t numerator_high, uint32_t numerator_low, uint32_t divisor)
{
    uint32_t remainder = 0u;
    uint32_t quotient = 0u;

    if (!divisor)
        return 0u;
    /* Divide a 64-bit numerator represented as two 32-bit words without
     * emitting a target 64-bit division helper. The result fits in 32 bits
     * for the bounded rate/sample-rate values used here. */
    for (int bit = 63; bit >= 0; --bit) {
        uint32_t input = bit >= 32
            ? (numerator_high >> (bit - 32)) & 1u
            : (numerator_low >> bit) & 1u;
        remainder = (remainder << 1) | input;
        if (remainder >= divisor) {
            remainder -= divisor;
            if (bit < 32)
                quotient |= 1u << bit;
        }
    }
    return quotient;
}

static inline uint32_t foundation_library_rad_bone_rate_hundredths(
    uint8_t rate)
{
    uint32_t control;

    /* The original RATE control is a 1M reverse-audio pot: most of the
     * dramatic speed increase is concentrated toward the clockwise end. Keep
     * the validated 0, 64, and 127 anchors, but give the virtual control a
     * moderate reverse-audio shape before applying the logarithmic frequency
     * curve. The bounded square uses only 32-bit fixed-point arithmetic. */
    if (rate <= 64u) {
        control = ((uint32_t)rate * (uint32_t)rate + 32u) / 64u;
    } else {
        uint32_t upper = (uint32_t)rate - 64u;
        control = 64u + (upper * upper + 31u) / 63u;
    }

    /* Integer anchors approximate a logarithmic 0.20--17.00 Hz curve. The
     * midpoint is calibrated to approximately 1.55 Hz against the Bad Stone
     * noon-rate comparison. The upper bound is provisional and is based on
     * the current Bad Stone maximum-rate capture. Keeping the interpolation
     * integer-only avoids a floating-point or target 64-bit math dependency. */
    static const uint16_t anchors[] = {
        20u, 26u, 35u, 46u, 61u, 81u, 107u, 118u, 155u,
        209u, 282u, 381u, 516u, 697u, 943u, 1275u, 1700u
    };
    uint32_t index = control / 8u;
    uint32_t remainder = control % 8u;

    if (index >= 15u)
        return anchors[15] + ((uint32_t)(anchors[16] - anchors[15])
            * (control - 120u)) / 7u;
    return anchors[index] + ((uint32_t)(anchors[index + 1u] - anchors[index])
        * remainder) / 8u;
}

static inline uint32_t foundation_library_rad_bone_phase_increment(
    uint32_t sample_rate, uint8_t rate)
{
    uint32_t rate_hundredths;
    uint32_t divisor;

    if (!sample_rate)
        return 0u;
    rate_hundredths = foundation_library_rad_bone_rate_hundredths(rate);
    if (sample_rate > UINT32_MAX / 100u)
        divisor = UINT32_MAX;
    else
        divisor = sample_rate * 100u;
    return foundation_library_rad_bone_div_u64_u32(
        rate_hundredths, 0u, divisor);
}

static inline uint32_t foundation_library_rad_bone_triangle(
    uint32_t phase)
{
    uint32_t position = phase >> 16;

    if (position < 32768u)
        return position * 2u;
    return (65535u - position) * 2u;
}

static inline uint32_t foundation_library_rad_bone_coefficient(
    uint32_t control)
{
    const uint32_t minimum = 8192u;
    const uint32_t maximum = 31130u;

    if (control > 65535u)
        control = 65535u;
    return minimum + ((maximum - minimum) * control) / 65535u;
}

static inline uint32_t foundation_library_rad_bone_manual_control(
    uint8_t shift)
{
    /* The reference manual-shift sweep puts more useful notch motion through
     * the middle and upper-middle of the control than the first linear model.
     * Keep the measured minimum, quarter, and maximum anchors, while advancing
     * the effective phase position at the midpoint and three-quarter point.
     * Piecewise integer interpolation keeps this target-safe and monotonic. */
    static const uint8_t input[] = {0u, 32u, 64u, 96u, 127u};
    static const uint8_t mapped[] = {0u, 32u, 72u, 104u, 127u};
    uint32_t index;
    uint32_t remainder;
    uint32_t span;
    uint32_t effective;

    if (shift >= input[4])
        effective = mapped[4];
    else {
        index = 0u;
        while (index < 3u && shift >= input[index + 1u])
            ++index;
        remainder = (uint32_t)shift - input[index];
        span = (uint32_t)input[index + 1u] - input[index];
        effective = mapped[index]
            + ((uint32_t)(mapped[index + 1u] - mapped[index])
               * remainder) / span;
    }
    return (effective * 65535u) / 127u;
}

static inline uint32_t foundation_library_rad_bone_feedback_q16(
    uint8_t feedback)
{
    /* Keep the regeneration below unity. The ceiling leaves room for the
     * six-stage cascade and gives the maximum setting its characteristic
     * resonance without allowing an unbounded state. */
    return ((uint32_t)feedback * 60000u) / 127u;
}

static inline int32_t foundation_library_rad_bone_mul_q15(
    int32_t value, uint32_t coefficient)
{
    if (coefficient > 32767u)
        coefficient = 32767u;
    return foundation_library_mul_q16(value, coefficient << 1);
}

static inline uint32_t foundation_library_rad_bone_stage_coefficient(
    uint32_t coefficient, uint32_t stage)
{
    static const int16_t mismatch[FOUNDATION_LIBRARY_RAD_BONE_STAGE_COUNT] = {
        0, 384, -256, 512, -384, 256
    };
    int32_t result = (int32_t)coefficient + mismatch[stage];

    if (result < 4096)
        result = 4096;
    if (result > 32700)
        result = 32700;
    return (uint32_t)result;
}

static inline int32_t foundation_library_rad_bone_process_sample(
    FoundationLibraryRadBone *phaser, uint32_t lane, int32_t sample)
{
    uint32_t control;
    uint32_t coefficient;
    uint32_t feedback_q16;
    int32_t signal;
    int32_t wet;

    if (!phaser || lane > 1u)
        return sample;
    if (phaser->mode == FOUNDATION_LIBRARY_RAD_BONE_MODE_MANUAL)
        control = foundation_library_rad_bone_manual_control(phaser->shift);
    else
        control = foundation_library_rad_bone_triangle(phaser->lfo_phase);
    coefficient = foundation_library_rad_bone_coefficient(control);
    feedback_q16 = foundation_library_rad_bone_feedback_q16(phaser->feedback);
    signal = foundation_library_clamp_audio(
        (int64_t)sample + foundation_library_mul_q16(
            phaser->feedback_sample[lane], feedback_q16));

    for (uint32_t stage = 0u;
         stage < FOUNDATION_LIBRARY_RAD_BONE_STAGE_COUNT; ++stage) {
        uint32_t stage_coefficient =
            foundation_library_rad_bone_stage_coefficient(coefficient, stage);
        int32_t state = phaser->stage_state[lane][stage];
        int32_t output = foundation_library_clamp_audio(
            (int64_t)state - foundation_library_rad_bone_mul_q15(
                signal, stage_coefficient));
        int32_t next_state = foundation_library_clamp_audio(
            (int64_t)signal + foundation_library_rad_bone_mul_q15(
                output, stage_coefficient));

        phaser->stage_state[lane][stage] = next_state;
        signal = output;
    }

    phaser->feedback_sample[lane] = signal;
    /* A phaser's notches come from recombining the dry input and shifted
     * signal internally. This is still a full-wet effect at the Library
     * boundary: there is no player-facing dry MIX control. */
    {
        uint32_t wet_q16 = ((uint32_t)phaser->phase_mix * 65536u) / 127u;
        uint32_t dry_q16 = 65536u - wet_q16;
        wet = foundation_library_clamp_audio(
            (int64_t)foundation_library_mul_q16(sample, dry_q16) +
            foundation_library_mul_q16(signal, wet_q16));
    }
    return wet;
}

static inline void foundation_library_rad_bone_init(
    void *state, uint32_t sample_rate)
{
    FoundationLibraryRadBone *phaser =
        (FoundationLibraryRadBone *)state;

    if (!phaser)
        return;
    phaser->sample_rate = sample_rate;
    phaser->rate = 64u;
    phaser->feedback = 32u;
    phaser->shift = 64u;
    phaser->mode = FOUNDATION_LIBRARY_RAD_BONE_MODE_AUTO;
    phaser->phase_mix = 64u;
    phaser->lfo_phase = 0u;
    foundation_library_rad_bone_reset(phaser);
}

static inline void foundation_library_rad_bone_reset(void *state)
{
    FoundationLibraryRadBone *phaser =
        (FoundationLibraryRadBone *)state;

    if (!phaser)
        return;
    phaser->lfo_phase = 0u;
    phaser->feedback_sample[0] = 0;
    phaser->feedback_sample[1] = 0;
    for (uint32_t lane = 0u; lane < 2u; ++lane) {
        for (uint32_t stage = 0u;
             stage < FOUNDATION_LIBRARY_RAD_BONE_STAGE_COUNT; ++stage)
            phaser->stage_state[lane][stage] = 0;
    }
}

static inline void foundation_library_rad_bone_process(
    void *state, int32_t *left, int32_t *right, uint32_t frames)
{
    FoundationLibraryRadBone *phaser =
        (FoundationLibraryRadBone *)state;
    uint32_t increment;

    if (!phaser || !left || !right)
        return;
    increment = foundation_library_rad_bone_phase_increment(
        phaser->sample_rate, phaser->rate);
    for (uint32_t index = 0u; index < frames; ++index) {
        left[index] = foundation_library_rad_bone_process_sample(
            phaser, 0u, left[index]);
        right[index] = foundation_library_rad_bone_process_sample(
            phaser, 1u, right[index]);
        if (phaser->mode == FOUNDATION_LIBRARY_RAD_BONE_MODE_AUTO)
            phaser->lfo_phase += increment;
    }
}

static const FoundationLibraryParameter
    foundation_library_rad_bone_parameters[] = {
        {"RATE", "Hz", FOUNDATION_LIBRARY_RAD_BONE_MIN_RATE,
         FOUNDATION_LIBRARY_RAD_BONE_MAX_RATE, 64},
        {"FEEDBACK", "regeneration",
         FOUNDATION_LIBRARY_RAD_BONE_MIN_FEEDBACK,
         FOUNDATION_LIBRARY_RAD_BONE_MAX_FEEDBACK, 32},
        {"SHIFT", "phase position", FOUNDATION_LIBRARY_RAD_BONE_MIN_SHIFT,
         FOUNDATION_LIBRARY_RAD_BONE_MAX_SHIFT, 64},
        {"MODE", "auto/manual", FOUNDATION_LIBRARY_RAD_BONE_MIN_MODE,
         FOUNDATION_LIBRARY_RAD_BONE_MAX_MODE,
         FOUNDATION_LIBRARY_RAD_BONE_MODE_AUTO},
    };

static const FoundationLibraryCalibrationParameter
    foundation_library_rad_bone_calibration_parameters[] = {
        {"phase_mix", "PHASE MIX", "internal recombination", 0, 127, 64},
    };

static const FoundationLibraryCalibrationDescriptor
    foundation_library_rad_bone_calibration = {
        1u, foundation_library_rad_bone_calibration_parameters,
    };

static const FoundationLibraryEffect foundation_library_rad_bone_effect = {
    "rad_bone",
    "Rad Bone",
    4u,
    foundation_library_rad_bone_parameters,
    (uint16_t)sizeof(FoundationLibraryRadBone),
    foundation_library_rad_bone_init,
    foundation_library_rad_bone_reset,
    foundation_library_rad_bone_process,
    FOUNDATION_LIBRARY_LANES_NO_CROSS_MIX,
    &foundation_library_rad_bone_calibration,
};

#endif
