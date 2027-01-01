#ifndef SUNSET_TRACK_H
#define SUNSET_TRACK_H

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    float start_x_m;
    float start_z_m;
    float end_x_m;
    float end_z_m;
    float half_width_m;
    float road_grip;
    float offroad_grip;
} TrackSegment;

typedef struct {
    int valid;
    int segment_index;
    int on_road;
    float center_x_m;
    float center_z_m;
    float lateral_offset_m;
    float distance_to_center_m;
    float half_width_m;
    float grip;
} TrackSample;

/* Finds the nearest point on the polyline segments and samples road state. */
int track_sample_nearest(const TrackSegment *segments, int count,
                         float x_m, float z_m, TrackSample *sample);

#ifdef __cplusplus
}
#endif
#endif
