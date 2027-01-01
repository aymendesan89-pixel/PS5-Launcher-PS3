# PS3 native port plan

## 1. Source assessment

The original game is a browser application:
- Three.js r128 is loaded from a CDN.
- GLTFLoader is loaded from a CDN.
- Game code uses DOM elements, HTML buttons, CSS, CanvasTexture, WebGLRenderer, and browser timing/input APIs.
- Vehicle and world assets are GLB files.

These APIs do not run natively on PS3. The port must replace the browser layer rather than wrap the HTML file.

## 2. Native runtime

Target: PS3 homebrew for HEN, using an open-source PS3 toolchain such as PSL1GHT where supported.

Required native subsystems:
- Main loop and frame pacing.
- RSX graphics initialization and rendering (initial untextured mesh backend source now exists under native/platform/ps3/; still needs a real PS3DEV compile and hardware validation).
- DualShock 3 input mapping.
- Audio playback and mixing.
- File I/O from the installed game data directory.
- Save data and configuration.
- Memory budgeting and asset streaming.

The exact APIs and build flags must be confirmed against the installed toolchain before implementing the build.

## 3. Asset pipeline

GLB is a container format; it cannot be assumed that the PS3 runtime can load it directly.

A conversion pipeline must:
1. Parse GLB glTF scenes and meshes on the development host.
2. Extract geometry, indices, UVs, normals, materials, textures, and transforms.
3. Convert textures to formats supported by the selected PS3 renderer.
4. Produce compact runtime asset files and a manifest.
5. Validate each converted asset against the original scene.

Large source assets should be tracked separately or through Git LFS if available. Do not commit incomplete or truncated model files.

## 4. Gameplay port

Implement and validate in this order:
1. Boot screen and controller input.
2. Camera and static track rendering.
3. Vehicle rendering and follow camera.
4. Vehicle movement, steering, suspension approximation, grip, braking, and collisions.
5. Race state, opponents, laps, HUD, and results.
6. Garage and vehicle selection.
7. Weather, lighting, and time-of-day effects.
8. Audio, save data, and performance optimization.

The web prototype's current handling must not be labelled realistic vehicle physics until the native simulation is implemented and tested.

## 5. Current RSX backend status

An initial rsxkit v0.1 / PSL1GHT backend now exists:
- native/platform/ps3/rsxkit_mesh_backend.c/.h
- native/platform/ps3/Makefile
- native/platform/ps3/RSX_BACKEND.md

It maps an RSX-visible vertex buffer, submits triangle lists, applies a supplied view-projection matrix, and enables depth testing/writes. It is currently untextured and does not clip triangles crossing the near plane. The Makefile compiles only the backend object; it does not produce a game ELF, SELF, or PKG. No PS3 toolchain is present in portable CI, so the backend is not yet compile-verified.

## 6. Build and package gates

A PKG build is allowed only after:
- The native source compiles with the selected PS3 toolchain.
- The resulting ELF starts on a PS3 test environment.
- Required assets are present and load successfully.
- Controller, graphics, audio, and save paths are tested.
- The package metadata and content layout are verified for HEN.

Until those gates pass, this repository is a porting workspace, not an installable game release.
