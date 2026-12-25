/* SPDX-License-Identifier: MPL-2.0 */
#ifndef FOUNDATION_LIBRARY_KILLER_BEE_FILTER_H
#define FOUNDATION_LIBRARY_KILLER_BEE_FILTER_H

#include <stdint.h>

#include "foundation_library/effect.h"

/* A Wasp-family-inspired multimode filter. The nonlinear behavior is part of
 * the model and is intentionally not exposed as a separate DRIVE control. */
enum {
    FOUNDATION_LIBRARY_KILLER_BEE_FILTER_PARAM_CUTOFF = 0,
    FOUNDATION_LIBRARY_KILLER_BEE_FILTER_PARAM_Q = 1,
    FOUNDATION_LIBRARY_KILLER_BEE_FILTER_PARAM_MODE = 2,
    FOUNDATION_LIBRARY_KILLER_BEE_FILTER_PARAM_MIX = 3,
    FOUNDATION_LIBRARY_KILLER_BEE_FILTER_MODE_LOW = 0,
    FOUNDATION_LIBRARY_KILLER_BEE_FILTER_MODE_BAND = 1,
    FOUNDATION_LIBRARY_KILLER_BEE_FILTER_MODE_NOTCH = 2,
    FOUNDATION_LIBRARY_KILLER_BEE_FILTER_MODE_HIGH = 3,
    FOUNDATION_LIBRARY_KILLER_BEE_FILTER_MIN_CUTOFF = 0,
    FOUNDATION_LIBRARY_KILLER_BEE_FILTER_MAX_CUTOFF = 127,
    FOUNDATION_LIBRARY_KILLER_BEE_FILTER_MIN_Q = 0,
    FOUNDATION_LIBRARY_KILLER_BEE_FILTER_MAX_Q = 127,
    FOUNDATION_LIBRARY_KILLER_BEE_FILTER_MIN_MODE = 0,
    FOUNDATION_LIBRARY_KILLER_BEE_FILTER_MAX_MODE = 3,
    FOUNDATION_LIBRARY_KILLER_BEE_FILTER_MIN_MIX = 0,
    FOUNDATION_LIBRARY_KILLER_BEE_FILTER_MAX_MIX = 127
};

typedef struct {
    uint32_t sample_rate;
    uint8_t cutoff;
    uint8_t q;
    uint8_t mode;
    uint8_t mix;
    int32_t low[2];
    int32_t band[2];
} FoundationLibraryKillerBeeFilter;

static inline void foundation_library_killer_bee_filter_reset(void *state);

static inline uint32_t foundation_library_killer_bee_filter_abs(
    int32_t value)
{
    return value < 0
        ? (uint32_t)(-(value + 1)) + 1u : (uint32_t)value;
}

/* Keep the internal inverter-like nonlinearity gentle and bounded. This is
 * deliberately fixed behavior: products get the character without having to
 * spend one of their four front-panel controls on DRIVE. */
static inline int32_t foundation_library_killer_bee_filter_nonlinear(
    int32_t sample)
{
    const int32_t knee = 5767168;
    uint32_t magnitude = foundation_library_killer_bee_filter_abs(sample);
    uint32_t compressed;

    if (magnitude <= (uint32_t)knee)
        return sample;
    compressed = (uint32_t)knee + (magnitude - (uint32_t)knee) / 3u;
    if (compressed > (uint32_t)FOUNDATION_LIBRARY_AUDIO_MAX)
        compressed = (uint32_t)FOUNDATION_LIBRARY_AUDIO_MAX;
    return foundation_library_clamp_audio(
        sample < 0 ? -(int32_t)compressed : (int32_t)compressed);
}

static inline uint32_t foundation_library_killer_bee_filter_frequency_q16(
    const FoundationLibraryKillerBeeFilter *filter)
{
    uint32_t sample_rate;
    uint32_t frequency_hz;
    uint32_t coefficient;

    if (!filter || !filter->sample_rate)
        return 0u;
    sample_rate = filter->sample_rate;
    /* 20 Hz..18 kHz, bounded below one third of the sample rate. */
    frequency_hz = 20u + ((uint32_t)filter->cutoff * 17980u) / 127u;
    if (frequency_hz > sample_rate / 3u)
        frequency_hz = sample_rate / 3u;
    coefficient = (frequency_hz * 65536u) / sample_rate;
    if (coefficient > 30000u)
        coefficient = 30000u;
    return coefficient;
}

static inline uint32_t foundation_library_killer_bee_filter_damping_q16(
    const FoundationLibraryKillerBeeFilter *filter)
{
    uint32_t q;

    if (!filter)
        return 60000u;
    q = filter->q > FOUNDATION_LIBRARY_KILLER_BEE_FILTER_MAX_Q
        ? FOUNDATION_LIBRARY_KILLER_BEE_FILTER_MAX_Q : filter->q;
    /* More Q means less damping, but the floor prevents self-oscillation from
     * becoming an unbounded state on the FM-1. */
    return 60000u - (q * 420u);
}

static inline int32_t foundation_library_killer_bee_filter_mix(
    int32_t dry, int32_t wet, uint8_t mix)
{
    uint32_t wet_q16 = ((uint32_t)mix * 65536u) / 127u;
    uint32_t dry_q16 = 65536u - wet_q16;

    return foundation_library_clamp_audio(
        (int64_t)foundation_library_mul_q16(dry, dry_q16) +
        foundation_library_mul_q16(wet, wet_q16));
}

static inline int32_t foundation_library_killer_bee_filter_sample(
    FoundationLibraryKillerBeeFilter *filter, uint32_t lane, int32_t sample)
{
    uint32_t frequency_q16;
    uint32_t damping_q16;
    int32_t input;
    int32_t high;
    int32_t notch;
    int32_t wet;

    if (!filter || lane > 1u)
        return sample;
    frequency_q16 = foundation_library_killer_bee_filter_frequency_q16(filter);
    damping_q16 = foundation_library_killer_bee_filter_damping_q16(filter);
    input = foundation_library_killer_bee_filter_nonlinear(sample);
    filter->low[lane] = foundation_library_clamp_audio(
        (int64_t)filter->low[lane] +
        foundation_library_mul_q16(filter->band[lane], frequency_q16));
    high = foundation_library_clamp_audio(
        (int64_t)input - filter->low[lane] -
        foundation_library_mul_q16(filter->band[lane], damping_q16));
    filter->band[lane] = foundation_library_clamp_audio(
        (int64_t)filter->band[lane] +
        foundation_library_mul_q16(high, frequency_q16));
    notch = foundation_library_clamp_audio(
        (int64_t)filter->low[lane] + high);

    switch (filter->mode > FOUNDATION_LIBRARY_KILLER_BEE_FILTER_MAX_MODE
        ? FOUNDATION_LIBRARY_KILLER_BEE_FILTER_MAX_MODE : filter->mode) {
    case FOUNDATION_LIBRARY_KILLER_BEE_FILTER_MODE_BAND:
        wet = filter->band[lane];
        break;
    case FOUNDATION_LIBRARY_KILLER_BEE_FILTER_MODE_NOTCH:
        wet = notch;
        break;
    case FOUNDATION_LIBRARY_KILLER_BEE_FILTER_MODE_HIGH:
        wet = high;
        break;
    case FOUNDATION_LIBRARY_KILLER_BEE_FILTER_MODE_LOW:
    default:
        wet = filter->low[lane];
        break;
    }
    return foundation_library_killer_bee_filter_mix(sample, wet, filter->mix);
}

static inline void foundation_library_killer_bee_filter_init(
    void *state, uint32_t sample_rate)
{
    FoundationLibraryKillerBeeFilter *filter =
        (FoundationLibraryKillerBeeFilter *)state;

    if (!filter)
        return;
    filter->sample_rate = sample_rate;
    filter->cutoff = 64u;
    filter->q = 32u;
    filter->mode = FOUNDATION_LIBRARY_KILLER_BEE_FILTER_MODE_LOW;
    filter->mix = 127u;
    foundation_library_killer_bee_filter_reset(filter);
}

static inline void foundation_library_killer_bee_filter_reset(void *state)
{
    FoundationLibraryKillerBeeFilter *filter =
        (FoundationLibraryKillerBeeFilter *)state;

    if (!filter)
        return;
    filter->mix = FOUNDATION_LIBRARY_MIX_FULL;
    filter->low[0] = 0;
    filter->low[1] = 0;
    filter->band[0] = 0;
    filter->band[1] = 0;
}

static inline void foundation_library_killer_bee_filter_process(
    void *state, int32_t *left, int32_t *right, uint32_t frames)
{
    FoundationLibraryKillerBeeFilter *filter =
        (FoundationLibraryKillerBeeFilter *)state;

    if (!filter || !left || !right)
        return;
    for (uint32_t index = 0u; index < frames; ++index) {
        left[index] = foundation_library_killer_bee_filter_sample(
            filter, 0u, left[index]);
        right[index] = foundation_library_killer_bee_filter_sample(
            filter, 1u, right[index]);
    }
}

static const FoundationLibraryParameter
    foundation_library_killer_bee_filter_parameters[] = {
        {"CUTOFF", "frequency", FOUNDATION_LIBRARY_KILLER_BEE_FILTER_MIN_CUTOFF,
         FOUNDATION_LIBRARY_KILLER_BEE_FILTER_MAX_CUTOFF, 64},
        {"Q", "resonance", FOUNDATION_LIBRARY_KILLER_BEE_FILTER_MIN_Q,
         FOUNDATION_LIBRARY_KILLER_BEE_FILTER_MAX_Q, 32},
        {"MODE", "low/band/notch/high",
         FOUNDATION_LIBRARY_KILLER_BEE_FILTER_MIN_MODE,
         FOUNDATION_LIBRARY_KILLER_BEE_FILTER_MAX_MODE,
         FOUNDATION_LIBRARY_KILLER_BEE_FILTER_MODE_LOW},
        {"MIX", "dry/wet", FOUNDATION_LIBRARY_KILLER_BEE_FILTER_MIN_MIX,
         FOUNDATION_LIBRARY_KILLER_BEE_FILTER_MAX_MIX, 127},
    };

static const FoundationLibraryCalibrationParameter
    foundation_library_killer_bee_filter_calibration_parameters[] = {
        {"mix", "MIX", "dry/wet", FOUNDATION_LIBRARY_MIX_DRY,
         FOUNDATION_LIBRARY_MIX_FULL, FOUNDATION_LIBRARY_MIX_FULL},
    };

static const FoundationLibraryCalibrationDescriptor
    foundation_library_killer_bee_filter_calibration = {
        1u, foundation_library_killer_bee_filter_calibration_parameters,
    };

static const FoundationLibraryEffect foundation_library_killer_bee_filter_effect = {
    "killer_bee_filter",
    "Killer Bee Filter",
    4u,
    foundation_library_killer_bee_filter_parameters,
    (uint16_t)sizeof(FoundationLibraryKillerBeeFilter),
    foundation_library_killer_bee_filter_init,
    foundation_library_killer_bee_filter_reset,
    foundation_library_killer_bee_filter_process,
    FOUNDATION_LIBRARY_LANES_NO_CROSS_MIX,
    &foundation_library_killer_bee_filter_calibration,
};

#endif
