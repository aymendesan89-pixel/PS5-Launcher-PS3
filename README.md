# Sunset Racing — PS3 HEN port

This repository is the native-port workspace for the supplied **Sunset Racing** browser prototype.

## Source project

The supplied project is a browser game using Three.js and GLB assets. A browser project is not itself a PS3 application: its web renderer, JavaScript runtime, and asset-loading path cannot simply be copied into a PS3 package.

## Implemented in this repository

- [x] Portable vehicle-physics core in C, with fixed-step update and unit tests.
- [x] Platform-neutral game-input and vehicle-controller layers.
- [x] GitHub Actions workflow for portable physics, gameplay, collision, damage, camera, and runtime tests.\n- [x] Initial host-side GLB 2.0 to SRM1 triangle-mesh converter with automated test.
- [x] Initial PSL1GHT DualShock adapter source under `native/platform/ps3/`, using the documented `io/pad.h` API.
- [x] Adapter mapping for left-stick steering, R2 throttle, L2 brake, Cross handbrake, Start pause, and Triangle camera.

## Remaining before a playable PS3 build

- [ ] Compile the PSL1GHT adapter with an installed PS3DEV toolchain.
- [ ] Add and test a native RSX renderer and an actual PS3 game-loop entry point.
- [ ] Build the track, vehicle, collision, camera, audio, and save systems for the PS3 runtime.
- [ ] Convert the supplied GLB assets into a PS3-compatible mesh/texture format and validate memory budgets.
- [ ] Test an ELF/SELF on PS3 hardware or a compatible emulator.
- [ ] Create and verify a HEN-installable PKG.

## Build honesty

The current CI success covers portable C tests only. The PS3-specific adapter is source-integrated but has **not** yet been compiled with PSL1GHT or tested on a physical DualShock 3. There is no PS3 ELF, SELF, or installable PKG yet.

See [PS3_PORT_PLAN.md](PS3_PORT_PLAN.md) and [native/platform/ps3/README.md](native/platform/ps3/README.md).
