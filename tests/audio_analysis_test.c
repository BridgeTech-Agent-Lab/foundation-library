/* SPDX-License-Identifier: MPL-2.0 */
#include <assert.h>

#include "effect_fixture.h"

static void test_silence_and_impulse_stats(void)
{
    FoundationLibraryStereoFixture fixture;
    FoundationLibraryAudioStats stats;

    foundation_library_fixture_silence(&fixture);
    stats = foundation_library_fixture_stats(
        fixture.left, FOUNDATION_LIBRARY_FIXTURE_FRAMES);
    assert(stats.minimum == 0 && stats.maximum == 0);
    assert(stats.peak == 0 && stats.mean == 0 && stats.rms == 0);
    assert(stats.peak_to_peak == 0 && stats.clipped == 0u);

    foundation_library_fixture_impulse(&fixture, 4000000, -2000000);
    stats = foundation_library_fixture_stats(
        fixture.left, FOUNDATION_LIBRARY_FIXTURE_FRAMES);
    assert(stats.minimum == 0 && stats.maximum == 4000000);
    assert(stats.peak == 4000000 && stats.mean == 62500);
    assert(stats.rms == 500000 && stats.peak_to_peak == 4000000);
    assert(stats.clipped == 0u);
}

static void test_waveforms_and_phase_correlation(void)
{
    FoundationLibraryStereoFixture fixture;
    FoundationLibraryAudioStats stats;

    foundation_library_fixture_square(&fixture, 3000000, 8u, 0u, 4u);
    stats = foundation_library_fixture_stats(
        fixture.left, FOUNDATION_LIBRARY_FIXTURE_FRAMES);
    assert(stats.minimum == -3000000 && stats.maximum == 3000000);
    assert(stats.peak == 3000000 && stats.mean == 0);
    assert(stats.rms == 3000000 && stats.peak_to_peak == 6000000);
    assert(foundation_library_fixture_correlation_q15(
               fixture.left, fixture.right,
               FOUNDATION_LIBRARY_FIXTURE_FRAMES) == -32767);

    foundation_library_fixture_triangle(&fixture, 2000000, 16u, 0u, 3u);
    stats = foundation_library_fixture_stats(
        fixture.left, FOUNDATION_LIBRARY_FIXTURE_FRAMES);
    assert(stats.peak == 2000000);
    assert(stats.minimum < 0 && stats.maximum > 0);
    assert(stats.peak_to_peak > 3000000);
    assert(stats.clipped == 0u);

    foundation_library_fixture_sine(&fixture, 1000000, 32u, 0u, 8u);
    stats = foundation_library_fixture_stats(
        fixture.left, FOUNDATION_LIBRARY_FIXTURE_FRAMES);
    assert(stats.peak == 1000000);
    assert(stats.mean == 0 && stats.peak_to_peak == 2000000);
    assert(foundation_library_fixture_correlation_q15(
               fixture.left, fixture.right,
               FOUNDATION_LIBRARY_FIXTURE_FRAMES) == 0);
}

static void test_clipping_and_bounds(void)
{
    FoundationLibraryStereoFixture fixture;
    FoundationLibraryAudioStats stats;

    foundation_library_fixture_silence(&fixture);
    fixture.left[0] = -8388608;
    fixture.left[1] = 8388607;
    fixture.right[0] = -8388607;
    fixture.right[1] = 8388606;
    stats = foundation_library_fixture_stats(
        fixture.left, FOUNDATION_LIBRARY_FIXTURE_FRAMES);
    assert(stats.clipped == 2u);
    stats = foundation_library_fixture_stats(
        fixture.right, FOUNDATION_LIBRARY_FIXTURE_FRAMES);
    assert(stats.clipped == 0u);
}

int main(void)
{
    test_silence_and_impulse_stats();
    test_waveforms_and_phase_correlation();
    test_clipping_and_bounds();
    return 0;
}
