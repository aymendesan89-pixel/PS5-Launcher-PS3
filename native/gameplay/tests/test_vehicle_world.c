#include "../vehicle_world.h"

#include <assert.h>
#include <math.h>
#include <stdio.h>

int main(void) {
    const TrackSegment road[] = {
        {0.0f, -100.0f, 0.0f, 100.0f, 5.0f, 1.0f, 0.35f}
    };
    VehicleConfig config = {
        1400.0f, 2.7f, 0.55f, 6500.0f, 11000.0f, 0.32f, 2.2f, 1.0f
    };
    VehicleInput input = {0.8f, 0.0f, 0.8f, 0.0f};
    VehicleState state;
    TrackSample sample;

    vehicle_physics_reset(&state);
    state.z_m = 10.0f;
    assert(vehicle_world_step(&config, &input, &state, road, 1, 1.0f/60.0f,
                              &sample));
    assert(sample.on_road);
    assert(fabsf(sample.grip - 1.0f) < 0.001f);
    assert(state.speed_mps > 0.0f);

    vehicle_physics_reset(&state);
    state.x_m = 8.0f;
    state.z_m = 10.0f;
    assert(vehicle_world_step(&config, &input, &state, road, 1, 1.0f/60.0f,
                              &sample));
    assert(!sample.on_road);
    assert(fabsf(sample.grip - 0.35f) < 0.001f);
    assert(state.speed_mps > 0.0f);

    vehicle_physics_reset(&state);
    assert(!vehicle_world_step(&config, &input, &state, 0, 0, 1.0f/60.0f,
                               &sample));
    assert(state.speed_mps > 0.0f);

    puts("Vehicle/world integration tests passed.");
    return 0;
}
