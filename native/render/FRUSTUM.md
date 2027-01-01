# Frustum culling

Extracts six normalized planes from a column-major view-projection matrix and tests axis-aligned bounding boxes using the positive-vertex method. This is CPU-side visibility rejection intended to skip meshes outside the camera view before submission.

The extraction assumes the projection's clip-space depth range is -1 to +1. If the selected RSX vertex program uses a different clip convention, update the near-plane extraction and tests accordingly. Culling is conservative for AABBs and does not replace GPU clipping.
