#include "../vehicle_world.h"
#include <assert.h>
#include <stdio.h>
int main(void) {
    VehicleConfig cfg = {1400.0f,2.7f,0.55f,6500.0f,11000.0f,0.32f,2.2f,1.0f};
    VehicleInput input = {0.0f,0.0f,0.0f,0.0f};
    VehicleState car;
    VehicleDamage damage;
    CollisionAabb wall = {-2.0f,2.0f,0.2f,0.8f,0.0f};
    CollisionResult hit;
    vehicle_physics_reset(&car);
    car.speed_mps = 25.0f;
    vehicle_damage_reset(&damage);
    assert(!vehicle_world_step_full(&cfg,&input,&car,0,0,&wall,1,0.6f,
                                    &damage,1.0f/60.0f,0,&hit));
    assert(hit.collided);
    assert(hit.impact_speed_mps > 0.0f);
    assert(damage.total_impacts == 1);
    assert(damage.body_health < 1.0f);
    /* Damage is consumed by subsequent steps: degraded engine force. */
    assert(!vehicle_world_step_full(&cfg,&input,&car,0,0,0,0,0.6f,
                                    &damage,1.0f/60.0f,0,&hit));
    puts("vehicle world collision/damage integration: OK");
    return 0;
}
