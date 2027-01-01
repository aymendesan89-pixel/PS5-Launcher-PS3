# Chase camera

Portable third-person chase-camera math. It produces camera position, look-at target and field of view for a renderer to consume; it is not an RSX renderer and does not call a graphics API.

- Smooth follow and look-ahead.
- Distance/FOV increase with vehicle speed.
- Small bounded shake from lateral acceleration and tire slip.
- Coordinate convention matches vehicle physics: heading 0 points along +Z.

Build test:
`cc -std=c99 -O2 -Wall -Wextra -Werror native/camera/chase_camera.c native/camera/tests/test_chase_camera.c -lm -o camera_test && ./camera_test`
