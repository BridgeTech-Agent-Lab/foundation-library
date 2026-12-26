/* SPDX-License-Identifier: MPL-2.0 */
#include <assert.h>
#include <stdint.h>

#include "foundation_library/rad_bone.h"
#include "effect_fixture.h"

static void fill_input(int32_t *left, int32_t *right, uint32_t frames)
{
    for (uint32_t index = 0u; index < frames; ++index) {
        left[index] = 2500000 + (int32_t)((index * 7919u) % 900000u);
        right[index] = -1800000 - (int32_t)((index * 3571u) % 700000u);
    }
}

static void test_contract_and_defaults(void)
{
    FoundationLibraryRadBone phaser;

    assert(foundation_library_rad_bone_effect.parameter_count == 4u);
    assert(foundation_library_rad_bone_effect.lane_contract
        == FOUNDATION_LIBRARY_LANES_NO_CROSS_MIX);
    assert(foundation_library_rad_bone_effect.calibration != 0);
    assert(foundation_library_rad_bone_effect.calibration->parameter_count
        == 1u);
    assert(foundation_library_rad_bone_effect.parameters
        [FOUNDATION_LIBRARY_RAD_BONE_PARAM_FEEDBACK].maximum == 96);
    foundation_library_rad_bone_init(&phaser, 48000u);
    assert(phaser.rate == 64u);
    assert(phaser.feedback == 32u);
    assert(phaser.shift == 64u);
    assert(phaser.mode == FOUNDATION_LIBRARY_RAD_BONE_MODE_AUTO);
    assert(phaser.phase_mix == 64u);
    assert(foundation_library_rad_bone_rate_hundredths(0u)
        == FOUNDATION_LIBRARY_RAD_BONE_MIN_RATE_HUNDREDTHS);
    assert(foundation_library_rad_bone_rate_hundredths(64u) == 155u);
    assert(foundation_library_rad_bone_rate_hundredths(127u)
        == FOUNDATION_LIBRARY_RAD_BONE_MAX_RATE_HUNDREDTHS);
    assert(foundation_library_rad_bone_rate_hundredths(32u) == 35u);
    assert(foundation_library_rad_bone_rate_hundredths(96u) == 282u);
    assert(foundation_library_rad_bone_rate_hundredths(127u)
        - foundation_library_rad_bone_rate_hundredths(96u)
        > foundation_library_rad_bone_rate_hundredths(96u)
        - foundation_library_rad_bone_rate_hundredths(64u));
    assert(foundation_library_rad_bone_rate_hundredths(64u) < 300u);
    assert(foundation_library_rad_bone_phase_increment(48000u, 0u) > 0u);
    assert(foundation_library_rad_bone_phase_increment(48000u, 127u)
        > foundation_library_rad_bone_phase_increment(48000u, 0u));
    assert(foundation_library_rad_bone_manual_control(0u) == 0u);
    assert(foundation_library_rad_bone_manual_control(32u)
        == (32u * 65535u) / 127u);
    assert(foundation_library_rad_bone_manual_control(64u)
        == (64u * 65535u) / 127u);
    assert(foundation_library_rad_bone_manual_control(96u)
        == (96u * 65535u) / 127u);
    assert(foundation_library_rad_bone_manual_control(127u) == 65535u);
}

static void test_bounded_output_and_lane_isolation(void)
{
    FoundationLibraryRadBone phaser;
    int32_t left[1024];
    int32_t right[1024];
    int right_changed = 0;

    for (uint32_t index = 0u; index < 1024u; ++index) {
        left[index] = index == 0u ? 8388607 : -8388608;
        right[index] = 0;
    }
    foundation_library_rad_bone_init(&phaser, 48000u);
    phaser.feedback = 127u;
    phaser.phase_mix = 127u;
    foundation_library_rad_bone_process(&phaser, left, right, 1024u);
    for (uint32_t index = 0u; index < 1024u; ++index) {
        assert(left[index] >= -8388608);
        assert(left[index] <= 8388607);
        assert(right[index] == 0);
        if (right[index] != 0)
            right_changed = 1;
    }
    assert(!right_changed);
}

static void test_controls_change_the_sound(void)
{
    FoundationLibraryRadBone auto_slow;
    FoundationLibraryRadBone auto_fast;
    FoundationLibraryRadBone manual_low;
    FoundationLibraryRadBone manual_high;
    int32_t slow_left[1024];
    int32_t slow_right[1024];
    int32_t fast_left[1024];
    int32_t fast_right[1024];
    int32_t low_left[1024];
    int32_t low_right[1024];
    int32_t high_left[1024];
    int32_t high_right[1024];
    uint32_t rate_difference = 0u;
    uint32_t shift_difference = 0u;

    foundation_library_rad_bone_init(&auto_slow, 48000u);
    foundation_library_rad_bone_init(&auto_fast, 48000u);
    foundation_library_rad_bone_init(&manual_low, 48000u);
    foundation_library_rad_bone_init(&manual_high, 48000u);
    auto_slow.rate = 0u;
    auto_fast.rate = 127u;
    manual_low.mode = FOUNDATION_LIBRARY_RAD_BONE_MODE_MANUAL;
    manual_high.mode = FOUNDATION_LIBRARY_RAD_BONE_MODE_MANUAL;
    manual_low.shift = 0u;
    manual_high.shift = 127u;
    fill_input(slow_left, slow_right, 1024u);
    fill_input(fast_left, fast_right, 1024u);
    fill_input(low_left, low_right, 1024u);
    fill_input(high_left, high_right, 1024u);
    foundation_library_rad_bone_process(
        &auto_slow, slow_left, slow_right, 1024u);
    foundation_library_rad_bone_process(
        &auto_fast, fast_left, fast_right, 1024u);
    foundation_library_rad_bone_process(
        &manual_low, low_left, low_right, 1024u);
    foundation_library_rad_bone_process(
        &manual_high, high_left, high_right, 1024u);
    for (uint32_t index = 0u; index < 1024u; ++index) {
        int32_t rate_delta = slow_left[index] - fast_left[index];
        int32_t shift_delta = low_left[index] - high_left[index];
        rate_difference += (uint32_t)(rate_delta < 0 ? -rate_delta
                                                      : rate_delta);
        shift_difference += (uint32_t)(shift_delta < 0 ? -shift_delta
                                                        : shift_delta);
    }
    assert(rate_difference > 1000u);
    assert(shift_difference > 1000u);
}

static void test_reset_is_deterministic(void)
{
    FoundationLibraryRadBone first;
    FoundationLibraryRadBone second;
    int32_t first_left[128];
    int32_t first_right[128];
    int32_t second_left[128];
    int32_t second_right[128];
    int32_t input_left[128];
    int32_t input_right[128];

    foundation_library_rad_bone_init(&first, 48000u);
    foundation_library_rad_bone_init(&second, 48000u);
    fill_input(input_left, input_right, 128u);
    for (uint32_t index = 0u; index < 128u; ++index) {
        first_left[index] = input_left[index];
        first_right[index] = input_right[index];
        second_left[index] = input_left[index];
        second_right[index] = input_right[index];
    }
    foundation_library_rad_bone_process(&first, first_left, first_right, 128u);
    foundation_library_rad_bone_reset(&first);
    for (uint32_t index = 0u; index < 128u; ++index) {
        first_left[index] = input_left[index];
        first_right[index] = input_right[index];
    }
    foundation_library_rad_bone_process(&first, first_left, first_right, 128u);
    foundation_library_rad_bone_process(
        &second, second_left, second_right, 128u);
    for (uint32_t index = 0u; index < 128u; ++index) {
        assert(first_left[index] == second_left[index]);
        assert(first_right[index] == second_right[index]);
    }
}

static void test_phase_mix_endpoints_and_long_run_stability(void)
{
    FoundationLibraryRadBone dry;
    FoundationLibraryRadBone wet;
    FoundationLibraryRadBone extreme;
    int32_t dry_left[256];
    int32_t dry_right[256];
    int32_t wet_left[256];
    int32_t wet_right[256];
    uint32_t changed = 0u;
    int32_t maximum = 0;

    foundation_library_rad_bone_init(&dry, 48000u);
    foundation_library_rad_bone_init(&wet, 48000u);
    foundation_library_rad_bone_init(&extreme, 96000u);
    dry.phase_mix = 0u;
    wet.phase_mix = 127u;
    extreme.rate = 127u;
    extreme.feedback = 127u;
    extreme.phase_mix = 127u;
    for (uint32_t index = 0u; index < 256u; ++index) {
        int32_t left = 2400000 + (int32_t)((index * 19001u) % 1300000u);
        int32_t right = -1700000 - (int32_t)((index * 12011u) % 1100000u);

        dry_left[index] = left;
        dry_right[index] = right;
        wet_left[index] = left;
        wet_right[index] = right;
    }
    foundation_library_rad_bone_process(
        &dry, dry_left, dry_right, 256u);
    foundation_library_rad_bone_process(
        &wet, wet_left, wet_right, 256u);
    for (uint32_t index = 0u; index < 256u; ++index) {
        assert(dry_left[index] ==
               2400000 + (int32_t)((index * 19001u) % 1300000u));
        assert(dry_right[index] ==
               -1700000 - (int32_t)((index * 12011u) % 1100000u));
        if (wet_left[index] != dry_left[index]
            || wet_right[index] != dry_right[index])
            ++changed;
    }
    assert(changed > 0u);

    for (uint32_t index = 0u; index < 96000u; ++index) {
        int32_t left = index & 1u ? 8388607 : -8388608;
        int32_t right = index % 3u ? 5000000 : -5000000;
        int64_t left_magnitude;
        int64_t right_magnitude;

        foundation_library_rad_bone_process(
            &extreme, &left, &right, 1u);
        assert(left >= -8388608 && left <= 8388607);
        assert(right >= -8388608 && right <= 8388607);
        left_magnitude = left < 0 ? -(int64_t)left : left;
        right_magnitude = right < 0 ? -(int64_t)right : right;
        if (left_magnitude > maximum)
            maximum = (int32_t)left_magnitude;
        if (right_magnitude > maximum)
            maximum = (int32_t)right_magnitude;
    }
    assert(maximum <= 8388608);
}

int main(void)
{
    test_contract_and_defaults();
    test_bounded_output_and_lane_isolation();
    test_controls_change_the_sound();
    test_reset_is_deterministic();
    test_phase_mix_endpoints_and_long_run_stability();
    return 0;
}
