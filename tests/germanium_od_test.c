/* SPDX-License-Identifier: MPL-2.0 */
#include <assert.h>
#include <stdint.h>

#include "foundation_library/germanium_od.h"
#include "effect_fixture.h"

static void test_defaults_preserve_full_scale_reference(void)
{
    FoundationLibraryGermaniumOd od;
    int32_t left[2] = {5800000, -5800000};
    int32_t right[2] = {-5800000, 5800000};

    foundation_library_germanium_od_init(&od, 44100u);
    od.gain = 0u;
    od.bias = 64u;
    od.volts = 127u;
    foundation_library_germanium_od_process(&od, left, right, 2u);
    assert(left[0] == 5800000 && left[1] == -5800000);
    assert(right[0] == -5800000 && right[1] == 5800000);
}

static void test_mix_endpoints(void)
{
    FoundationLibraryGermaniumOd od;
    int32_t left[1] = {5800000};
    int32_t right[1] = {-5800000};

    foundation_library_germanium_od_init(&od, 44100u);
    od.mix = FOUNDATION_LIBRARY_MIX_DRY;
    foundation_library_germanium_od_process(&od, left, right, 1u);
    assert(left[0] == 5800000);
    assert(right[0] == -5800000);
}

static void test_drive_and_bias_are_finite(void)
{
    FoundationLibraryGermaniumOd od;
    int32_t left[2] = {7000000, -7000000};
    int32_t right[2] = {-7000000, 7000000};

    foundation_library_germanium_od_init(&od, 44100u);
    od.gain = 127u;
    od.bias = 127u;
    od.volts = 0u;
    foundation_library_germanium_od_process(&od, left, right, 2u);
    for (uint32_t index = 0; index < 2u; ++index) {
        assert(left[index] >= -8388608 && left[index] <= 8388607);
        assert(right[index] >= -8388608 && right[index] <= 8388607);
    }
    assert(left[0] != 0 || right[0] != 0);
}

static void test_volts_controls_headroom(void)
{
    FoundationLibraryGermaniumOd od;
    int32_t left[1] = {5800000};
    int32_t right[1] = {5800000};

    foundation_library_germanium_od_init(&od, 44100u);
    od.gain = 0u;
    od.bias = 64u;
    od.volts = 0u;
    foundation_library_germanium_od_process(&od, left, right, 1u);
    assert(left[0] < 5800000);
    assert(left[0] > 0);

    foundation_library_germanium_od_init(&od, 44100u);
    left[0] = 5800000;
    right[0] = 5800000;
    od.gain = 0u;
    od.bias = 64u;
    od.volts = 127u;
    foundation_library_germanium_od_process(&od, left, right, 1u);
    assert(left[0] == 5800000);
}

static void test_low_gain_does_not_hit_output_rail(void)
{
    FoundationLibraryGermaniumOd od;
    int32_t left[1] = {5800000};
    int32_t right[1] = {5800000};

    foundation_library_germanium_od_init(&od, 44100u);
    od.bias = 64u;
    od.volts = 127u;
    od.gain = 19u;
    foundation_library_germanium_od_process(&od, left, right, 1u);
    assert(left[0] > 5800000);
    assert(left[0] < FOUNDATION_LIBRARY_AUDIO_MAX);
    assert(right[0] == left[0]);
}

static void test_shared_fixtures(void)
{
    FoundationLibraryStereoFixture input;
    FoundationLibraryStereoFixture bypass;
    FoundationLibraryStereoFixture before;
    FoundationLibraryStereoFixture after;
    FoundationLibraryStereoFixture isolation;
    FoundationLibraryGermaniumOd od;

    assert(foundation_library_germanium_od_effect.lane_contract
        == FOUNDATION_LIBRARY_LANES_NO_CROSS_MIX);
    foundation_library_fixture_signal(&input);
    foundation_library_fixture_copy(&bypass, &input);
    foundation_library_fixture_assert_bypass(&input, &bypass);

    foundation_library_germanium_od_init(&od, 44100u);
    od.gain = 0u;
    od.bias = 64u;
    od.volts = 127u;
    foundation_library_fixture_copy(&before, &input);
    foundation_library_germanium_od_process(
        &od, before.left, before.right,
        FOUNDATION_LIBRARY_FIXTURE_FRAMES);
    foundation_library_fixture_assert_bounded(&before);

    foundation_library_germanium_od_reset(&od);
    od.gain = 127u;
    od.bias = 64u;
    od.volts = 127u;
    foundation_library_fixture_copy(&after, &input);
    foundation_library_germanium_od_process(
        &od, after.left, after.right,
        FOUNDATION_LIBRARY_FIXTURE_FRAMES);
    foundation_library_fixture_assert_changed(&before, &after);

    foundation_library_germanium_od_reset(&od);
    od.gain = 0u;
    od.bias = 0u;
    od.volts = 127u;
    foundation_library_fixture_copy(&after, &input);
    foundation_library_germanium_od_process(
        &od, after.left, after.right,
        FOUNDATION_LIBRARY_FIXTURE_FRAMES);
    foundation_library_fixture_assert_changed(&before, &after);

    foundation_library_fixture_zero(&isolation);
    for (uint32_t index = 0; index < FOUNDATION_LIBRARY_FIXTURE_FRAMES; ++index)
        isolation.left[index] = input.left[index];
    foundation_library_germanium_od_reset(&od);
    od.gain = 0u;
    od.bias = 64u;
    od.volts = 127u;
    foundation_library_germanium_od_process(
        &od, isolation.left, isolation.right,
        FOUNDATION_LIBRARY_FIXTURE_FRAMES);
    foundation_library_fixture_assert_no_cross_mix(&isolation);
}

int main(void)
{
    assert(foundation_library_germanium_od_effect.parameter_count == 3u);
    assert(foundation_library_germanium_od_parameters[0].initial == 110);
    assert(foundation_library_germanium_od_parameters[1].initial == 24);
    assert(foundation_library_germanium_od_parameters[2].initial == 8);
    test_defaults_preserve_full_scale_reference();
    test_mix_endpoints();
    test_drive_and_bias_are_finite();
    test_volts_controls_headroom();
    test_low_gain_does_not_hit_output_rail();
    test_shared_fixtures();
    return 0;
}
