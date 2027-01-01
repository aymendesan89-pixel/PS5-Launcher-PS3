#include "vehicle_world.h"

int vehicle_world_step(const VehicleConfig *base_config,
                       const VehicleInput *input,
                       VehicleState *state,
                       const TrackSegment *segments,
                       int segment_count,
                       float dt,
                       TrackSample *surface_sample) {
    VehicleConfig active;
    TrackSample local_sample;
    TrackSample *sample = surface_sample ? surface_sample : &local_sample;
    int found;

    if (!base_config || !input || !state) return 0;

    active = *base_config;
    found = track_sample_nearest(segments, segment_count,
                                 state->x_m, state->z_m, sample);
    if (found) {
        float surface_grip = sample->grip;
        if (surface_grip < 0.05f) surface_grip = 0.05f;
        if (surface_grip > 2.0f) surface_grip = 2.0f;
        active.tire_grip *= surface_grip;
    }

    vehicle_physics_step(&active, input, state, dt);
    return found;
}
