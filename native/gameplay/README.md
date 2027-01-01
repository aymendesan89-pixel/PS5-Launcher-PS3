# Gameplay integration

`vehicle_world_step` joins the portable vehicle model to track surface
sampling. Each frame it samples the nearest road segment at the vehicle's
current position, scales the vehicle's base tire grip by the sampled surface
grip, then advances the physics state.

This makes the road/off-road grip values affect the physics configuration
rather than existing only as map metadata. It remains a simplified vehicle
model: there is not yet per-wheel contact, suspension, load transfer, kerb
collision, or a full rigid-body solver.
