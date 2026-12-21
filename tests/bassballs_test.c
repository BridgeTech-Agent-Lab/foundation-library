/* SPDX-License-Identifier: MPL-2.0 */
#include <assert.h>
#include <stdint.h>

#include "foundation_library/bassballs.h"

static void test_silence_and_reset(void)
{
    FoundationLibraryBassBalls balls;
    int32_t left[8] = {0};
    int32_t right[8] = {0};

    foundation_library_bassballs_init(&balls, 44100u);
    foundation_library_bassballs_process(&balls, left, right, 8u);
    for (uint32_t index = 0; index < 8u; ++index) {
        assert(left[index] == 0);
        assert(right[index] == 0);
    }
    foundation_library_bassballs_reset(&balls);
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

int main(void)
{
    assert(foundation_library_bassballs_effect.parameter_count == 2u);
    assert(foundation_library_bassballs_parameters[0].initial == 75);
    assert(foundation_library_bassballs_parameters[1].initial == 1);
    test_silence_and_reset();
    test_dual_lane_response_and_distortion();
    return 0;
}
