# Source-used contracts

The [current binding record](2026-12-15-binding-update.md) identifies the game files and the checks still needed in game. The [inventory](bindings.md) links each raw binding to the evidence for its use.

## Player lifecycle and movement

- `OBSERVE_ONLY` for `PlayerController.Start`. The owner path assigns `LocalInstance`. Read it again on replacement or session loss. Never force ownership or call initialization manually.
- `HOOK_PRESERVE` for the metadata-resolved `PlayerController.Update`. Always run the original. Limit changes to the current local instance. Restore the previous movement and camera overrides before the original frame and reapply them after it.
- `OBSERVE_ONLY` for `FixedUpdate`. It measures speed and applies local movement through the controller's collision checks. Leave its raycast, timing and `MovePosition` call intact.
- `BIND` for the local sprint flag. The original update still evaluates input, aiming and item rules. The flag is experimental and establishes no network authority.

## Primary shot and raycasts

`HOOK_PRESERVE` applies only around a genuine primary shot. Preserve the original call and its ordering. The nested all-hits query may change direction only inside that local scope. Preserve the origin, distance, mask, trigger policy, results and ordering. The single-hit overload remains a direct validation call. Leave non-allocating queries untouched.

Do not fabricate shots, replay results, mutate damage, change remote controllers or infer server acceptance from client behavior.

## Spread and crosshair

`BIND` applies to the saved local item, definition, shot and controller values. Save all definition inputs before changing any of them. Restore the saved values on disable, player change, session loss and unload.

The old spread and crosshair call contracts are retired. The controller now supplies speed to its spread calculation. `PlayerCrosshair.Update` reads the result and the aiming state. Both paths are `OBSERVE_ONLY`. Let the game refresh them on its next update.

## Shield and gravity

`BIND` applies to the local shield flag and `shieldObject` activity together. The game transition also affects global presentation. Do not call it or infer server-side protection from the local flag.

Save the original physics gravity vector and the local statistics before changing them. Skip changes whose original value cannot be read. Leave `Rigidbody.useGravity` alone while the getter is absent.
