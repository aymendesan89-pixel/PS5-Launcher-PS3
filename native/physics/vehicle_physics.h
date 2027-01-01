#ifndef SUNSET_VEHICLE_PHYSICS_H
#define SUNSET_VEHICLE_PHYSICS_H

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    float mass_kg;
    float wheelbase_m;
    float max_steer_rad;
    float max_engine_force_n;
    float max_brake_force_n;
    float drag_coefficient;
    float frontal_area_m2;
    float tire_grip;
} VehicleConfig;

typedef struct {
    float throttle;       /* 0..1 */
    float brake;          /* 0..1 */
    float steering;       /* -1..1 */
    float handbrake;      /* 0..1 */
} VehicleInput;

typedef struct {
    float x_m;
    float z_m;
    float heading_rad;
    float speed_mps;
    float yaw_rate_rps;
    float longitudinal_accel;
    float lateral_accel;
    float tire_slip;
} VehicleState;

/* Fixed-step, SI-unit vehicle model. Call with 1/60 second for stable results. */
void vehicle_physics_reset(VehicleState *state);
void vehicle_physics_step(const VehicleConfig *config,
                          const VehicleInput *input,
                          VehicleState *state,
                          float dt_seconds);

#ifdef __cplusplus
}
#endif
#endif
