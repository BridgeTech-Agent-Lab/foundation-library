/* SPDX-License-Identifier: MPL-2.0 */
#ifndef FOUNDATION_LIBRARY_EFFECT_H
#define FOUNDATION_LIBRARY_EFFECT_H

#include <stdint.h>

enum {
    FOUNDATION_LIBRARY_MAX_PARAMETERS = 4u,
    FOUNDATION_LIBRARY_AUDIO_BITS = 24u,
    FOUNDATION_LIBRARY_AUDIO_MAX = 0x7FFFFF
};

typedef struct {
    const char *name;
    const char *unit;
    int32_t minimum;
    int32_t maximum;
    int32_t initial;
} FoundationLibraryParameter;

typedef void (*FoundationLibraryInitFn)(void *state, uint32_t sample_rate);
typedef void (*FoundationLibraryResetFn)(void *state);
typedef void (*FoundationLibraryProcessFn)(
    void *state, int32_t *left, int32_t *right, uint32_t frames);

typedef struct {
    const char *id;
    const char *name;
    uint8_t parameter_count;
    const FoundationLibraryParameter *parameters;
    uint16_t state_bytes;
    FoundationLibraryInitFn init;
    FoundationLibraryResetFn reset;
    FoundationLibraryProcessFn process;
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

#endif

