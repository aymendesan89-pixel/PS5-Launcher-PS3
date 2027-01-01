#include "../chase_camera.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>

int main(void) {
    ChaseCameraConfig cfg = {6.0f, 2.6f, 4.0f, 5.0f, 7.0f, 0.5f, 60.0f};
    ChaseCameraState cam;
    VehicleState car = {0};
    chase_camera_reset(&cam);
    car.speed_mps = 10.0f;
    chase_camera_update(&cfg, &car, 1.0f/60.0f, 0.0f, &cam);
    assert(cam.initialized);
    assert(fabsf(cam.x_m) < 0.001f);
    assert(cam.z_m < car.z_m);
    assert(cam.y_m > 2.5f && cam.y_m < 2.7f);
    assert(cam.target_z_m > car.z_m);
    assert(cam.fov_deg > cfg.fov_deg);
    car.heading_rad = 1.5707963f;
    car.x_m = 5.0f;
    chase_camera_update(&cfg, &car, 1.0f/60.0f, 0.1f, &cam);
    assert(cam.x_m < 5.0f);
    {
        float old_x = cam.x_m;
        chase_camera_update(&cfg, &car, 0.0f, 0.2f, &cam);
        assert(cam.x_m == old_x);
    }
    puts("chase camera tests: OK");
    return 0;
}
