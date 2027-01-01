#include "track.h"

#include <math.h>

static float clampf(float v, float lo, float hi) {
    return v < lo ? lo : (v > hi ? hi : v);
}

int track_sample_nearest(const TrackSegment *segments, int count,
                         float x, float z, TrackSample *out) {
    int i;
    float best_d2 = 3.402823466e+38F;

    if (!segments || count <= 0 || !out) return 0;

    out->valid = 0;
    out->segment_index = -1;
    out->on_road = 0;
    out->center_x_m = 0.0f;
    out->center_z_m = 0.0f;
    out->lateral_offset_m = 0.0f;
    out->distance_to_center_m = 0.0f;
    out->half_width_m = 0.0f;
    out->grip = 0.0f;

    for (i = 0; i < count; ++i) {
        const TrackSegment *s = &segments[i];
        float dx = s->end_x_m - s->start_x_m;
        float dz = s->end_z_m - s->start_z_m;
        float length2 = dx * dx + dz * dz;
        float t, cx, cz, ox, oz, d2, cross, lateral;

        if (length2 <= 0.000001f || s->half_width_m <= 0.0f) continue;

        t = clampf(((x - s->start_x_m) * dx +
                    (z - s->start_z_m) * dz) / length2, 0.0f, 1.0f);
        cx = s->start_x_m + t * dx;
        cz = s->start_z_m + t * dz;
        ox = x - cx;
        oz = z - cz;
        d2 = ox * ox + oz * oz;

        if (d2 < best_d2) {
            best_d2 = d2;
            cross = dx * oz - dz * ox;
            lateral = (cross >= 0.0f ? 1.0f : -1.0f) * sqrtf(d2);
            out->valid = 1;
            out->segment_index = i;
            out->center_x_m = cx;
            out->center_z_m = cz;
            out->lateral_offset_m = lateral;
            out->distance_to_center_m = sqrtf(d2);
            out->half_width_m = s->half_width_m;
            out->on_road = out->distance_to_center_m <= s->half_width_m;
            out->grip = out->on_road ? s->road_grip : s->offroad_grip;
        }
    }

    return out->valid;
}
