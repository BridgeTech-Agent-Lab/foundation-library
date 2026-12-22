/* SPDX-License-Identifier: MPL-2.0 */
#ifndef FOUNDATION_LIBRARY_EFFECT_FIXTURE_H
#define FOUNDATION_LIBRARY_EFFECT_FIXTURE_H

#include <assert.h>
#include <stdint.h>

#include "foundation_library/effect.h"

enum { FOUNDATION_LIBRARY_FIXTURE_FRAMES = 16u };

typedef struct {
    int32_t left[FOUNDATION_LIBRARY_FIXTURE_FRAMES];
    int32_t right[FOUNDATION_LIBRARY_FIXTURE_FRAMES];
} FoundationLibraryStereoFixture;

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
