# 3D transforms

Matrices use column-major storage and column vectors. The provided functions create identity, multiply matrices, create a right-handed perspective projection with OpenGL-style clip depth, create a look-at view matrix, and transform a point to homogeneous clip coordinates.

The projection convention must be reconciled with the selected RSX vertex program before GPU submission. These utilities do not perform clipping, perspective division, viewport mapping, lighting, or RSX state setup.
