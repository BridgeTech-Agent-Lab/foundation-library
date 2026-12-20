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
    assert(left[0] != 12345);
    assert(left[1] != -12345);
    assert(right[0] != -54321);
    assert(right[1] != 54321);
    assert(left[0] != right[0]);
}

static void test_rate_reduction_and_reset(void)
{
    FoundationLibraryBitCrusher crusher;
    int32_t left[4] = {1000, 2000, 3000, 4000};
    int32_t right[4] = {-1000, -2000, -3000, -4000};

    foundation_library_bitcrusher_init(&crusher, 48000u);
    crusher.bits = 24u;
    crusher.rate = 2u;
    foundation_library_bitcrusher_process(&crusher, left, right, 4u);
    assert(left[0] == left[1]);
    assert(left[2] == left[3]);
    assert(right[0] == right[1]);
    assert(right[2] == right[3]);
    foundation_library_bitcrusher_reset(&crusher);
    assert(crusher.hold == 0u);
    assert(crusher.held_left == 0);
    assert(crusher.held_right == 0);
}

int main(void)
{
    assert(foundation_library_bitcrusher_effect.parameter_count == 2u);
    test_defaults_and_silence();
    test_quantization_and_stereo_lanes();
    test_rate_reduction_and_reset();
    return 0;
}

