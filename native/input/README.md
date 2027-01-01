# Input abstraction

This layer defines normalized controls and maps them into vehicle physics. It intentionally contains no PS3 SDK calls.

## Planned DualShock 3 mapping

The PS3 platform adapter will read the controller through the selected PSL1GHT/libpad API and normalize values as follows:

- Left stick X: steering (-1 to +1).
- R2: throttle (0 to 1).
- L2: brake (0 to 1).
- X: handbrake (digital fallback; may be remapped in settings).
- Start: pause.
- Triangle: camera view.

The adapter must use the exact button/axis definitions from the installed PSL1GHT headers. No SDK numeric button masks are hard-coded here, avoiding incorrect mappings across API versions.

## Deadzone recommendation

For analog steering, apply a 0.10–0.15 deadzone in the platform adapter, then rescale the remaining range to 0..1. Trigger pressure should be normalized from the controller's reported range and clamped before calling `game_input_clamp`.
