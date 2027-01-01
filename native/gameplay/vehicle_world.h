#ifndef SUNSET_VEHICLE_WORLD_H
#define SUNSET_VEHICLE_WORLD_H
#include "../physics/vehicle_physics.h"
#include "../world/track.h"
#include "../collision/vehicle_collision.h"
#include "../damage/vehicle_damage.h"
#ifdef __cplusplus
extern "C" {
#endif
int vehicle_world_step(const VehicleConfig *base_config, const VehicleInput *input,
                       VehicleState *state, const TrackSegment *segments,
                       int segment_count, float dt_seconds, TrackSample *surface_sample);
/* Complete step: surface grip -> vehicle physics -> static obstacle collision -> damage. */
int vehicle_world_step_full(const VehicleConfig *base_config, const VehicleInput *input,
                            VehicleState *state, const TrackSegment *segments,
                            int segment_count, const CollisionAabb *obstacles,
                            int obstacle_count, float vehicle_radius_m,
                            VehicleDamage *damage, float dt_seconds,
                            TrackSample *surface_sample, CollisionResult *last_collision);
#ifdef __cplusplus
}
#endif
#endif
