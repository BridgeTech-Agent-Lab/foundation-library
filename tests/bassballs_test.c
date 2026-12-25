/* SPDX-License-Identifier: MPL-2.0 */
#include <assert.h>
#include <stdint.h>

#include "foundation_library/bassballs.h"
#include "effect_fixture.h"

static void test_silence_and_reset(void)
{
    FoundationLibraryBassBalls balls;
    int32_t left[8] = {0};
    int32_t right[8] = {0};

    foundation_library_bassballs_init(&balls, 44100u);
    assert(balls.mix == FOUNDATION_LIBRARY_MIX_FULL);
    foundation_library_bassballs_process(&balls, left, right, 8u);
    for (uint32_t index = 0; index < 8u; ++index) {
        assert(left[index] == 0);
        assert(right[index] == 0);
    }
    foundation_library_bassballs_reset(&balls);
    assert(balls.mix == FOUNDATION_LIBRARY_MIX_FULL);
    assert(balls.envelope[0] == 0u && balls.envelope[1] == 0u);
    assert(balls.low[0][0] == 0 && balls.band[1][1] == 0);
}

static void test_dual_lane_response_and_distortion(void)
{
    FoundationLibraryBassBalls balls;
    int32_t left[32] = {0};
    int32_t right[32] = {0};

    left[0] = 4000000;
    right[0] = -4000000;
    foundation_library_bassballs_init(&balls, 44100u);
    foundation_library_bassballs_process(&balls, left, right, 32u);
    for (uint32_t index = 0; index < 32u; ++index) {
        assert(left[index] >= -8388608 && left[index] <= 8388607);
        assert(right[index] >= -8388608 && right[index] <= 8388607);
    }
    assert(left[0] != right[0]);
    balls.distortion = 1u;
    foundation_library_bassballs_process(&balls, left, right, 32u);
}

static void test_shared_fixtures(void)
{
    FoundationLibraryStereoFixture input;
    FoundationLibraryStereoFixture bypass;
    FoundationLibraryStereoFixture before;
    FoundationLibraryStereoFixture after;
    FoundationLibraryStereoFixture isolation;
    FoundationLibraryBassBalls balls;

    assert(foundation_library_bassballs_effect.lane_contract
        == FOUNDATION_LIBRARY_LANES_NO_CROSS_MIX);
    foundation_library_fixture_signal(&input);
    foundation_library_fixture_copy(&bypass, &input);
    foundation_library_fixture_assert_bypass(&input, &bypass);

    foundation_library_bassballs_init(&balls, 44100u);
    balls.response = 0u;
    balls.distortion = 0u;
    foundation_library_fixture_copy(&before, &input);
    foundation_library_bassballs_process(
        &balls, before.left, before.right,
        FOUNDATION_LIBRARY_FIXTURE_FRAMES);
    foundation_library_fixture_assert_bounded(&before);

    foundation_library_bassballs_reset(&balls);
    balls.response = 127u;
    balls.distortion = 1u;
    foundation_library_fixture_copy(&after, &input);
    foundation_library_bassballs_process(
        &balls, after.left, after.right,
        FOUNDATION_LIBRARY_FIXTURE_FRAMES);
    foundation_library_fixture_assert_changed(&before, &after);

    foundation_library_bassballs_reset(&balls);
    balls.response = 127u;
    balls.distortion = 0u;
    foundation_library_fixture_copy(&after, &input);
    foundation_library_bassballs_process(
        &balls, after.left, after.right,
        FOUNDATION_LIBRARY_FIXTURE_FRAMES);
    foundation_library_fixture_assert_changed(&before, &after);

    foundation_library_bassballs_reset(&balls);
    balls.mix = FOUNDATION_LIBRARY_MIX_DRY;
    foundation_library_fixture_copy(&after, &input);
    foundation_library_bassballs_process(
        &balls, after.left, after.right,
        FOUNDATION_LIBRARY_FIXTURE_FRAMES);
    foundation_library_fixture_assert_bypass(&input, &after);

    foundation_library_fixture_zero(&isolation);
    for (uint32_t index = 0; index < FOUNDATION_LIBRARY_FIXTURE_FRAMES; ++index)
        isolation.left[index] = input.left[index];
    foundation_library_bassballs_reset(&balls);
    balls.response = 75u;
    balls.distortion = 1u;
    foundation_library_bassballs_process(
        &balls, isolation.left, isolation.right,
        FOUNDATION_LIBRARY_FIXTURE_FRAMES);
    foundation_library_fixture_assert_no_cross_mix(&isolation);
}

int main(void)
{
    assert(foundation_library_bassballs_effect.parameter_count == 2u);
    assert(foundation_library_bassballs_parameters[0].initial == 75);
    assert(foundation_library_bassballs_parameters[1].initial == 1);
    test_silence_and_reset();
    test_dual_lane_response_and_distortion();
    test_shared_fixtures();
    return 0;
}
