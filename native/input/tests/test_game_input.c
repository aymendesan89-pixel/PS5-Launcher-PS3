#include "../game_input.h"
#include "../../gameplay/vehicle_controller.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>

int main(void) {
    GameInput g;
    VehicleInput v;

    game_input_clear(&g);
    assert(g.steer_axis == 0.0f && g.throttle_axis == 0.0f);
    g.steer_axis = -1.4f;
    g.throttle_axis = 1.7f;
    g.brake_axis = -0.2f;
    g.handbrake_pressed = 8;
    g.pause_pressed = -1;
    game_input_clamp(&g);
    assert(g.steer_axis == -1.0f);
    assert(g.throttle_axis == 1.0f);
    assert(g.brake_axis == 0.0f);
    assert(g.handbrake_pressed == 1 && g.pause_pressed == 1);

    vehicle_controller_update(&g, &v);
    assert(v.steering == -1.0f && v.throttle == 1.0f);
    assert(v.brake == 0.0f && v.handbrake == 1.0f);
    vehicle_controller_update(0, &v);
    assert(v.throttle == 0.0f && v.brake == 0.0f);
    assert(v.steering == 0.0f && v.handbrake == 0.0f);
    puts("game input/controller tests: PASS");
    return 0;
}
