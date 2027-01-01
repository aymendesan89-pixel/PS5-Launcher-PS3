#ifndef SUNSET_VEHICLE_CONTROLLER_H
#define SUNSET_VEHICLE_CONTROLLER_H

#include "../input/game_input.h"
#include "../physics/vehicle_physics.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Convert normalized game controls to the physics input contract. */
void vehicle_controller_update(const GameInput *game_input,
                               VehicleInput *vehicle_input);

#ifdef __cplusplus
}
#endif
#endif
