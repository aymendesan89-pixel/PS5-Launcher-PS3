# PS3 controller adapter

This directory contains the first platform-specific DualShock adapter using
PSL1GHT's documented `<io/pad.h>` interface.

## Mapping

- Left stick horizontal axis: steering, normalized to -1..1 with a 12% deadzone.
- R2: throttle (pressure value when available, otherwise digital on/off).
- L2: brake (pressure value when available, otherwise digital on/off).
- Cross (X): handbrake.
- Start: pause.
- Triangle: camera change.

## Integration

Compile `ps3_pad.c` only in the PS3/PSL1GHT target and link with `-lio`.
The adapter depends on the platform-neutral `native/input/game_input.c`.
Call `ps3_pad_init` once, `ps3_pad_poll` once per game frame, and
`ps3_pad_shutdown` during orderly exit.

The adapter caches the last complete sample because PSL1GHT documents that
`ioPadGetData` may return `len == 0` when there is no new input. This avoids
mistaking an unchanged frame for every control being released.

## Current limitation

This is source-level integration against PSL1GHT's public header and sample
API. It has not yet been compiled with a PS3DEV/PSL1GHT toolchain or tested on
a physical DualShock 3. The portable CI workflow does not build a PS3 ELF/SELF
or PKG.
