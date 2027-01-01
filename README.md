# Sunset Racing — PS3 HEN port

This repository is the starting point for porting the supplied **Sunset Racing** web prototype to a native PS3 homebrew application.

## Verified source package

The supplied archive contains:
- An Arabic HTML game using Three.js r128 and GLTFLoader from external CDNs.
- Multiple GLB vehicle, track, environment, garage, and weather assets.
- A web-based garage, vehicle colour selection, race HUD, weather and time settings.

The archive is a browser project, **not** a PS3 application. It does not contain a PS3 executable, PS3 SDK project, EBOOT, or PKG.

## Current status

- [x] Inspect the supplied archive structure.
- [x] Confirm the browser runtime and external JavaScript dependencies.
- [ ] Port rendering, input, game loop, audio, and asset loading to a PS3 homebrew runtime.
- [ ] Convert or load GLB assets in a PS3-compatible asset pipeline.
- [ ] Build and test an ELF on PS3 hardware / emulator.
- [ ] Package and verify a HEN-installable PKG.

## Important

No PKG is produced by this repository yet. A valid package requires a real native PS3 port and a working PS3 homebrew toolchain. The original web project must not be described as PS3-compatible merely because it is placed inside a PKG.

See [PS3_PORT_PLAN.md](PS3_PORT_PLAN.md) for the implementation stages.
