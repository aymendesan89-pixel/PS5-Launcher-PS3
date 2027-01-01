#ifndef SUNSET_GAME_INPUT_H
#define SUNSET_GAME_INPUT_H

#ifdef __cplusplus
extern "C" {
#endif

/* Platform-neutral controls. The PS3 pad adapter maps libpad buttons/axes
 * into this structure; gameplay never depends on a specific SDK header. */
typedef struct {
    float steer_axis;      /* -1.0 left, +1.0 right */
    float throttle_axis;   /* 0.0 released, 1.0 fully pressed */
    float brake_axis;      /* 0.0 released, 1.0 fully pressed */
    int handbrake_pressed;
    int pause_pressed;
    int camera_pressed;
} GameInput;

void game_input_clear(GameInput *input);
void game_input_clamp(GameInput *input);

#ifdef __cplusplus
}
#endif
#endif
