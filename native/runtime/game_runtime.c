#include "game_runtime.h"
#include "../gameplay/vehicle_controller.h"
#include "../gameplay/vehicle_world.h"
#include <string.h>
void game_runtime_reset(GameRuntimeState *s) {
    if (!s) return;
    memset(s, 0, sizeof(*s));
    vehicle_physics_reset(&s->vehicle);
    vehicle_damage_reset(&s->damage);
    chase_camera_reset(&s->camera);
}
int game_runtime_step(const GameRuntimeConfig *cfg, GameRuntimeState *s,
                      const GameInput *game, const TrackSegment *track,
                      int track_count, const CollisionAabb *obstacles,
                      int obstacle_count, float dt, TrackSample *surface,
                      GameRuntimeFrameResult *out) {
    VehicleInput input;
    CollisionResult collision;
    int found;
    if (out) memset(out, 0, sizeof(*out));
    if (!cfg || !s || !game || dt <= 0.0f || obstacle_count < 0 ||
        (obstacle_count > 0 && !obstacles)) return 0;
    if (game->pause_pressed && !s->pause_was_pressed) s->paused = !s->paused;
    s->pause_was_pressed = game->pause_pressed ? 1 : 0;
    if (!s->paused) {
        vehicle_controller_update(game, &input);
        found = vehicle_world_step_full(&cfg->vehicle, &input, &s->vehicle,
                  track, track_count, obstacles, obstacle_count,
                  cfg->vehicle_radius_m, &s->damage, dt, surface, &collision);
        s->elapsed_seconds += dt;
    } else {
        found = 0;
        memset(&collision, 0, sizeof(collision));
    }
    chase_camera_update(&cfg->camera, &s->vehicle, dt,
                        s->elapsed_seconds, &s->camera);
    if (out) {
        out->track_found = found;
        out->collided = collision.collided;
        out->collision = collision;
    }
    return 1;
}
