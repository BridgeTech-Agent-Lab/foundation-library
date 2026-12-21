/* SPDX-License-Identifier: MPL-2.0 */
#include <assert.h>
#include <stdint.h>

#include "foundation_library/bitcrusher.h"

static void test_defaults_and_silence(void)
{
    FoundationLibraryBitCrusher crusher;
    int32_t left[4] = {0, 0, 0, 0};
    int32_t right[4] = {0, 0, 0, 0};

    foundation_library_bitcrusher_init(&crusher, 48000u);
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
    foundation_library_bitcrusher_process(&crusher, left, right, 2u);
    assert(left[0] == 65536);
    assert(left[1] == -65536);
    assert(right[0] == -65536);
    assert(right[1] == 65536);
}

static void test_low_bit_quantization_is_audible(void)
{
    static const uint8_t bits[] = {1u, 2u, 3u, 4u};
    static const int32_t first_level[] = {
        0x007FFFFF, 0x00400000, 0x00200000, 0x00100000
    };

    for (uint32_t index = 0; index < 4u; ++index) {
        int32_t positive =
            foundation_library_bitcrusher_quantize(100000, bits[index]);
        int32_t negative =
            foundation_library_bitcrusher_quantize(-100000, bits[index]);
        assert(positive == first_level[index]);
        assert(negative == -first_level[index] ||
               (bits[index] == 1u && negative == -0x00800000));
        assert(positive > 0);
        assert(negative < 0);
    }
    assert(foundation_library_bitcrusher_quantize(0, 1u) == 0);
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
    assert(foundation_library_bitcrusher_parameters[1].initial == 1);
    assert(foundation_library_bitcrusher_parameters[2].initial == 127);
    assert(foundation_library_bitcrusher_parameters[3].initial == 127);
}

int main(void)
{
    assert(foundation_library_bitcrusher_effect.parameter_count == 4u);
    test_defaults_and_silence();
    test_quantization_and_stereo_lanes();
    test_low_bit_quantization_is_audible();
    test_rate_reduction_and_reset();
    test_mix_level_and_descriptor();
    return 0;
}

