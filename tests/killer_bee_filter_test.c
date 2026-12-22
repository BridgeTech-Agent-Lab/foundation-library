/* SPDX-License-Identifier: MPL-2.0 */
#include <assert.h>
#include <stdint.h>

#include "foundation_library/killer_bee_filter.h"
#include "effect_fixture.h"

static void test_descriptor_and_defaults(void)
{
    FoundationLibraryKillerBeeFilter filter;

    assert(foundation_library_killer_bee_filter_effect.parameter_count == 4u);
    assert(foundation_library_killer_bee_filter_effect.lane_contract
        == FOUNDATION_LIBRARY_LANES_NO_CROSS_MIX);
    foundation_library_killer_bee_filter_init(&filter, 44100u);
    assert(filter.cutoff == 64u);
    assert(filter.q == 32u);
    assert(filter.mode == FOUNDATION_LIBRARY_KILLER_BEE_FILTER_MODE_LOW);
    assert(filter.mix == 127u);
}

static void test_mix_and_modes(void)
{
    FoundationLibraryKillerBeeFilter filter;
    FoundationLibraryStereoFixture dry;
    FoundationLibraryStereoFixture output;

    foundation_library_fixture_signal(&dry);
    foundation_library_fixture_copy(&output, &dry);
    foundation_library_killer_bee_filter_init(&filter, 44100u);
    filter.mix = 0u;
    foundation_library_killer_bee_filter_process(
        &filter, output.left, output.right,
        FOUNDATION_LIBRARY_FIXTURE_FRAMES);
    foundation_library_fixture_assert_bypass(&dry, &output);

    for (uint8_t mode = 0u; mode <= 3u; ++mode) {
        foundation_library_fixture_copy(&output, &dry);
        foundation_library_killer_bee_filter_init(&filter, 44100u);
        filter.mode = mode;
        foundation_library_killer_bee_filter_process(
            &filter, output.left, output.right,
            FOUNDATION_LIBRARY_FIXTURE_FRAMES);
        foundation_library_fixture_assert_bounded(&output);
        foundation_library_fixture_assert_changed(&dry, &output);
    }
}

static void test_cutoff_and_q_change_response(void)
{
    FoundationLibraryKillerBeeFilter filter;
    FoundationLibraryStereoFixture low_cutoff;
    FoundationLibraryStereoFixture high_cutoff;
    FoundationLibraryStereoFixture low_q;
    FoundationLibraryStereoFixture high_q;

    foundation_library_fixture_signal(&low_cutoff);
    foundation_library_fixture_copy(&high_cutoff, &low_cutoff);
    foundation_library_killer_bee_filter_init(&filter, 44100u);
    filter.cutoff = 8u;
    foundation_library_killer_bee_filter_process(
        &filter, low_cutoff.left, low_cutoff.right,
        FOUNDATION_LIBRARY_FIXTURE_FRAMES);
    foundation_library_killer_bee_filter_reset(&filter);
    filter.cutoff = 120u;
    foundation_library_killer_bee_filter_process(
        &filter, high_cutoff.left, high_cutoff.right,
        FOUNDATION_LIBRARY_FIXTURE_FRAMES);
    foundation_library_fixture_assert_changed(&low_cutoff, &high_cutoff);

    foundation_library_fixture_signal(&low_q);
    foundation_library_fixture_copy(&high_q, &low_q);
    foundation_library_killer_bee_filter_reset(&filter);
    filter.cutoff = 64u;
    filter.q = 0u;
    foundation_library_killer_bee_filter_process(
        &filter, low_q.left, low_q.right,
        FOUNDATION_LIBRARY_FIXTURE_FRAMES);
    foundation_library_killer_bee_filter_reset(&filter);
    filter.q = 127u;
    foundation_library_killer_bee_filter_process(
        &filter, high_q.left, high_q.right,
        FOUNDATION_LIBRARY_FIXTURE_FRAMES);
    foundation_library_fixture_assert_changed(&low_q, &high_q);
}

static void test_reset_and_lane_isolation(void)
{
    FoundationLibraryKillerBeeFilter filter;
    FoundationLibraryStereoFixture input;
    FoundationLibraryStereoFixture first;
    FoundationLibraryStereoFixture second;
    FoundationLibraryStereoFixture isolation;

    foundation_library_fixture_signal(&input);
    foundation_library_fixture_copy(&first, &input);
    foundation_library_killer_bee_filter_init(&filter, 44100u);
    foundation_library_killer_bee_filter_process(
        &filter, first.left, first.right,
        FOUNDATION_LIBRARY_FIXTURE_FRAMES);
    foundation_library_killer_bee_filter_reset(&filter);
    foundation_library_fixture_copy(&second, &input);
    foundation_library_killer_bee_filter_process(
        &filter, second.left, second.right,
        FOUNDATION_LIBRARY_FIXTURE_FRAMES);
    for (uint32_t index = 0u;
         index < FOUNDATION_LIBRARY_FIXTURE_FRAMES; ++index) {
        assert(first.left[index] == second.left[index]);
        assert(first.right[index] == second.right[index]);
    }

    foundation_library_fixture_zero(&isolation);
    for (uint32_t index = 0u;
         index < FOUNDATION_LIBRARY_FIXTURE_FRAMES; ++index)
        isolation.left[index] = input.left[index];
    foundation_library_killer_bee_filter_reset(&filter);
    foundation_library_killer_bee_filter_process(
        &filter, isolation.left, isolation.right,
        FOUNDATION_LIBRARY_FIXTURE_FRAMES);
    foundation_library_fixture_assert_no_cross_mix(&isolation);
}

static void test_extreme_settings_remain_bounded(void)
{
    FoundationLibraryKillerBeeFilter filter;
    int32_t left[512];
    int32_t right[512];

    foundation_library_killer_bee_filter_init(&filter, 48000u);
    filter.cutoff = 127u;
    filter.q = 127u;
    filter.mix = 127u;
    for (uint8_t mode = 0u; mode <= 3u; ++mode) {
        filter.mode = mode;
        foundation_library_killer_bee_filter_reset(&filter);
        for (uint32_t index = 0u; index < 512u; ++index) {
            left[index] = index & 1u ? -8388608 : 8388607;
            right[index] = index & 1u ? 8388607 : -8388608;
        }
        foundation_library_killer_bee_filter_process(
            &filter, left, right, 512u);
        for (uint32_t index = 0u; index < 512u; ++index) {
            assert(left[index] >= -8388608 && left[index] <= 8388607);
            assert(right[index] >= -8388608 && right[index] <= 8388607);
        }
    }
}

int main(void)
{
    test_descriptor_and_defaults();
    test_mix_and_modes();
    test_cutoff_and_q_change_response();
    test_reset_and_lane_isolation();
    test_extreme_settings_remain_bounded();
    return 0;
}
