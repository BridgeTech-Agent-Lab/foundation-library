/* SPDX-License-Identifier: MPL-2.0 */
#include <assert.h>
#include <stdint.h>

#include "foundation_library/bitcrusher.h"
#include "effect_fixture.h"

static void test_defaults_and_silence(void)
{
    FoundationLibraryBitCrusher crusher;
    int32_t left[4] = {0, 0, 0, 0};
    int32_t right[4] = {0, 0, 0, 0};

    foundation_library_bitcrusher_init(&crusher, 48000u);
    assert(crusher.bits == 8u);
    assert(crusher.sample_hold == 24u);
    foundation_library_bitcrusher_process(&crusher, left, right, 4u);
    for (uint32_t index = 0; index < 4u; ++index) {
        assert(left[index] == 0);
        assert(right[index] == 0);
    }
}

static void test_quantization_and_stereo_lanes(void)
{
    FoundationLibraryBitCrusher crusher;
    int32_t left[2] = {12345, -12345};
    int32_t right[2] = {-54321, 54321};

    foundation_library_bitcrusher_init(&crusher, 48000u);
    crusher.bits = 8u;
    crusher.sample_hold = 1u;
    foundation_library_bitcrusher_process(&crusher, left, right, 2u);
    assert(left[0] > 0);
    assert(left[1] < 0);
    assert(right[0] < 0);
    assert(right[1] > 0);
    assert(crusher.range_peak >= 54321u);
}

static void test_range_staging_low_bits_and_saturation(void)
{
    FoundationLibraryBitCrusher crusher;

    for (uint8_t bits = 1u; bits <= 4u; ++bits) {
        int32_t left[1] = {100000};
        int32_t right[1] = {-100000};

        foundation_library_bitcrusher_init(&crusher, 48000u);
        crusher.bits = bits;
        foundation_library_bitcrusher_process(&crusher, left, right, 1u);
        assert(left[0] > 0);
        assert(right[0] < 0);
        assert(left[0] <= FOUNDATION_LIBRARY_AUDIO_MAX);
        assert(right[0] >= -((int32_t)FOUNDATION_LIBRARY_AUDIO_MAX) - 1);
    }

    foundation_library_bitcrusher_init(&crusher, 48000u);
    crusher.bits = 1u;
    {
        int32_t left[1] = {FOUNDATION_LIBRARY_AUDIO_MAX};
        int32_t right[1] = {
            -((int32_t)FOUNDATION_LIBRARY_AUDIO_MAX) - 1};

        foundation_library_bitcrusher_process(&crusher, left, right, 1u);
        assert(left[0] <= FOUNDATION_LIBRARY_AUDIO_MAX);
        assert(right[0] >= -((int32_t)FOUNDATION_LIBRARY_AUDIO_MAX) - 1);
    }
}

static void test_rate_reduction_and_reset(void)
{
    FoundationLibraryBitCrusher crusher;
    int32_t left[4] = {1000, 2000, 3000, 4000};
    int32_t right[4] = {-1000, -2000, -3000, -4000};

    foundation_library_bitcrusher_init(&crusher, 48000u);
    crusher.bits = 24u;
    crusher.sample_hold = 2u;
    foundation_library_bitcrusher_process(&crusher, left, right, 4u);
    assert(left[0] == left[1]);
    assert(left[2] == left[3]);
    assert(right[0] == right[1]);
    assert(right[2] == right[3]);
    foundation_library_bitcrusher_reset(&crusher);
    assert(crusher.hold_phase == 0u);
    assert(crusher.held_left == 0);
    assert(crusher.held_right == 0);
    assert(crusher.range_peak == 0u);
}

static void test_mix_level_and_descriptor(void)
{
    FoundationLibraryBitCrusher crusher;
    int32_t left[1] = {100000};
    int32_t right[1] = {-100000};

    foundation_library_bitcrusher_init(&crusher, 48000u);
    crusher.bits = 1u;
    crusher.mix = 0u;
    foundation_library_bitcrusher_process(&crusher, left, right, 1u);
    assert(left[0] == 100000);
    assert(right[0] == -100000);

    crusher.mix = 127u;
    crusher.level = 0u;
    foundation_library_bitcrusher_reset(&crusher);
    foundation_library_bitcrusher_process(&crusher, left, right, 1u);
    assert(left[0] == 0);
    assert(right[0] == 0);

    assert(foundation_library_bitcrusher_effect.parameter_count == 4u);
    assert(foundation_library_bitcrusher_parameters[0].initial == 8);
    assert(foundation_library_bitcrusher_parameters[1].initial == 24);
    assert(foundation_library_bitcrusher_parameters[2].initial == 127);
    assert(foundation_library_bitcrusher_parameters[3].initial == 127);
}

static void test_shared_fixtures(void)
{
    FoundationLibraryStereoFixture input;
    FoundationLibraryStereoFixture bypass;
    FoundationLibraryStereoFixture before;
    FoundationLibraryStereoFixture after;
    FoundationLibraryStereoFixture isolation;
    FoundationLibraryBitCrusher crusher;

    assert(foundation_library_bitcrusher_effect.lane_contract
        == FOUNDATION_LIBRARY_LANES_NO_CROSS_MIX);
    foundation_library_fixture_signal(&input);
    foundation_library_fixture_copy(&bypass, &input);
    foundation_library_fixture_assert_bypass(&input, &bypass);

    foundation_library_bitcrusher_init(&crusher, 48000u);
    crusher.bits = 24u;
    crusher.sample_hold = 1u;
    foundation_library_fixture_copy(&before, &input);
    foundation_library_bitcrusher_process(
        &crusher, before.left, before.right,
        FOUNDATION_LIBRARY_FIXTURE_FRAMES);
    foundation_library_fixture_assert_bounded(&before);

    foundation_library_bitcrusher_reset(&crusher);
    crusher.bits = 24u;
    crusher.sample_hold = 1u;
    crusher.level = 0u;
    foundation_library_fixture_copy(&after, &input);
    foundation_library_bitcrusher_process(
        &crusher, after.left, after.right,
        FOUNDATION_LIBRARY_FIXTURE_FRAMES);
    foundation_library_fixture_assert_changed(&before, &after);

    foundation_library_bitcrusher_reset(&crusher);
    crusher.bits = 1u;
    crusher.sample_hold = 1u;
    crusher.level = 127u;
    foundation_library_fixture_copy(&after, &input);
    foundation_library_bitcrusher_process(
        &crusher, after.left, after.right,
        FOUNDATION_LIBRARY_FIXTURE_FRAMES);
    foundation_library_fixture_assert_changed(&before, &after);

    foundation_library_fixture_zero(&isolation);
    for (uint32_t index = 0; index < FOUNDATION_LIBRARY_FIXTURE_FRAMES; ++index)
        isolation.left[index] = input.left[index];
    foundation_library_bitcrusher_reset(&crusher);
    crusher.bits = 24u;
    crusher.sample_hold = 1u;
    foundation_library_bitcrusher_process(
        &crusher, isolation.left, isolation.right,
        FOUNDATION_LIBRARY_FIXTURE_FRAMES);
    foundation_library_fixture_assert_no_cross_mix(&isolation);
}

int main(void)
{
    assert(foundation_library_bitcrusher_effect.parameter_count == 4u);
    test_defaults_and_silence();
    test_quantization_and_stereo_lanes();
    test_range_staging_low_bits_and_saturation();
    test_rate_reduction_and_reset();
    test_mix_level_and_descriptor();
    test_shared_fixtures();
    return 0;
}

