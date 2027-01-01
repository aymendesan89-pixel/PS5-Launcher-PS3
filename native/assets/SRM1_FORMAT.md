# SRM1 mesh format and GLB converter

Run on the development host:

`python3 tools/glb_to_srm.py input.glb build/assets`

Each mesh primitive becomes an SRM1 file. Header: ASCII magic `SRM1`, little-endian uint32 version (1), vertex count, index count. Each vertex is eight little-endian float32 values: position XYZ, normal XYZ, UV0. Indices are little-endian uint32 triangle indices.

The first converter intentionally supports a conservative subset: GLB 2.0 with an embedded BIN chunk, triangle primitives, float32 POSITION/NORMAL/TEXCOORD_0 and unsigned byte/short/int indices. Missing normals and UVs receive simple defaults. Sparse accessors, external buffers, skins, morph targets, node transforms, materials, and texture conversion are not implemented. The output is an intermediate mesh format; a renderer and texture pipeline are still required before this becomes a playable PS3 scene.
