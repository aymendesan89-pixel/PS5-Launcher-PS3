#include "vehicle_controller.h"

void vehicle_controller_update(const GameInput *game, VehicleInput *vehicle) {
    if (!vehicle) return;
    vehicle->throttle = 0.0f;
    vehicle->brake = 0.0f;
    vehicle->steering = 0.0f;
    vehicle->handbrake = 0.0f;
    if (!game) return;

    vehicle->throttle = game->throttle_axis;
    vehicle->brake = game->brake_axis;
    vehicle->steering = game->steer_axis;
    vehicle->handbrake = game->handbrake_pressed ? 1.0f : 0.0f;
}
