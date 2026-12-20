/* SPDX-License-Identifier: MPL-2.0 */
#include <assert.h>
#include <stdint.h>

#include "foundation_library/germanium_od.h"

static void test_defaults_and_bypass_reference(void)
{
    FoundationLibraryGermaniumOd od;
    int32_t left[2] = {100000, -100000};
    int32_t right[2] = {-100000, 100000};

    foundation_library_germanium_od_init(&od, 44100u);
    foundation_library_germanium_od_process(&od, left, right, 2u);
    assert(left[0] == 100000 && left[1] == -100000);
    assert(right[0] == -100000 && right[1] == 100000);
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

int main(void)
{
    assert(foundation_library_germanium_od_effect.parameter_count == 3u);
    assert(foundation_library_germanium_od_parameters[1].initial == 64);
    test_defaults_and_bypass_reference();
    test_drive_and_bias_are_finite();
    return 0;
}
