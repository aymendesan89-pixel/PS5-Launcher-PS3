#ifndef SUNSET_CHASE_CAMERA_H
#define SUNSET_CHASE_CAMERA_H

#include "../physics/vehicle_physics.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    float distance_m;
    float height_m;
    float look_ahead_m;
    float position_smooth;
    float target_smooth;
    float shake_strength;
    float fov_deg;
} ChaseCameraConfig;

typedef struct {
    float x_m, y_m, z_m;
    float target_x_m, target_y_m, target_z_m;
    float fov_deg;
    int initialized;
} ChaseCameraState;

void chase_camera_reset(ChaseCameraState *camera);
void chase_camera_update(const ChaseCameraConfig *config,
                         const VehicleState *vehicle,
                         float dt_seconds,
                         float elapsed_seconds,
                         ChaseCameraState *camera);

#ifdef __cplusplus
}
#endif
#endif
