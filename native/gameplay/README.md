# Gameplay integration

`vehicle_world_step` joins the portable vehicle model to track surface
sampling. Each frame it samples the nearest road segment at the vehicle's
current position, scales the vehicle's base tire grip by the sampled surface
grip, then advances the physics state.

This makes the road/off-road grip values affect the physics configuration
rather than existing only as map metadata. It remains a simplified vehicle
model: there is not yet per-wheel contact, suspension, load transfer, kerb
collision, or a full rigid-body solver.

## Full world step

Use `vehicle_world_step_full` to run surface grip, vehicle physics, static obstacle collision, and impact damage in one call. Pass an array of `CollisionAabb` obstacles and a circular footprint radius. Keep a persistent `VehicleDamage` state and initialize it with `vehicle_damage_reset`. Engine force and steering authority are reduced on later frames as their health decreases. The older `vehicle_world_step` remains available for compatibility.

This is an integrated gameplay approximation. Collision is against static axis-aligned boxes only; vehicle damage is health-based and does not yet deform visible meshes or simulate individual panels.
