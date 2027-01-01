# Vehicle collision

Portable collision response for a circular vehicle footprint against static axis-aligned rectangular obstacles. It pushes the vehicle out of overlap, reflects only the velocity component entering the obstacle, and damps yaw/slip after impact.

This is an initial broad-phase/narrow-phase primitive, not a full rigid-body solver: no deformable damage, mesh collision, suspension impulses, or moving-body contacts. Call after the vehicle physics step and before camera update.

Build:
`cc -std=c99 -O2 -Wall -Wextra -Werror native/collision/vehicle_collision.c native/collision/tests/test_vehicle_collision.c -lm -o collision_test && ./collision_test`
