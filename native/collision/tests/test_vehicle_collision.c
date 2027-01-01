#include "../vehicle_collision.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
int main(void) {
    CollisionAabb wall = {-1.0f, 1.0f, 2.0f, 2.5f, 0.15f};
    CollisionResult hit;
    VehicleState car = {0};
    car.z_m = 1.8f; car.speed_mps = 12.0f; car.heading_rad = 0.0f;
    assert(vehicle_collision_resolve(&car, 0.5f, &wall, &hit));
    assert(hit.collided && hit.impact_speed_mps > 0.0f);
    assert(car.z_m < 1.5f);
    assert(car.speed_mps < 12.0f);
    assert(car.heading_rad > 2.5f || car.heading_rad < -2.5f);
    {
        float x = car.x_m, z = car.z_m;
        assert(!vehicle_collision_resolve(&car, 0.5f, &wall, &hit));
        assert(car.x_m == x && car.z_m == z);
    }
    puts("vehicle collision tests: OK");
    return 0;
}
