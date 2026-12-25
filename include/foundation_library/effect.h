/* SPDX-License-Identifier: MPL-2.0 */
#ifndef FOUNDATION_LIBRARY_EFFECT_H
#define FOUNDATION_LIBRARY_EFFECT_H

#include <stdint.h>

enum {
    FOUNDATION_LIBRARY_MAX_PARAMETERS = 4u,
    FOUNDATION_LIBRARY_MAX_CALIBRATION_PARAMETERS = 4u,
    FOUNDATION_LIBRARY_AUDIO_BITS = 24u,
    FOUNDATION_LIBRARY_AUDIO_MAX = 0x7FFFFF,
    FOUNDATION_LIBRARY_MIX_DRY = 0u,
    FOUNDATION_LIBRARY_MIX_FULL = 127u
};

typedef struct {
    const char *name;
    const char *unit;
    int32_t minimum;
    int32_t maximum;
    int32_t initial;
} FoundationLibraryParameter;

typedef struct {
    const char *id;
    const char *name;
    const char *unit;
    int32_t minimum;
    int32_t maximum;
    int32_t initial;
} FoundationLibraryCalibrationParameter;

typedef struct {
    uint8_t parameter_count;
    const FoundationLibraryCalibrationParameter *parameters;
} FoundationLibraryCalibrationDescriptor;

typedef void (*FoundationLibraryInitFn)(void *state, uint32_t sample_rate);
typedef void (*FoundationLibraryResetFn)(void *state);
typedef void (*FoundationLibraryProcessFn)(
    void *state, int32_t *left, int32_t *right, uint32_t frames);

typedef enum {
    /* The effect may share timing or control state between lanes, but it
     * never mixes one lane's audio into the other lane's output. */
    FOUNDATION_LIBRARY_LANES_NO_CROSS_MIX = 0u,
    /* Reserved for intentionally linked stereo processors such as wideners,
     * linked compressors, or cross-feed effects. */
    FOUNDATION_LIBRARY_LANES_LINKED = 1u,
} FoundationLibraryLaneContract;

typedef struct {
    const char *id;
    const char *name;
    uint8_t parameter_count;
    const FoundationLibraryParameter *parameters;
    uint16_t state_bytes;
    FoundationLibraryInitFn init;
    FoundationLibraryResetFn reset;
    FoundationLibraryProcessFn process;
    FoundationLibraryLaneContract lane_contract;
    const FoundationLibraryCalibrationDescriptor *calibration;
} FoundationLibraryEffect;

static inline int32_t foundation_library_clamp_audio(int64_t value)
{
    if (value < -((int64_t)FOUNDATION_LIBRARY_AUDIO_MAX) - 1)
        return -((int32_t)FOUNDATION_LIBRARY_AUDIO_MAX) - 1;
    if (value > FOUNDATION_LIBRARY_AUDIO_MAX)
        return FOUNDATION_LIBRARY_AUDIO_MAX;
    return (int32_t)value;
}

static inline int32_t foundation_library_clamp_parameter(
    const FoundationLibraryParameter *parameter, int32_t value)
{
    if (!parameter)
        return value;
    if (value < parameter->minimum)
        return parameter->minimum;
    if (value > parameter->maximum)
        return parameter->maximum;
    return value;
}

static inline int32_t foundation_library_clamp_calibration_parameter(
    const FoundationLibraryCalibrationParameter *parameter, int32_t value)
{
    if (!parameter)
        return value;
    if (value < parameter->minimum)
        return parameter->minimum;
    if (value > parameter->maximum)
        return parameter->maximum;
    return value;
}

/* Multiply a bounded signed sample by a non-negative Q16 fraction without
 * requiring a target 64-bit runtime helper. */
static inline int32_t foundation_library_mul_q16(
    int32_t value, uint32_t fraction)
{
    int negative = value < 0;
    uint32_t magnitude = negative
        ? (uint32_t)(-(value + 1)) + 1u : (uint32_t)value;
    uint32_t product = (magnitude >> 16) * fraction
        + (((magnitude & 0xFFFFu) * (fraction & 0xFFFFu)) >> 16)
        + (magnitude & 0xFFFFu) * (fraction >> 16);

    return negative ? -(int32_t)product : (int32_t)product;
}

#endif

