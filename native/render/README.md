# Mesh renderer submission layer

This layer validates an SRM1 v1 buffer, copies its vertex attributes and indices into caller-owned scratch arrays, and submits one indexed triangle mesh through a backend callback. It keeps the asset format independent from the graphics API and avoids allocations in the frame path.

The current tests use a fake backend to verify the submitted geometry. This is not an RSX renderer: no shader, texture, GPU buffer upload, depth state, camera matrix, or display flip is implemented here. A PS3 backend must be compiled against a pinned PSL1GHT/RSXKit version and tested with the PS3 toolchain before claiming native rendering.
