# Vehicle physics core (portable C)

This is the first native gameplay subsystem for the PS3 port. It is independent of graphics and controller APIs so it can be tested on a normal CI host before integration with PSL1GHT.

## Model

- SI units (kg, metres, seconds, newtons).
- Throttle, braking, aerodynamic drag, rolling resistance.
- Steering-to-yaw response using a bicycle-model approximation.
- Tire grip limit and a basic handbrake-induced slip response.
- Fixed-step integration; use 1/60 s.

This is an initial arcade/simulation hybrid, **not** a validated real-world tire model. Suspension, differential, per-wheel load transfer, combined-slip tire curves, collision response, and track-surface friction remain future work.

## Host test

```sh
cc -std=c99 -O2 -Wall -Wextra vehicle_physics.c tests/test_vehicle_physics.c -lm -o physics_test
./physics_test
```
