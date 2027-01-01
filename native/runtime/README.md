# Game runtime frame coordinator

`game_runtime_step` is the portable frame-level coordinator. It maps a normalized `GameInput` to vehicle controls, runs surface-aware vehicle physics, resolves static obstacle contacts, applies health damage, and updates the chase camera. The PS3 platform layer is expected to poll the controller and pass the resulting `GameInput` to this function. Rendering remains a separate consumer of `ChaseCameraState` and `VehicleState`.

Pause is a simple press-toggle; callers should provide an edge-triggered pause event rather than a continuously held button. This runtime does not itself create a PS3 window, initialize RSX, load assets, or produce an ELF/PKG.
