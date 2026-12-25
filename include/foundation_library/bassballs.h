/* SPDX-License-Identifier: MPL-2.0 */
#ifndef FOUNDATION_LIBRARY_BASSBALLS_H
#define FOUNDATION_LIBRARY_BASSBALLS_H

#include <stdint.h>

#include "foundation_library/effect.h"

enum {
    FOUNDATION_LIBRARY_BASSBALLS_PARAM_RESPONSE = 0,
    FOUNDATION_LIBRARY_BASSBALLS_PARAM_DIST = 1,
    FOUNDATION_LIBRARY_BASSBALLS_MIN_RESPONSE = 0,
    FOUNDATION_LIBRARY_BASSBALLS_MAX_RESPONSE = 127,
    FOUNDATION_LIBRARY_BASSBALLS_MIN_DIST = 0,
    FOUNDATION_LIBRARY_BASSBALLS_MAX_DIST = 1
};

typedef struct {
    uint8_t response;
    uint8_t distortion;
    uint8_t mix;
    uint32_t envelope[2];
    int32_t low[2][2];
    int32_t band[2][2];
} FoundationLibraryBassBalls;

static inline void foundation_library_bassballs_reset(void *state);

static inline uint32_t foundation_library_bassballs_abs(int32_t value)
{
    return value < 0 ? (uint32_t)(-(value + 1)) + 1u : (uint32_t)value;
}

static inline int32_t foundation_library_bassballs_soft_clip(
    int32_t sample, int32_t limit)
{
    uint32_t magnitude = foundation_library_bassballs_abs(sample);
    uint32_t compressed;
    uint32_t ceiling;

    if (limit < 64000)
        limit = 64000;
    if (magnitude <= (uint32_t)limit)
        return sample;
    compressed = (uint32_t)limit + (magnitude - (uint32_t)limit) / 3u;
    ceiling = (uint32_t)limit + (uint32_t)limit / 2u;
    if (compressed > ceiling)
        compressed = ceiling;
    return foundation_library_clamp_audio(
        sample < 0 ? -(int32_t)compressed : (int32_t)compressed);
}

static inline int32_t foundation_library_bassballs_filter(
    int32_t sample, int32_t *low, int32_t *band,
    uint32_t frequency_q16, uint32_t damping_q16)
{
    int32_t high;

    *low += foundation_library_mul_q16(*band, frequency_q16);
    high = sample - *low
        - foundation_library_mul_q16(*band, damping_q16);
    *band += foundation_library_mul_q16(high, frequency_q16);
    *low = foundation_library_clamp_audio(*low);
    *band = foundation_library_clamp_audio(*band);
    return *band;
}

static inline int32_t foundation_library_bassballs_process_sample(
    FoundationLibraryBassBalls *balls, uint32_t lane, int32_t sample)
{
    int32_t dry_sample = sample;
    uint32_t level = foundation_library_bassballs_abs(sample) >> 7;
    uint32_t target;
    uint32_t sweep;
    uint32_t frequency_a;
    uint32_t frequency_b;
    int32_t filtered_a;
    int32_t filtered_b;

    if (!balls || lane > 1u)
        return sample;
    if (level > 65535u)
        level = 65535u;
    target = level;
    if (target > balls->envelope[lane]) {
        uint32_t difference = target - balls->envelope[lane];
        uint32_t step = difference >> 6;
        balls->envelope[lane] += step ? step : 1u;
    } else if (balls->envelope[lane] > target) {
        uint32_t difference = balls->envelope[lane] - target;
        uint32_t step = difference >> 9;
        balls->envelope[lane] -= step ? step : 1u;
    }

    if (balls->distortion) {
        int32_t driven = foundation_library_mul_q16(sample, 768u * 256u);
        sample = foundation_library_bassballs_soft_clip(driven, 416000);
    }

    sweep = (balls->envelope[lane] * balls->response) / 127u;
    frequency_a = 3500u + (sweep * 30000u) / 65535u;
    frequency_b = frequency_a + 9500u;
    if (frequency_b > 60000u)
        frequency_b = 60000u;
    filtered_a = foundation_library_bassballs_filter(
        sample, &balls->low[lane][0], &balls->band[lane][0],
        frequency_a, 9000u);
    filtered_b = foundation_library_bassballs_filter(
        sample, &balls->low[lane][1], &balls->band[lane][1],
        frequency_b, 9000u);
    {
        int32_t wet = foundation_library_clamp_audio(
            (sample / 8) + (filtered_a + filtered_b) / 2);
        uint32_t mix_q16 = ((uint32_t)balls->mix * 65536u) / 127u;
        return foundation_library_clamp_audio(
            foundation_library_mul_q16(dry_sample, 65536u - mix_q16)
            + foundation_library_mul_q16(wet, mix_q16));
    }
}

static inline void foundation_library_bassballs_init(
    void *state, uint32_t sample_rate)
{
    FoundationLibraryBassBalls *balls =
        (FoundationLibraryBassBalls *)state;
    (void)sample_rate;
    if (!balls)
        return;
    balls->response = 75u;
    balls->distortion = 1u;
    balls->mix = FOUNDATION_LIBRARY_MIX_FULL;
    foundation_library_bassballs_reset(balls);
}

static inline void foundation_library_bassballs_reset(void *state)
{
    FoundationLibraryBassBalls *balls =
        (FoundationLibraryBassBalls *)state;
    if (!balls)
        return;
    balls->mix = FOUNDATION_LIBRARY_MIX_FULL;
    for (uint32_t lane = 0; lane < 2u; ++lane) {
        balls->envelope[lane] = 0u;
        for (uint32_t filter = 0; filter < 2u; ++filter) {
            balls->low[lane][filter] = 0;
            balls->band[lane][filter] = 0;
        }
    }
}

static inline void foundation_library_bassballs_process(
    void *state, int32_t *left, int32_t *right, uint32_t frames)
{
    FoundationLibraryBassBalls *balls =
        (FoundationLibraryBassBalls *)state;
    if (!balls || !left || !right)
        return;
    for (uint32_t index = 0; index < frames; ++index) {
        left[index] = foundation_library_bassballs_process_sample(
            balls, 0u, left[index]);
        right[index] = foundation_library_bassballs_process_sample(
            balls, 1u, right[index]);
    }
}

static const FoundationLibraryParameter
    foundation_library_bassballs_parameters[] = {
        {"RESPONSE", "sweep range",
         FOUNDATION_LIBRARY_BASSBALLS_MIN_RESPONSE,
         FOUNDATION_LIBRARY_BASSBALLS_MAX_RESPONSE, 75},
        {"DIST", "switch", FOUNDATION_LIBRARY_BASSBALLS_MIN_DIST,
         FOUNDATION_LIBRARY_BASSBALLS_MAX_DIST, 1},
    };

static const FoundationLibraryCalibrationParameter
    foundation_library_bassballs_calibration_parameters[] = {
        {"mix", "MIX", "dry/wet", FOUNDATION_LIBRARY_MIX_DRY,
         FOUNDATION_LIBRARY_MIX_FULL, FOUNDATION_LIBRARY_MIX_FULL},
    };

static const FoundationLibraryCalibrationDescriptor
    foundation_library_bassballs_calibration = {
        1u, foundation_library_bassballs_calibration_parameters,
    };

static const FoundationLibraryEffect foundation_library_bassballs_effect = {
    "bassballs",
    "Baseket Balls",
    2u,
    foundation_library_bassballs_parameters,
    (uint16_t)sizeof(FoundationLibraryBassBalls),
    foundation_library_bassballs_init,
    foundation_library_bassballs_reset,
    foundation_library_bassballs_process,
    FOUNDATION_LIBRARY_LANES_NO_CROSS_MIX,
    &foundation_library_bassballs_calibration,
};

#endif
