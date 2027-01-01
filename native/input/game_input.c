#include "game_input.h"

static float clamp01(float v) {
    if (v < 0.0f) return 0.0f;
    if (v > 1.0f) return 1.0f;
    return v;
}

static float clamp11(float v) {
    if (v < -1.0f) return -1.0f;
    if (v > 1.0f) return 1.0f;
    return v;
}

void game_input_clear(GameInput *in) {
    if (!in) return;
    in->steer_axis = 0.0f;
    in->throttle_axis = 0.0f;
    in->brake_axis = 0.0f;
    in->handbrake_pressed = 0;
    in->pause_pressed = 0;
    in->camera_pressed = 0;
}

void game_input_clamp(GameInput *in) {
    if (!in) return;
    in->steer_axis = clamp11(in->steer_axis);
    in->throttle_axis = clamp01(in->throttle_axis);
    in->brake_axis = clamp01(in->brake_axis);
    in->handbrake_pressed = in->handbrake_pressed ? 1 : 0;
    in->pause_pressed = in->pause_pressed ? 1 : 0;
    in->camera_pressed = in->camera_pressed ? 1 : 0;
}
