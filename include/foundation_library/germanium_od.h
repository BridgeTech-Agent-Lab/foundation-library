/* SPDX-License-Identifier: MPL-2.0 */
#ifndef FOUNDATION_LIBRARY_GERMANIUM_OD_H
#define FOUNDATION_LIBRARY_GERMANIUM_OD_H

#include <stdint.h>

#include "foundation_library/effect.h"

enum {
    FOUNDATION_LIBRARY_GERMANIUM_OD_PARAM_GAIN = 0,
    FOUNDATION_LIBRARY_GERMANIUM_OD_PARAM_BIAS = 1,
    FOUNDATION_LIBRARY_GERMANIUM_OD_PARAM_VOLTS = 2,
    FOUNDATION_LIBRARY_GERMANIUM_OD_MIN_GAIN = 0,
    FOUNDATION_LIBRARY_GERMANIUM_OD_MAX_GAIN = 127,
    FOUNDATION_LIBRARY_GERMANIUM_OD_MIN_BIAS = 0,
    FOUNDATION_LIBRARY_GERMANIUM_OD_MAX_BIAS = 127,
    FOUNDATION_LIBRARY_GERMANIUM_OD_MIN_VOLTS = 0,
    FOUNDATION_LIBRARY_GERMANIUM_OD_MAX_VOLTS = 127
};

typedef struct {
    uint8_t gain;
    uint8_t bias;
    uint8_t volts;
    uint8_t mix;
} FoundationLibraryGermaniumOd;

static inline uint32_t foundation_library_germanium_od_abs(int32_t value)
{
    return value < 0 ? (uint32_t)(-(value + 1)) + 1u : (uint32_t)value;
}

static inline int32_t foundation_library_germanium_od_soft_clip(
    int32_t sample, int32_t limit)
{
    uint32_t magnitude = foundation_library_germanium_od_abs(sample);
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

static inline int32_t foundation_library_germanium_od_process_sample(
    const FoundationLibraryGermaniumOd *od, int32_t sample)
{
    int32_t headroom;
    int32_t bias_shift;
    int32_t positive_limit;
    int32_t negative_limit;
    uint32_t drive_q8;
    uint32_t gain_squared;
    int32_t driven;
    const uint32_t minimum_headroom =
        FOUNDATION_LIBRARY_AUDIO_MAX / 3u;
    const uint32_t headroom_range =
        (FOUNDATION_LIBRARY_AUDIO_MAX * 3u) / 4u
        - minimum_headroom;

    if (!od)
        return sample;
    /* The Library contract is full-range Q23. BoarO's original model used
     * a smaller internal signal domain and restored its scale after the FX
     * stage; keep the same musical range directly in the shared domain. */
    headroom = (int32_t)(minimum_headroom +
        (headroom_range * (uint32_t)od->volts) / 127u);
    bias_shift = ((int32_t)od->bias - 64) * headroom / 256;
    positive_limit = headroom + bias_shift;
    negative_limit = headroom - bias_shift;
    /* Ease into overdrive through the useful low and middle range. */
    gain_squared = (uint32_t)od->gain * (uint32_t)od->gain;
    drive_q8 = 256u + (gain_squared * 768u) / (127u * 127u);
    driven = foundation_library_mul_q16(sample, drive_q8 * 256u);

    driven = driven >= 0
        ? foundation_library_germanium_od_soft_clip(driven, positive_limit)
        : foundation_library_germanium_od_soft_clip(driven, negative_limit);
    {
        uint32_t wet_q16 = ((uint32_t)od->mix * 65536u) / 127u;
        uint32_t dry_q16 = 65536u - wet_q16;

        return foundation_library_clamp_audio(
            (int64_t)foundation_library_mul_q16(sample, dry_q16) +
            foundation_library_mul_q16(driven, wet_q16));
    }
}

static inline void foundation_library_germanium_od_init(
    void *state, uint32_t sample_rate)
{
    FoundationLibraryGermaniumOd *od =
        (FoundationLibraryGermaniumOd *)state;
    (void)sample_rate;
    if (!od)
        return;
    od->gain = 110u;
    od->bias = 24u;
    od->volts = 8u;
    od->mix = FOUNDATION_LIBRARY_MIX_FULL;
}

static inline void foundation_library_germanium_od_reset(void *state)
{
    FoundationLibraryGermaniumOd *od =
        (FoundationLibraryGermaniumOd *)state;

    if (od)
        od->mix = FOUNDATION_LIBRARY_MIX_FULL;
}

static inline void foundation_library_germanium_od_process(
    void *state, int32_t *left, int32_t *right, uint32_t frames)
{
    FoundationLibraryGermaniumOd *od =
        (FoundationLibraryGermaniumOd *)state;
    if (!od || !left || !right)
        return;
    for (uint32_t index = 0; index < frames; ++index) {
        left[index] = foundation_library_germanium_od_process_sample(
            od, left[index]);
        right[index] = foundation_library_germanium_od_process_sample(
            od, right[index]);
    }
}

static const FoundationLibraryParameter
    foundation_library_germanium_od_parameters[] = {
        {"GAIN", "drive", FOUNDATION_LIBRARY_GERMANIUM_OD_MIN_GAIN,
         FOUNDATION_LIBRARY_GERMANIUM_OD_MAX_GAIN, 110},
        {"BIAS", "bias", FOUNDATION_LIBRARY_GERMANIUM_OD_MIN_BIAS,
         FOUNDATION_LIBRARY_GERMANIUM_OD_MAX_BIAS, 24},
        {"VOLTS", "supply", FOUNDATION_LIBRARY_GERMANIUM_OD_MIN_VOLTS,
         FOUNDATION_LIBRARY_GERMANIUM_OD_MAX_VOLTS, 8},
    };

static const FoundationLibraryCalibrationParameter
    foundation_library_germanium_od_calibration_parameters[] = {
        {"mix", "MIX", "dry/wet", FOUNDATION_LIBRARY_MIX_DRY,
         FOUNDATION_LIBRARY_MIX_FULL, FOUNDATION_LIBRARY_MIX_FULL},
    };

static const FoundationLibraryCalibrationDescriptor
    foundation_library_germanium_od_calibration = {
        1u, foundation_library_germanium_od_calibration_parameters,
    };

static const FoundationLibraryEffect foundation_library_germanium_od_effect = {
    "germanium_od",
    "Discontinued OD",
    3u,
    foundation_library_germanium_od_parameters,
    (uint16_t)sizeof(FoundationLibraryGermaniumOd),
    foundation_library_germanium_od_init,
    foundation_library_germanium_od_reset,
    foundation_library_germanium_od_process,
    FOUNDATION_LIBRARY_LANES_NO_CROSS_MIX,
    &foundation_library_germanium_od_calibration,
};

#endif
