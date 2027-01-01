#include "vehicle_physics.h"
#include <math.h>

#define VP_PI 3.14159265358979323846f
#define VP_EPSILON 0.0001f

static float clampf(float v, float lo, float hi) {
    return v < lo ? lo : (v > hi ? hi : v);
}

void vehicle_physics_reset(VehicleState *s) {
    if (!s) return;
    s->x_m = 0.0f;
    s->z_m = 0.0f;
    s->heading_rad = 0.0f;
    s->speed_mps = 0.0f;
    s->yaw_rate_rps = 0.0f;
    s->longitudinal_accel = 0.0f;
    s->lateral_accel = 0.0f;
    s->tire_slip = 0.0f;
}

void vehicle_physics_step(const VehicleConfig *c, const VehicleInput *in,
                          VehicleState *s, float dt) {
    float throttle, brake, steer, handbrake;
    float speed, steer_angle, requested_force, drag, rolling;
    float max_tire_force, longitudinal_force, lateral_force;
    float slip_angle, target_yaw, yaw_blend, accel;

    if (!c || !in || !s || dt <= 0.0f || dt > 0.1f) return;
    if (c->mass_kg <= 1.0f || c->wheelbase_m <= 0.1f) return;

    throttle = clampf(in->throttle, 0.0f, 1.0f);
    brake = clampf(in->brake, 0.0f, 1.0f);
    steer = clampf(in->steering, -1.0f, 1.0f);
    handbrake = clampf(in->handbrake, 0.0f, 1.0f);
    speed = s->speed_mps;

    steer_angle = steer * c->max_steer_rad;
    requested_force = throttle * c->max_engine_force_n;
    requested_force -= (brake * c->max_brake_force_n) *
                       (speed >= 0.0f ? 1.0f : -1.0f);

    /* Aerodynamic drag and rolling resistance oppose motion. */
    drag = 0.5f * 1.225f * c->drag_coefficient * c->frontal_area_m2 *
           speed * fabsf(speed);
    rolling = (fabsf(speed) > 0.05f) ? 0.015f * c->mass_kg * 9.81f *
              (speed > 0.0f ? 1.0f : -1.0f) : 0.0f;

    max_tire_force = c->tire_grip * c->mass_kg * 9.81f;
    longitudinal_force = clampf(requested_force - drag - rolling,
                                -max_tire_force, max_tire_force);

    accel = longitudinal_force / c->mass_kg;
    s->longitudinal_accel = accel;
    s->speed_mps += accel * dt;

    /* Prevent braking from numerically pushing the car through zero speed. */
    if (brake > 0.0f && fabsf(s->speed_mps) < 0.12f &&
        fabsf(speed) < 0.8f) s->speed_mps = 0.0f;

    speed = s->speed_mps;
    slip_angle = atanf((speed * 0.5f) /
                       (fabsf(speed) + 1.0f)) * steer_angle;
    if (handbrake > 0.0f && fabsf(speed) > 1.0f)
        slip_angle *= 1.0f + 1.8f * handbrake;

    target_yaw = (fabsf(speed) > VP_EPSILON)
        ? (speed / c->wheelbase_m) * tanf(steer_angle) : 0.0f;
    target_yaw *= (1.0f - 0.55f * handbrake);
    yaw_blend = clampf(dt * (2.5f + fabsf(speed) * 0.12f), 0.0f, 1.0f);
    s->yaw_rate_rps += (target_yaw - s->yaw_rate_rps) * yaw_blend;

    s->lateral_accel = speed * s->yaw_rate_rps;
    lateral_force = fabsf(s->lateral_accel) * c->mass_kg;
    s->tire_slip = clampf((lateral_force / (max_tire_force + VP_EPSILON)) +
                          fabsf(slip_angle) * 0.35f, 0.0f, 1.0f);

    /* Grip loss progressively reduces cornering response near the limit. */
    if (s->tire_slip > 0.72f) {
        float loss = clampf((s->tire_slip - 0.72f) * 1.8f, 0.0f, 0.75f);
        s->yaw_rate_rps *= (1.0f - loss * dt * 3.0f);
    }

    s->heading_rad += s->yaw_rate_rps * dt;
    while (s->heading_rad > VP_PI) s->heading_rad -= 2.0f * VP_PI;
    while (s->heading_rad < -VP_PI) s->heading_rad += 2.0f * VP_PI;

    s->x_m += sinf(s->heading_rad) * speed * dt;
    s->z_m += cosf(s->heading_rad) * speed * dt;
}
