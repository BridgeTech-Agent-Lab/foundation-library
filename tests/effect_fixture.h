/* SPDX-License-Identifier: MPL-2.0 */
#ifndef FOUNDATION_LIBRARY_EFFECT_FIXTURE_H
#define FOUNDATION_LIBRARY_EFFECT_FIXTURE_H

#include <assert.h>
#include <stdint.h>

#include "foundation_library/effect.h"

enum { FOUNDATION_LIBRARY_FIXTURE_FRAMES = 64u };

typedef struct {
    int32_t left[FOUNDATION_LIBRARY_FIXTURE_FRAMES];
    int32_t right[FOUNDATION_LIBRARY_FIXTURE_FRAMES];
} FoundationLibraryStereoFixture;

typedef struct {
    int32_t minimum;
    int32_t maximum;
    int32_t peak;
    int32_t mean;
    int32_t rms;
    int32_t peak_to_peak;
    uint32_t clipped;
} FoundationLibraryAudioStats;

static inline void foundation_library_fixture_signal(
    FoundationLibraryStereoFixture *fixture)
{
    for (uint32_t index = 0; index < FOUNDATION_LIBRARY_FIXTURE_FRAMES; ++index) {
        fixture->left[index] = 5000000 + (int32_t)(index * 17000u);
        fixture->right[index] = -3500000 - (int32_t)(index * 13000u);
    }
}

static inline void foundation_library_fixture_zero(
    FoundationLibraryStereoFixture *fixture)
{
    for (uint32_t index = 0; index < FOUNDATION_LIBRARY_FIXTURE_FRAMES; ++index) {
        fixture->left[index] = 0;
        fixture->right[index] = 0;
    }
}

static inline void foundation_library_fixture_silence(
    FoundationLibraryStereoFixture *fixture)
{
    foundation_library_fixture_zero(fixture);
}

static inline int32_t foundation_library_fixture_scale_q15(
    int32_t amplitude, int32_t shape)
{
    int64_t value = (int64_t)amplitude * shape;
    return (int32_t)(value / 32767);
}

static inline uint32_t foundation_library_fixture_phase(
    uint32_t index, uint32_t period, uint32_t phase)
{
    if (period < 2u)
        period = 2u;
    return (index + phase) % period;
}

static inline int32_t foundation_library_fixture_square_sample(
    int32_t amplitude, uint32_t index, uint32_t period, uint32_t phase)
{
    uint32_t position = foundation_library_fixture_phase(index, period, phase);
    uint32_t half = period < 2u ? 1u : period / 2u;
    return position < half ? amplitude : -amplitude;
}

static inline int32_t foundation_library_fixture_triangle_sample(
    int32_t amplitude, uint32_t index, uint32_t period, uint32_t phase)
{
    uint32_t position = foundation_library_fixture_phase(index, period, phase);
    uint32_t half = period < 2u ? 1u : period / 2u;
    int64_t shape;

    if (position < half)
        shape = -32767 + (65534LL * position) / half;
    else
        shape = 32767 - (65534LL * (position - half)) / half;
    return foundation_library_fixture_scale_q15(amplitude, (int32_t)shape);
}

static inline int32_t foundation_library_fixture_sine_sample(
    int32_t amplitude, uint32_t index, uint32_t period, uint32_t phase)
{
    static const int16_t sine_q15[32] = {
        0, 6393, 12539, 18204, 23170, 27245, 30273, 32138,
        32767, 32138, 30273, 27245, 23170, 18204, 12539, 6393,
        0, -6393, -12539, -18204, -23170, -27245, -30273, -32138,
        -32767, -32138, -30273, -27245, -23170, -18204, -12539, -6393
    };
    uint32_t position = foundation_library_fixture_phase(index, period, phase);
    uint32_t table_index = (position * 32u) / period;
    return foundation_library_fixture_scale_q15(
        amplitude, sine_q15[table_index & 31u]);
}

static inline void foundation_library_fixture_square(
    FoundationLibraryStereoFixture *fixture, int32_t amplitude,
    uint32_t period, uint32_t left_phase, uint32_t right_phase)
{
    for (uint32_t index = 0u; index < FOUNDATION_LIBRARY_FIXTURE_FRAMES;
         ++index) {
        fixture->left[index] = foundation_library_fixture_square_sample(
            amplitude, index, period, left_phase);
        fixture->right[index] = foundation_library_fixture_square_sample(
            amplitude, index, period, right_phase);
    }
}

static inline void foundation_library_fixture_triangle(
    FoundationLibraryStereoFixture *fixture, int32_t amplitude,
    uint32_t period, uint32_t left_phase, uint32_t right_phase)
{
    for (uint32_t index = 0u; index < FOUNDATION_LIBRARY_FIXTURE_FRAMES;
         ++index) {
        fixture->left[index] = foundation_library_fixture_triangle_sample(
            amplitude, index, period, left_phase);
        fixture->right[index] = foundation_library_fixture_triangle_sample(
            amplitude, index, period, right_phase);
    }
}

static inline void foundation_library_fixture_sine(
    FoundationLibraryStereoFixture *fixture, int32_t amplitude,
    uint32_t period, uint32_t left_phase, uint32_t right_phase)
{
    for (uint32_t index = 0u; index < FOUNDATION_LIBRARY_FIXTURE_FRAMES;
         ++index) {
        fixture->left[index] = foundation_library_fixture_sine_sample(
            amplitude, index, period, left_phase);
        fixture->right[index] = foundation_library_fixture_sine_sample(
            amplitude, index, period, right_phase);
    }
}

static inline void foundation_library_fixture_impulse(
    FoundationLibraryStereoFixture *fixture, int32_t left_amplitude,
    int32_t right_amplitude)
{
    foundation_library_fixture_zero(fixture);
    fixture->left[0] = left_amplitude;
    fixture->right[0] = right_amplitude;
}

static inline void foundation_library_fixture_copy(
    FoundationLibraryStereoFixture *destination,
    const FoundationLibraryStereoFixture *source)
{
    for (uint32_t index = 0; index < FOUNDATION_LIBRARY_FIXTURE_FRAMES; ++index) {
        destination->left[index] = source->left[index];
        destination->right[index] = source->right[index];
    }
}

static inline void foundation_library_fixture_assert_bypass(
    const FoundationLibraryStereoFixture *input,
    const FoundationLibraryStereoFixture *output)
{
    for (uint32_t index = 0; index < FOUNDATION_LIBRARY_FIXTURE_FRAMES; ++index) {
        assert(output->left[index] == input->left[index]);
        assert(output->right[index] == input->right[index]);
    }
}

static inline void foundation_library_fixture_assert_bounded(
    const FoundationLibraryStereoFixture *fixture)
{
    for (uint32_t index = 0; index < FOUNDATION_LIBRARY_FIXTURE_FRAMES; ++index) {
        assert(fixture->left[index] >= -8388608);
        assert(fixture->left[index] <= 8388607);
        assert(fixture->right[index] >= -8388608);
        assert(fixture->right[index] <= 8388607);
    }
}

static inline int32_t foundation_library_fixture_peak(
    const int32_t *samples)
{
    int32_t peak = 0;
    for (uint32_t index = 0; index < FOUNDATION_LIBRARY_FIXTURE_FRAMES; ++index) {
        int64_t value = samples[index] < 0
            ? -(int64_t)samples[index] : (int64_t)samples[index];
        if (value > peak)
            peak = value > INT32_MAX ? INT32_MAX : (int32_t)value;
    }
    return peak;
}

static inline uint64_t foundation_library_fixture_isqrt(uint64_t value)
{
    uint64_t result = 0u;
    uint64_t bit = 1ULL << 62;

    while (bit > value)
        bit >>= 2;
    while (bit) {
        if (value >= result + bit) {
            value -= result + bit;
            result = (result >> 1) + bit;
        } else {
            result >>= 1;
        }
        bit >>= 2;
    }
    return result;
}

static inline FoundationLibraryAudioStats foundation_library_fixture_stats(
    const int32_t *samples, uint32_t frames)
{
    FoundationLibraryAudioStats stats = {0};
    int64_t sum = 0;
    uint64_t sum_squares = 0u;

    if (!frames)
        return stats;
    stats.minimum = samples[0];
    stats.maximum = samples[0];
    for (uint32_t index = 0u; index < frames; ++index) {
        int32_t sample = samples[index];
        int64_t magnitude = sample < 0
            ? -(int64_t)sample : (int64_t)sample;
        sum += sample;
        sum_squares += (uint64_t)(magnitude * magnitude);
        if (sample < stats.minimum)
            stats.minimum = sample;
        if (sample > stats.maximum)
            stats.maximum = sample;
        if (magnitude > stats.peak)
            stats.peak = magnitude > INT32_MAX
                ? INT32_MAX : (int32_t)magnitude;
        if (sample <= -((int32_t)FOUNDATION_LIBRARY_AUDIO_MAX) - 1
            || sample >= FOUNDATION_LIBRARY_AUDIO_MAX)
            ++stats.clipped;
    }
    stats.mean = (int32_t)(sum / (int64_t)frames);
    stats.rms = (int32_t)foundation_library_fixture_isqrt(
        sum_squares / frames);
    stats.peak_to_peak = stats.maximum - stats.minimum;
    return stats;
}

static inline int32_t foundation_library_fixture_correlation_q15(
    const int32_t *left, const int32_t *right, uint32_t frames)
{
    FoundationLibraryAudioStats left_stats =
        foundation_library_fixture_stats(left, frames);
    FoundationLibraryAudioStats right_stats =
        foundation_library_fixture_stats(right, frames);
    int64_t left_peak = 0;
    int64_t right_peak = 0;
    int64_t sum = 0;

    if (!frames)
        return 0;
    for (uint32_t index = 0u; index < frames; ++index) {
        int64_t left_delta = (int64_t)left[index] - left_stats.mean;
        int64_t right_delta = (int64_t)right[index] - right_stats.mean;
        int64_t left_magnitude = left_delta < 0
            ? -left_delta : left_delta;
        int64_t right_magnitude = right_delta < 0
            ? -right_delta : right_delta;
        if (left_magnitude > left_peak)
            left_peak = left_magnitude;
        if (right_magnitude > right_peak)
            right_peak = right_magnitude;
    }
    if (!left_peak || !right_peak)
        return 0;
    for (uint32_t index = 0u; index < frames; ++index) {
        int64_t left_delta = (int64_t)left[index] - left_stats.mean;
        int64_t right_delta = (int64_t)right[index] - right_stats.mean;
        int64_t left_normalized = (left_delta * 32767) / left_peak;
        int64_t right_normalized = (right_delta * 32767) / right_peak;
        sum += left_normalized * right_normalized;
    }
    sum /= frames;
    if (sum < -32767)
        return -32767;
    if (sum > 32767)
        return 32767;
    return (int32_t)sum;
}

static inline void foundation_library_fixture_assert_no_cross_mix(
    const FoundationLibraryStereoFixture *fixture)
{
    assert(foundation_library_fixture_peak(fixture->left) > 0);
    assert(foundation_library_fixture_peak(fixture->right) == 0);
}

static inline void foundation_library_fixture_assert_changed(
    const FoundationLibraryStereoFixture *before,
    const FoundationLibraryStereoFixture *after)
{
    int changed = 0;
    for (uint32_t index = 0; index < FOUNDATION_LIBRARY_FIXTURE_FRAMES; ++index) {
        if (before->left[index] != after->left[index]
            || before->right[index] != after->right[index]) {
            changed = 1;
            break;
        }
    }
    assert(changed);
}

#endif
