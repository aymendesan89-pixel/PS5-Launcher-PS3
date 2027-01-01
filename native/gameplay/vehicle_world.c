#include "vehicle_world.h"
#include <string.h>
int vehicle_world_step_full(const VehicleConfig *base_config, const VehicleInput *input,
                            VehicleState *state, const TrackSegment *segments,
                            int segment_count, const CollisionAabb *obstacles,
                            int obstacle_count, float radius, VehicleDamage *damage,
                            float dt, TrackSample *surface_sample, CollisionResult *last_hit) {
    VehicleConfig active;
    TrackSample local_sample;
    TrackSample *sample = surface_sample ? surface_sample : &local_sample;
    CollisionResult hit;
    int found, i;
    memset(&hit, 0, sizeof(hit));
    if (!base_config || !input || !state || dt <= 0.0f ||
        obstacle_count < 0 || (obstacle_count > 0 && !obstacles)) return 0;
    active = *base_config;
    found = track_sample_nearest(segments, segment_count, state->x_m, state->z_m, sample);
    if (found) {
        float grip = sample->grip;
        if (grip < 0.05f) grip = 0.05f;
        if (grip > 2.0f) grip = 2.0f;
        active.tire_grip *= grip;
    }
    if (damage) {
        active.max_engine_force_n *= damage->engine_health;
        active.max_steer_rad *= damage->steering_health;
    }
    vehicle_physics_step(&active, input, state, dt);
    for (i = 0; i < obstacle_count; ++i) {
        CollisionResult current;
        if (vehicle_collision_resolve(state, radius, &obstacles[i], &current)) {
            if (damage) vehicle_damage_apply_impact(damage, current.impact_speed_mps, 1.0f, 0);
            hit = current;
        }
    }
    if (last_hit) *last_hit = hit;
    return found;
}
int vehicle_world_step(const VehicleConfig *base_config, const VehicleInput *input,
                       VehicleState *state, const TrackSegment *segments,
                       int segment_count, float dt, TrackSample *surface_sample) {
    return vehicle_world_step_full(base_config, input, state, segments, segment_count,
                                   0, 0, 0.0f, 0, dt, surface_sample, 0);
}
