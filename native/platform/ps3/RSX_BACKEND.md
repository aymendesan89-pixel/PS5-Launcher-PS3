# Native PS3 RSX mesh backend

This is the first concrete graphics backend for the native port. It targets
PSL1GHT plus the public rsxkit v0.1 API (MIT):
https://github.com/ricowp81/rsxkit

## Implemented
- Allocates and maps a 1 MB-aligned vertex buffer visible to the RSX.
- Begins/ends double-buffered RSX frames and clears colour/depth.
- Transforms XYZ positions using a caller-supplied column-major view-projection matrix.
- Expands indexed triangles into rsxkit's triangle stream and submits them with depth testing/writes and vertex colour.
- Exposes a `MeshRenderBackend` callback adapter, so the portable SRM1 mesh submission layer can feed the PS3 backend. The adapter currently renders meshes in solid white; per-material colour and texture binding are next.
- Adds `ps3_rsxkit_backend_submit_srm1()` as a one-call path to clear a frame, validate/convert one SRM1 mesh through the portable loader, submit it to RSX, and end the frame.
- Adds configurable `GameMaterial` and `GameDirectionalLight` values. The current PS3 adapter applies the CPU lighting result as a single flat colour per submitted mesh; it is a basic material/lighting path, not per-pixel PBR, and `roughness` does not yet affect shading.
- Uses a per-frame vertex-buffer cursor so later mesh submissions do not overwrite vertices still referenced by earlier queued RSX draws.

## Limits
- Untextured: SRM1 UVs and normals are not yet used by a material shader.
- The caller supplies the view-projection matrix.
- A triangle with a vertex behind the camera is rejected rather than clipped.
- No scene manager, texture upload, lighting shader, audio, or full game loop.
- Not yet compiled with PS3DEV/PSL1GHT or tested on PS3 hardware. Portable CI does not validate this backend.

## Build
Install matching PS3DEV/PSL1GHT and build upstream rsxkit v0.1 first.
Compile the backend object with the repository Makefile:

    make -C native/platform/ps3 PSL1GHT=/path/to/psl1ght RSXKIT=/path/to/rsxkit

This compiles the backend plus the portable mesh renderer and SRM1 loader objects. A game entry point, full link, SELF, and PKG remain separate tasks. For a final executable, link librsxkit.a
before -lrsx -lgcm_sys -lio -lsysutil -lrt -llv2 -lm.
Pin the upstream rsxkit revision for reproducible release builds.
