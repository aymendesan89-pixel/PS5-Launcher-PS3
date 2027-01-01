#include "../game_runtime.h"
#include <assert.h>
#include <stdio.h>
int main(void) {
    GameRuntimeConfig cfg = {
        {1400.0f,2.7f,0.55f,6500.0f,11000.0f,0.32f,2.2f,1.0f},
        {6.0f,2.5f,3.0f,8.0f,10.0f,0.0f,65.0f}, 0.6f
    };
    GameRuntimeState state;
    GameRuntimeFrameResult frame;
    GameInput input;
    CollisionAabb wall = {-2.0f,2.0f,0.2f,0.8f,0.0f};
    game_runtime_reset(&state);
    game_input_clear(&input);
    state.vehicle.speed_mps = 25.0f;
    assert(game_runtime_step(&cfg,&state,&input,0,0,&wall,1,1.0f/60.0f,0,&frame));
    assert(frame.collided);
    assert(state.damage.total_impacts == 1);
    assert(state.camera.initialized);
    input.pause_pressed = 1;
    assert(game_runtime_step(&cfg,&state,&input,0,0,0,0,1.0f/60.0f,0,&frame));
    assert(state.paused);
    {
        float before = state.elapsed_seconds;
        assert(game_runtime_step(&cfg,&state,&input,0,0,0,0,1.0f/60.0f,0,&frame));
        assert(state.paused);
        assert(state.elapsed_seconds == before);
        input.pause_pressed = 0;
        assert(game_runtime_step(&cfg,&state,&input,0,0,0,0,1.0f/60.0f,0,&frame));
        input.pause_pressed = 1;
        assert(game_runtime_step(&cfg,&state,&input,0,0,0,0,1.0f/60.0f,0,&frame));
        assert(!state.paused);
    }
    puts("game runtime integration: OK");
    return 0;
}
