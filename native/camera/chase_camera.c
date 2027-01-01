#include "chase_camera.h"
#include <math.h>

static float clampf(float v, float lo, float hi) {
    return v < lo ? lo : (v > hi ? hi : v);
}
static float blend(float rate, float dt) {
    return 1.0f - expf(-fmaxf(rate, 0.0f) * dt);
}
void chase_camera_reset(ChaseCameraState *c) {
    if (!c) return;
    c->x_m = c->y_m = c->z_m = 0.0f;
    c->target_x_m = c->target_y_m = c->target_z_m = 0.0f;
    c->fov_deg = 60.0f;
    c->initialized = 0;
}
void chase_camera_update(const ChaseCameraConfig *cfg,
                         const VehicleState *v, float dt, float elapsed,
                         ChaseCameraState *c) {
    float fx, fz, speed, distance, desired_x, desired_y, desired_z;
    float target_x, target_y, target_z, p, t, shake, desired_fov;
    if (!cfg || !v || !c || dt <= 0.0f || dt > 0.1f) return;
    speed = fabsf(v->speed_mps);
    fx = sinf(v->heading_rad);
    fz = cosf(v->heading_rad);
    distance = cfg->distance_m + clampf(speed * 0.10f, 0.0f, 3.0f);
    shake = clampf(cfg->shake_strength, 0.0f, 1.0f) *
            clampf(fabsf(v->lateral_accel) / 12.0f + v->tire_slip * 0.4f,
                   0.0f, 1.0f);
    desired_x = v->x_m - fx * distance +
                cosf(v->heading_rad) * shake * sinf(elapsed * 31.0f) * 0.08f;
    desired_z = v->z_m - fz * distance +
                sinf(v->heading_rad) * shake * sinf(elapsed * 27.0f) * 0.08f;
    desired_y = cfg->height_m + shake * sinf(elapsed * 37.0f) * 0.035f;
    target_x = v->x_m + fx * cfg->look_ahead_m;
    target_y = 0.8f;
    target_z = v->z_m + fz * cfg->look_ahead_m;
    desired_fov = clampf(cfg->fov_deg + speed * 0.35f, 45.0f, 82.0f);
    if (!c->initialized) {
        c->x_m = desired_x; c->y_m = desired_y; c->z_m = desired_z;
        c->target_x_m = target_x; c->target_y_m = target_y;
        c->target_z_m = target_z; c->fov_deg = desired_fov;
        c->initialized = 1;
        return;
    }
    p = blend(cfg->position_smooth, dt);
    t = blend(cfg->target_smooth, dt);
    c->x_m += (desired_x - c->x_m) * p;
    c->y_m += (desired_y - c->y_m) * p;
    c->z_m += (desired_z - c->z_m) * p;
    c->target_x_m += (target_x - c->target_x_m) * t;
    c->target_y_m += (target_y - c->target_y_m) * t;
    c->target_z_m += (target_z - c->target_z_m) * t;
    c->fov_deg += (desired_fov - c->fov_deg) * p;
}
