# Native mesh asset loading

The host-side GLB converter writes SRM1 v1 files. `srm1_loader.c` validates a complete SRM1 byte buffer and exposes checked vertex/index accessors. The loader is platform-neutral and does not allocate memory; the caller owns and must keep the input buffer alive for as long as the view is used.

The current format stores float32 position XYZ, normal XYZ and UV0 per vertex, followed by uint32 indices. The loader rejects unsupported versions, malformed sizes, non-finite vertex attributes, non-triangle index counts and out-of-range indices. This is asset parsing only; it does not upload data to RSX or draw a mesh.
