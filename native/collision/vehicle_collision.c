#include "vehicle_collision.h"
#include <math.h>
#include <string.h>
static float clampf(float v, float lo, float hi) {
    return v < lo ? lo : (v > hi ? hi : v);
}
int vehicle_collision_resolve(VehicleState *v, float radius,
                              const CollisionAabb *b, CollisionResult *out) {
    float qx, qz, dx, dz, d2, dist, nx, nz, penetration;
    float vx, vz, into, restitution;
    CollisionResult r;
    memset(&r, 0, sizeof(r));
    if (!v || !b || radius <= 0.0f ||
        b->min_x_m >= b->max_x_m || b->min_z_m >= b->max_z_m) {
        if (out) *out = r;
        return 0;
    }
    qx = clampf(v->x_m, b->min_x_m, b->max_x_m);
    qz = clampf(v->z_m, b->min_z_m, b->max_z_m);
    dx = v->x_m - qx; dz = v->z_m - qz;
    d2 = dx*dx + dz*dz;
    if (d2 > radius*radius) { if (out) *out = r; return 0; }
    if (d2 > 1.0e-10f) {
        dist = sqrtf(d2); nx = dx/dist; nz = dz/dist;
        penetration = radius - dist;
    } else {
        float left = v->x_m - b->min_x_m;
        float right = b->max_x_m - v->x_m;
        float near_z = v->z_m - b->min_z_m;
        float far_z = b->max_z_m - v->z_m;
        float nearest = left;
        nx = -1.0f; nz = 0.0f;
        if (right < nearest) { nearest = right; nx = 1.0f; nz = 0.0f; }
        if (near_z < nearest) { nearest = near_z; nx = 0.0f; nz = -1.0f; }
        if (far_z < nearest) { nearest = far_z; nx = 0.0f; nz = 1.0f; }
        penetration = radius + nearest;
    }
    v->x_m += nx * (penetration + 0.001f);
    v->z_m += nz * (penetration + 0.001f);
    vx = sinf(v->heading_rad) * v->speed_mps;
    vz = cosf(v->heading_rad) * v->speed_mps;
    into = vx*nx + vz*nz;
    r.collided = 1; r.normal_x = nx; r.normal_z = nz;
    r.penetration_m = penetration;
    r.impact_speed_mps = into < 0.0f ? -into : 0.0f;
    if (into < 0.0f) {
        restitution = clampf(b->restitution, 0.0f, 1.0f);
        vx -= (1.0f + restitution) * into * nx;
        vz -= (1.0f + restitution) * into * nz;
        v->speed_mps = sqrtf(vx*vx + vz*vz);
        if (v->speed_mps > 0.001f) v->heading_rad = atan2f(vx, vz);
    }
    v->yaw_rate_rps *= 0.35f;
    v->lateral_accel *= 0.25f;
    v->tire_slip = clampf(v->tire_slip + r.impact_speed_mps * 0.04f, 0.0f, 1.0f);
    if (out) *out = r;
    return 1;
}
