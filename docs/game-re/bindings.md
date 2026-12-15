# Production binding inventory

[`game_offsets.h`](../../src/core/game_offsets.h) owns the build ID, method RVAs and field offsets. The [December update](2026-12-15-binding-update.md) records the changes and verification limits. These raw bindings require a matching installed build.

## Native methods

| Binding | Identity | Use | Mode |
| --- | --- | --- | --- |
| `fire_primary_shot` | `PlayerController` method taking `ItemInfo.ShotInfo` | Preserve the original invocation and scope nested queries to the local player | `HOOK_PRESERVE` |
| `physics_raycast` | Five-argument `Physics.Raycast` returning `bool` | Validate a shot through the original function | `CALL` |
| `physics_raycast_all` | Five-argument `Physics.RaycastAll` returning `RaycastHit[]` | Preserve the query outside the local shot scope | `HOOK_PRESERVE` |

Both Unity overloads take two `Vector3` values, a distance, a layer mask and a trigger policy. Their native signatures also carry the trailing method pointer. `PlayerController.Update` is resolved by name with zero managed arguments. Its mode remains `HOOK_PRESERVE`.

## Raw fields

| Binding | Owner and type | Evidence |
| --- | --- | --- |
| `identity_player_data` | `MyceliumIdentity`, reference | The outline's `identity` field leads to the same player-data type as before |
| `player_data_name` | Player data, managed string | Same string field in the referenced type. Confirm the displayed name in game |
| `player_shield_state` | `PlayerController`, bool | The deactivation path clears the flag and hides `shieldObject` |
| `player_stats` | `PlayerController`, `Dictionary<string, StatInfo>` | Both update loops read the dictionary. Check individual keys in game |
| `player_movement` | `PlayerController`, `Vector3` | `Update` writes movement intent and `FixedUpdate` consumes it |
| `player_sprinting` | `PlayerController`, bool | `Update` sets and clears it and reads it when choosing a movement statistic |
| `player_measured_speed` | `PlayerController`, float | `FixedUpdate` divides displacement magnitude by the fixed time step |

The item array, item definition, aiming state and spread inputs use named metadata. Crosshair transforms and the old style index have no production bindings.

## Layout checks

Compare the generated object header, boxed payload, array bounds and data start, UTF-16 string prefix, dictionary prefix and entry layout, `MethodInfo` and every `RaycastHit` member with the C++ declarations. Recheck the two-word item counter representation separately. A matching layout cannot establish the lifetime of an object or the meaning of its live value.
