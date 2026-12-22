/* SPDX-License-Identifier: MPL-2.0 */
#include <assert.h>
#include <stdint.h>

#include "foundation_library/tremolo.h"
#include "effect_fixture.h"

static void test_contract_and_defaults(void)
{
    FoundationLibraryTremolo tremolo;

    assert(foundation_library_tremolo_effect.lane_contract
        == FOUNDATION_LIBRARY_LANES_LINKED);
    assert(foundation_library_tremolo_effect.parameter_count == 4u);
    foundation_library_tremolo_init(&tremolo, 44100u);
    assert(tremolo.rate == 32u);
    assert(tremolo.depth == 64u);
    assert(tremolo.mix == 127u);
    assert(tremolo.mode == FOUNDATION_LIBRARY_TREMOLO_MODE_MONO);
}

static void test_bypass_and_mix_endpoints(void)
{
    FoundationLibraryTremolo tremolo;
    int32_t left[2] = {3000000, -3000000};
    int32_t right[2] = {-2000000, 2000000};

    foundation_library_tremolo_init(&tremolo, 44100u);
    tremolo.depth = 127u;
    tremolo.mix = 0u;
    foundation_library_tremolo_process(&tremolo, left, right, 2u);
    assert(left[0] == 3000000 && left[1] == -3000000);
    assert(right[0] == -2000000 && right[1] == 2000000);
}

static void test_mono_tracks_both_lanes(void)
{
    FoundationLibraryTremolo tremolo;
    int32_t left[441] = {0};
    int32_t right[441] = {0};
    int changed = 0;

    for (uint32_t index = 0u; index < 441u; ++index) {
        left[index] = 5000000;
        right[index] = 5000000;
    }
    foundation_library_tremolo_init(&tremolo, 44100u);
    tremolo.rate = 127u;
    tremolo.depth = 127u;
    foundation_library_tremolo_process(&tremolo, left, right, 441u);
    for (uint32_t index = 0u; index < 441u; ++index) {
        assert(left[index] == right[index]);
        if (left[index] != 5000000)
            changed = 1;
    }
    assert(changed);
}

static void test_stereo_inverts_right_phase(void)
{
    FoundationLibraryTremolo tremolo;
    int32_t left[441] = {0};
    int32_t right[441] = {0};
    int different = 0;

    for (uint32_t index = 0u; index < 441u; ++index) {
        left[index] = 5000000;
        right[index] = 5000000;
    }
    foundation_library_tremolo_init(&tremolo, 44100u);
    tremolo.rate = 127u;
    tremolo.depth = 127u;
    tremolo.mode = FOUNDATION_LIBRARY_TREMOLO_MODE_STEREO;
    foundation_library_tremolo_process(&tremolo, left, right, 441u);
    for (uint32_t index = 0u; index < 441u; ++index) {
        if (left[index] != right[index])
            different = 1;
    }
    assert(different);
}

static void test_mode_transition_is_smoothed(void)
{
    FoundationLibraryTremolo tremolo;
    int32_t left[500] = {5000000};
    int32_t right[500] = {5000000};

    foundation_library_tremolo_init(&tremolo, 44100u);
    tremolo.rate = 127u;
    tremolo.depth = 127u;
    foundation_library_tremolo_process(&tremolo, left, right, 1u);
    tremolo.mode = FOUNDATION_LIBRARY_TREMOLO_MODE_STEREO;
    foundation_library_tremolo_process(&tremolo, left, right, 1u);
    assert(tremolo.mode_blend_q16 > 0u);
    assert(tremolo.mode_blend_q16 < 65536u);
    foundation_library_tremolo_process(&tremolo, left, right, 500u);
    assert(tremolo.mode_blend_q16 == 65536u);

    tremolo.mode = FOUNDATION_LIBRARY_TREMOLO_MODE_MONO;
    foundation_library_tremolo_process(&tremolo, left, right, 1u);
    assert(tremolo.mode_blend_q16 < 65536u);
    foundation_library_tremolo_process(&tremolo, left, right, 500u);
    assert(tremolo.mode_blend_q16 == 0u);
}

static void test_no_cross_mix_and_bounds(void)
{
    FoundationLibraryTremolo tremolo;
    FoundationLibraryStereoFixture fixture;

    foundation_library_fixture_signal(&fixture);
    foundation_library_tremolo_init(&tremolo, 44100u);
    tremolo.rate = 127u;
    tremolo.depth = 127u;
    tremolo.mode = FOUNDATION_LIBRARY_TREMOLO_MODE_STEREO;
    foundation_library_tremolo_process(
        &tremolo, fixture.left, fixture.right,
        FOUNDATION_LIBRARY_FIXTURE_FRAMES);
    foundation_library_fixture_assert_bounded(&fixture);

    foundation_library_fixture_zero(&fixture);
    fixture.left[0] = 4000000;
    foundation_library_tremolo_reset(&tremolo);
    foundation_library_tremolo_process(
        &tremolo, fixture.left, fixture.right,
        FOUNDATION_LIBRARY_FIXTURE_FRAMES);
    for (uint32_t index = 0u; index < FOUNDATION_LIBRARY_FIXTURE_FRAMES;
         ++index)
        assert(fixture.right[index] == 0);
}

int main(void)
{
    test_contract_and_defaults();
    test_bypass_and_mix_endpoints();
    test_mono_tracks_both_lanes();
    test_stereo_inverts_right_phase();
    test_mode_transition_is_smoothed();
    test_no_cross_mix_and_bounds();
    return 0;
}
