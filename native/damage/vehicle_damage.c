#include "vehicle_damage.h"
#include <string.h>
static float clamp01(float x) { return x < 0.0f ? 0.0f : (x > 1.0f ? 1.0f : x); }
void vehicle_damage_reset(VehicleDamage *d) {
    if (!d) return;
    memset(d, 0, sizeof(*d));
    d->body_health = d->engine_health = d->steering_health = 1.0f;
}
void vehicle_damage_apply_impact(VehicleDamage *d, float speed, float exposure,
                                 VehicleDamageEvent *e) {
    float energy, body, engine, steering;
    if (e) memset(e, 0, sizeof(*e));
    if (!d || speed <= 0.0f || exposure <= 0.0f) return;
    exposure = clamp01(exposure);
    /* Tunable gameplay damage curve; not a material/FEA simulation. */
    energy = speed * speed * 0.0009f * exposure;
    body = clamp01(energy * 1.8f);
    engine = clamp01(energy * 0.55f);
    steering = clamp01(energy * 0.85f);
    d->body_health = clamp01(d->body_health - body);
    d->engine_health = clamp01(d->engine_health - engine);
    d->steering_health = clamp01(d->steering_health - steering);
    d->accumulated_impact += speed * exposure;
    d->total_impacts++;
    if (e) { e->body_loss = body; e->engine_loss = engine; e->steering_loss = steering; }
}
