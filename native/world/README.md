# Track and road sampling

The portable track module stores a road as connected centerline segments. Each
segment has a half-width, road grip, and off-road grip. A query finds the
nearest clamped point on the polyline and reports lateral offset, road-boundary
status, and the grip value for that surface.

This is a collision/query foundation, not a complete rigid-body collision
solver. Segment joins are currently nearest-segment based; production tracks
will need authored junction handling, barriers, kerbs, terrain meshes, and
vehicle footprint collision.
