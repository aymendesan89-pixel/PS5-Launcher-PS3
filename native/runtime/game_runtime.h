#ifndef SUNSET_GAME_RUNTIME_H
#define SUNSET_GAME_RUNTIME_H
#include "../input/game_input.h"
#include "../physics/vehicle_physics.h"
#include "../world/track.h"
#include "../collision/vehicle_collision.h"
#include "../damage/vehicle_damage.h"
#include "../camera/chase_camera.h"
#ifdef __cplusplus
extern "C" {
#endif
typedef struct {
    VehicleConfig vehicle;
    ChaseCameraConfig camera;
    float vehicle_radius_m;
} GameRuntimeConfig;
typedef struct {
    VehicleState vehicle;
    VehicleDamage damage;
    ChaseCameraState camera;
    float elapsed_seconds;
    int paused;
    int pause_was_pressed;
} GameRuntimeState;
typedef struct {
    int track_found;
    int collided;
    CollisionResult collision;
} GameRuntimeFrameResult;
void game_runtime_reset(GameRuntimeState *state);
int game_runtime_step(const GameRuntimeConfig *config, GameRuntimeState *state,
                      const GameInput *input, const TrackSegment *track,
                      int track_count, const CollisionAabb *obstacles,
                      int obstacle_count, float dt_seconds,
                      TrackSample *surface, GameRuntimeFrameResult *result);
#ifdef __cplusplus
}
#endif
#endif
