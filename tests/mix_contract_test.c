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
}

int main(void)
{
    assert_full_wet_mix(&foundation_library_bitcrusher_effect);
    assert_full_wet_mix(&foundation_library_tremolo_effect);
    assert_full_wet_mix(&foundation_library_killer_bee_filter_effect);

    /* These modules currently have no public wet/dry control. They remain
     * full-wet processors at their effect boundary; products own bypass. */
    assert_no_public_mix(&foundation_library_bassballs_effect);
    assert_no_public_mix(&foundation_library_germanium_od_effect);
    return 0;
}
