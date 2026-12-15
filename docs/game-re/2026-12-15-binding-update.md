# Redmatch 2 build 27224601

Hackmatch 1.2.2 targets the December 8 public build, replacing the [September target](2026-09-22-binding-update.md). The checks below used local files and the native preview. **In-game behavior remains unverified.**

## Inputs

The installed Steam manifest for app `1280770` matched the [public branch](https://steamdb.info/app/1280770/depots/). Depot `1280771` listed manifest `8828472310221000262`.

| File | SHA-256 |
| --- | --- |
| `GameAssembly.dll` | `aedabbc8ab366c80f2ad0b795439ad4f9330bf995368dde48b513e43f5fb1e3c` |
| `global-metadata.dat` | `a9588208bee70a562aca1f59e936a75c831ead508bfbc0f8360e648a2d1ba49e` |

Il2CppDumper 6.7.46 read metadata 24.4 and selected native layout 24.5. ReAgentLive 0.9.0 (`12c0dd6`) read an offline image mapped at the preferred x64 base, `0x180000000`. Each section was checked against the file. No running process supplied these bytes.

## Native changes

Each retained method matched one declaration by name and full generated signature. Its address also matched the start of a function in the x64 exception table. These values record the migration. [The header](../../src/core/game_offsets.h) owns the production constants.

| Method | September RVA | December RVA | Evidence |
| --- | --- | --- | --- |
| `fire_primary_shot` | `0x110D0B0` | `0x1104C50` | Local update calls the same shot method. The pellet loop still reaches the all-hits wrapper and sorts hits |
| `physics_raycast` | `0x10959A0` | `0x10CCF00` | Single-hit overload with a Boolean return, forwarding to the physics scene |
| `physics_raycast_all` | `0x1094750` | `0x10CBC40` | The four-argument wrapper still forwards to this array-returning overload |
| `compute_weapon_spread` | `0x11059B0` | Removed | The native method now takes a speed argument. The game calls it in both the controller update and the shot path |
| `update_crosshair_spread` | `0x1107A70` | Removed | `PlayerCrosshair.Update` now reads the controller's aiming state and spread |

The retained signatures below use descriptive identifiers in place of generated names.

```cpp
void FirePrimaryShot(PlayerController_o*, ItemInfo_ShotInfo_o*, const MethodInfo*);
bool Raycast(UnityEngine_Vector3_o, UnityEngine_Vector3_o, float, int32_t, int32_t, const MethodInfo*);
UnityEngine_RaycastHit_array* RaycastAll(UnityEngine_Vector3_o, UnityEngine_Vector3_o, float,
                                       int32_t, int32_t, const MethodInfo*);
```

## Fields and restoration

The five retained controller fields matched their earlier identifiers and types. The [data flow](raw-decompiles.md) confirms the roles of the movement vector, measured speed, sprint state, statistics and shield state.

| Controller field | September | December |
| --- | --- | --- |
| Shield state | `0x10C` | `0x100` |
| Statistics | `0x110` | `0x108` |
| Movement intent | `0x11C` | `0x114` |
| Sprint state | `0x164` | `0x15C` |
| Measured speed | `0x280` | `0x270` |

Both identity-chain offsets remain `0x20`. The first points from the identity to player data and the second to a managed string. Name and team display still need a live check.

The old raw inventory, selected index, item definition, Rigidbody, ADS, crosshair array and style offsets are gone. Diagnostics read `ads` by name. The item snapshot includes `movementSpreadAdditive` and `adsMovementSpreadAdditive` alongside the original six floats. Restoring those inputs leaves the next calculation and crosshair update to the game.

The physics module has a setter for `Rigidbody.useGravity` but no getter. The old code could never capture its original value. Gravity control now uses only the readable scene gravity vector and local statistics. The Rigidbody flag and velocity are left to the game.

## Checks and limits

- The game DLL exports all 17 symbols requested by the IL2CPP adapter. The declarations cover all 6 explicit class lookups, 22 distinct named methods and 37 distinct owner/field pairs.
- MSVC compiled 50 layout checks against the generated header, including the 7 remaining raw fields, object and string prefixes, array bounds and data, dictionary entries, `MethodInfo` and `RaycastHit`. The item counter still decodes as the second integer minus the first.
- The Release build, CTest and isolated installer fixtures passed. The Config preview showed version 1.2.2 and build 27224601. The compiled detector recognized the installed manifest, distinguished a queued update from the installed build and rejected incomplete or duplicate IDs.
- [Runtime checks](../updating-bindings.md#validate-the-update) remain open. Check startup, menu and resize, local shot scope, moving and stationary spread, item switching, crosshair refresh, movement, gravity, player labels, respawn, session loss and unload in a controlled game session.
