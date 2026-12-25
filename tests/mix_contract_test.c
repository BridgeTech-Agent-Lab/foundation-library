/* SPDX-License-Identifier: MPL-2.0 */
#include <assert.h>
#include <stdint.h>
#include <string.h>

#include "foundation_library/bitcrusher.h"
#include "foundation_library/bassballs.h"
#include "foundation_library/germanium_od.h"
#include "foundation_library/killer_bee_filter.h"
#include "foundation_library/tremolo.h"

static const FoundationLibraryParameter *find_parameter(
    const FoundationLibraryEffect *effect, const char *name)
{
    for (uint8_t index = 0u; index < effect->parameter_count; ++index) {
        if (strcmp(effect->parameters[index].name, name) == 0)
            return &effect->parameters[index];
    }
    return 0;
}

static void assert_full_wet_mix(const FoundationLibraryEffect *effect)
{
    const FoundationLibraryParameter *mix = find_parameter(effect, "MIX");

    assert(mix != 0);
    assert(mix->minimum == (int32_t)FOUNDATION_LIBRARY_MIX_DRY);
    assert(mix->maximum == (int32_t)FOUNDATION_LIBRARY_MIX_FULL);
    assert(mix->initial == (int32_t)FOUNDATION_LIBRARY_MIX_FULL);
}

static void assert_no_public_mix(const FoundationLibraryEffect *effect)
{
    assert(find_parameter(effect, "MIX") == 0);
    assert(effect->calibration == 0);
}

static void assert_mix_calibration(
    const FoundationLibraryEffect *effect)
{
    const FoundationLibraryCalibrationDescriptor *calibration =
        effect->calibration;
    const FoundationLibraryCalibrationParameter *mix;

    assert(calibration != 0);
    assert(calibration->parameter_count == 1u);
    mix = &calibration->parameters[0];
    assert(strcmp(mix->id, "mix") == 0);
    assert(strcmp(mix->name, "MIX") == 0);
    assert(mix->minimum == (int32_t)FOUNDATION_LIBRARY_MIX_DRY);
    assert(mix->maximum == (int32_t)FOUNDATION_LIBRARY_MIX_FULL);
    assert(mix->initial == (int32_t)FOUNDATION_LIBRARY_MIX_FULL);
    assert(foundation_library_clamp_calibration_parameter(
               mix, -1) == (int32_t)FOUNDATION_LIBRARY_MIX_DRY);
    assert(foundation_library_clamp_calibration_parameter(
               mix, 128) == (int32_t)FOUNDATION_LIBRARY_MIX_FULL);
}

static void test_mix_trimpot_reset(void)
{
    FoundationLibraryBitCrusher crusher;
    FoundationLibraryGermaniumOd od;
    FoundationLibraryTremolo tremolo;
    FoundationLibraryKillerBeeFilter filter;

    foundation_library_bitcrusher_init(&crusher, 44100u);
    crusher.mix = FOUNDATION_LIBRARY_MIX_DRY;
    foundation_library_bitcrusher_reset(&crusher);
    assert(crusher.mix == FOUNDATION_LIBRARY_MIX_FULL);

    foundation_library_germanium_od_init(&od, 44100u);
    od.mix = FOUNDATION_LIBRARY_MIX_DRY;
    foundation_library_germanium_od_reset(&od);
    assert(od.mix == FOUNDATION_LIBRARY_MIX_FULL);

    foundation_library_tremolo_init(&tremolo, 44100u);
    tremolo.mix = FOUNDATION_LIBRARY_MIX_DRY;
    foundation_library_tremolo_reset(&tremolo);
    assert(tremolo.mix == FOUNDATION_LIBRARY_MIX_FULL);

    foundation_library_killer_bee_filter_init(&filter, 44100u);
    filter.mix = FOUNDATION_LIBRARY_MIX_DRY;
    foundation_library_killer_bee_filter_reset(&filter);
    assert(filter.mix == FOUNDATION_LIBRARY_MIX_FULL);
}

int main(void)
{
    assert_full_wet_mix(&foundation_library_bitcrusher_effect);
    assert_full_wet_mix(&foundation_library_tremolo_effect);
    assert_full_wet_mix(&foundation_library_killer_bee_filter_effect);
    assert_mix_calibration(&foundation_library_bitcrusher_effect);
    assert_mix_calibration(&foundation_library_tremolo_effect);
    assert_mix_calibration(&foundation_library_killer_bee_filter_effect);
    test_mix_trimpot_reset();

    /* This module currently has no public wet/dry control. It remains a
     * full-wet processor at its effect boundary; products own bypass. */
    assert_no_public_mix(&foundation_library_bassballs_effect);
    assert_mix_calibration(&foundation_library_germanium_od_effect);
    return 0;
}
