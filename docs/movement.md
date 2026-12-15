# Movement

Movement features combine method hooks, runtime metadata, and reversible state patches. They operate only on `PlayerController.LocalInstance` and leave remote players untouched.

## Collision-preserving high-speed movement

High-speed movement runs after the local player's normal `Update` method. It scales the horizontal component of the game's smoothed local movement intent to the configured speed, preserving the direction, vertical component, input gates, and sprint state produced by the original frame.

The original value is restored before the next `Update`, then the override is regenerated from that frame's authentic input. The unchanged `FixedUpdate` consumes the override through its normal `Rigidbody.MovePosition` and raycast obstruction path, so the feature no longer writes the Transform directly or bypasses the controller's collision gate.

## Camera FOV

Custom FOV runs after the original local `Update` and uses only the camera referenced by `PlayerController.cam`; it does not fall back to `Camera.main`. Before the next frame, Hackmatch restores the game-produced value so ADS and weapon FOV calculations continue normally, then reapplies the configured override after the original frame finishes.

## Diagnostics

The optional Movement Graph HUD plots horizontal Rigidbody velocity and measured fixed-step speed, and labels ADS and sprint state. It reads local controller state after the original `Update`; it does not replace `Update` or `FixedUpdate`, alter raycasts, or assign names to unresolved network values.

## Auto sprint

Auto sprint sets the local `PlayerController` sprint-state field immediately before and after its original `Update`. The raw field location is centralized in `game_offsets.h`; remote players and operating-system input are not modified.

## Spawn protection

Disable own spawn protection hides `shieldObject` and clears the paired controller flag, `player_shield_state`. Hackmatch saves both values before the first write and restores them on disable, local-player replacement, session loss or unload. The full game transition also changes global presentation state, so Hackmatch leaves that function alone.

## Gravity and movement statistics

Gravity control changes Unity's scene-wide physics gravity vector and the local player's statistics whose keys contain `gravity`. No gravity sets both to zero. Custom gravity uses the configured vertical acceleration and its magnitude for the local statistics.

This build exposes only the setter for `Rigidbody.useGravity`. Hackmatch cannot save the flag, so it leaves the flag and vertical velocity under game control. The Movement Graph still reads Rigidbody velocity.

## Restoration

Hackmatch saves the original gravity vector, spawn-shield state and controller statistic values before changing them. Disabling the relevant option or losing the local player triggers restoration.

Unload performs an explicit final restoration before render resources and the DLL are released. Item values, movement state, statistic patches, and global gravity are returned to their saved values even if the menu options were still enabled.

Raw field locations used by the statistics path are maintained only in [`game_offsets.h`](../src/core/game_offsets.h). The external update process is described in [updating bindings](updating-bindings.md).
