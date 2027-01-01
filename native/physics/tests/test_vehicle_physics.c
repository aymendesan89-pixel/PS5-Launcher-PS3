#include "../vehicle_physics.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>

static VehicleConfig config = {
    1450.0f, 2.65f, 0.55f, 5200.0f, 10500.0f, 0.31f, 2.2f, 1.0f
};

int main(void) {
    VehicleState s;
    VehicleInput in = {0, 0, 0, 0};
    int i;

    vehicle_physics_reset(&s);
    in.throttle = 1.0f;
    for (i = 0; i < 120; ++i)
        vehicle_physics_step(&config, &in, &s, 1.0f / 60.0f);
    assert(s.speed_mps > 2.0f);
    assert(s.speed_mps < 60.0f);

    in.throttle = 0.0f;
    in.brake = 1.0f;
    for (i = 0; i < 120; ++i)
        vehicle_physics_step(&config, &in, &s, 1.0f / 60.0f);
    assert(s.speed_mps < 1.0f);

    vehicle_physics_reset(&s);
    in.brake = 0.0f;
    in.throttle = 0.7f;
    in.steering = 0.7f;
    for (i = 0; i < 180; ++i)
        vehicle_physics_step(&config, &in, &s, 1.0f / 60.0f);
    assert(fabsf(s.heading_rad) > 0.01f);
    assert(isfinite(s.x_m) && isfinite(s.z_m));
    puts("vehicle physics tests: PASS");
    return 0;
}
