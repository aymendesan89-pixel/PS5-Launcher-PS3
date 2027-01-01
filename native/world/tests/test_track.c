#include "../track.h"

#include <assert.h>
#include <math.h>
#include <stdio.h>

int main(void) {
    const TrackSegment road[] = {
        {0.0f, 0.0f, 0.0f, 100.0f, 5.0f, 1.0f, 0.42f},
        {0.0f, 100.0f, 40.0f, 140.0f, 6.0f, 0.9f, 0.35f}
    };
    TrackSample sample;

    assert(track_sample_nearest(road, 2, 3.0f, 20.0f, &sample));
    assert(sample.valid);
    assert(sample.segment_index == 0);
    assert(sample.on_road);
    assert(fabsf(sample.lateral_offset_m - 3.0f) < 0.001f);
    assert(fabsf(sample.grip - 1.0f) < 0.001f);

    assert(track_sample_nearest(road, 2, 8.0f, 20.0f, &sample));
    assert(!sample.on_road);
    assert(fabsf(sample.grip - 0.42f) < 0.001f);

    assert(track_sample_nearest(road, 2, 20.0f, 120.0f, &sample));
    assert(sample.segment_index == 1);

    assert(!track_sample_nearest(0, 0, 0.0f, 0.0f, &sample));
    assert(!track_sample_nearest(0, 1, 0.0f, 0.0f, &sample));

    puts("Track sampling tests passed.");
    return 0;
}
