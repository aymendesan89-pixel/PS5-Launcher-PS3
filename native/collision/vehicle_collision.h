#ifndef SUNSET_VEHICLE_COLLISION_H
#define SUNSET_VEHICLE_COLLISION_H
#include "../physics/vehicle_physics.h"
#ifdef __cplusplus
extern "C" {
#endif
typedef struct {
    float min_x_m, max_x_m, min_z_m, max_z_m;
    float restitution; /* 0 = no bounce, 1 = perfectly elastic */
} CollisionAabb;
typedef struct {
    int collided;
    float normal_x, normal_z;
    float penetration_m;
    float impact_speed_mps;
} CollisionResult;
/* Resolves a circular vehicle footprint against one static axis-aligned box. */
int vehicle_collision_resolve(VehicleState *vehicle, float radius_m,
                              const CollisionAabb *obstacle,
                              CollisionResult *result);
#ifdef __cplusplus
}
#endif
#endif
