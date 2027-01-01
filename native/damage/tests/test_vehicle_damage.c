#include "../vehicle_damage.h"
#include <assert.h>
#include <stdio.h>
int main(void) {
    VehicleDamage d; VehicleDamageEvent e;
    vehicle_damage_reset(&d);
    assert(d.body_health == 1.0f && d.engine_health == 1.0f);
    vehicle_damage_apply_impact(&d, 35.0f, 1.0f, &e);
    assert(d.total_impacts == 1);
    assert(d.body_health < 1.0f && d.engine_health < 1.0f);
    assert(e.body_loss > e.engine_loss);
    vehicle_damage_apply_impact(&d, 500.0f, 1.0f, &e);
    assert(d.body_health >= 0.0f && d.engine_health >= 0.0f);
    assert(d.body_health <= 1.0f && d.steering_health <= 1.0f);
    puts("vehicle damage tests: OK");
    return 0;
}
