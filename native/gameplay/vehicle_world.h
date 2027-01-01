#ifndef SUNSET_VEHICLE_WORLD_H
#define SUNSET_VEHICLE_WORLD_H

#include "../physics/vehicle_physics.h"
#include "../world/track.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Runs one physics step using grip sampled from the current track surface.
 * Returns 1 when a track segment was found, 0 when no segment was available. */
int vehicle_world_step(const VehicleConfig *base_config,
                       const VehicleInput *input,
                       VehicleState *state,
                       const TrackSegment *segments,
                       int segment_count,
                       float dt_seconds,
                       TrackSample *surface_sample);

#ifdef __cplusplus
}
#endif
#endif
