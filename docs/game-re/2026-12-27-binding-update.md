# Redmatch 2 build 27617449

Hackmatch 1.2.3 targets the installed Steam build `27617449`, replacing the [December 8 target](2026-12-15-binding-update.md) (`27224601`). Only the three raw native method RVAs and the supported build identifier changed; all seven raw field offsets and every named metadata binding were rechecked and retained. The checks below used local game files and offline disassembly. **In-game behavior remains unverified.**

## Inputs

The installed Steam manifest for app `1280770` reported `buildid` `27617449` and `TargetBuildID` `27617449`, with depot `1280771` manifest `6424639669828238956`. The public branch was not independently queried online in this update.

| File | SHA-256 |
| --- | --- |
| `GameAssembly.dll` | `a2fd8d6de1cade525e88ec9eddb3dc3f79766b56446b772d53f11a77f58e0693` |
| `global-metadata.dat` | `aed98535213d537b4ac8abb06191b2b146fe7122e8e30b6d2834720117245ec7` |

Il2CppDumper 6.7.46 read metadata 24.4 and selected native layout 24.5. The generated `dump.cs`, `il2cpp.h`, and `script.json` were inspected offline; they are not project inputs and are not committed. No running process supplied these bytes.

## Native changes

Each retained method matched one declaration by name and complete generated signature. All three new RVAs are exact function starts in the x64 `.pdata` exception table. [The header](../../src/core/game_offsets.h) owns the production constants.

| Method | Previous RVA | Current RVA | Evidence |
| --- | --- | --- | --- |
| `fire_primary_shot` | `0x1104C50` | `0x11F6470` | `PlayerController` method taking `ItemInfo.ShotInfo`; called from `PlayerController.Update` at `0x11FD6CE`, calls the four-argument `Physics.RaycastAll` wrapper at `0x11F6856`, then handles hits, ammo, feedback and recoil |
| `physics_raycast` | `0x10CCF00` | `0x10CFF00` | Five-argument `Physics.Raycast` returning `bool`; forwards to `PhysicsScene.Raycast` at `0x10CD860` |
| `physics_raycast_all` | `0x10CBC40` | `0x10CEC40` | Five-argument `Physics.RaycastAll` returning `RaycastHit[]`; called by the four-argument wrapper at `0x10CEBF0` from `0x10CEC2B` |

The retained signatures below use descriptive identifiers in place of generated names.

```cpp
void FirePrimaryShot(PlayerController_o*, ItemInfo_ShotInfo_o*, const MethodInfo*);
bool Raycast(UnityEngine_Vector3_o, UnityEngine_Vector3_o, float, int32_t, int32_t, const MethodInfo*);
UnityEngine_RaycastHit_array* RaycastAll(UnityEngine_Vector3_o, UnityEngine_Vector3_o, float,
                                        int32_t, int32_t, const MethodInfo*);
```

The non-allocating raycast overload remains unused. The existing `HOOK_PRESERVE`, `CALL`, and local-shot-scope contracts are unchanged.

## Fields, layouts, and metadata

The seven raw field offsets in `PlayerController` and the identity chain are unchanged from the previous target. Native accesses corroborate their roles:

| Binding | Offset | Check |
| --- | --- | --- |
| `player_shield_state` | `0x100` | Deactivation paths load `shieldObject` at `0x40` and clear the flag at `0x100` (for example `0x11E71AB`/`0x11E71AF`) |
| `player_stats` | `0x108` | `Dictionary<string, StatInfo>` read in both `Update` and `FixedUpdate` |
| `player_movement` | `0x114` | `Vector3` written by `Update` and consumed by `FixedUpdate` |
| `player_sprinting` | `0x15C` | `bool` set and cleared by `Update` and read when choosing a movement statistic |
| `player_measured_speed` | `0x270` | `float` written by `FixedUpdate` (`0x11E5ED6`) and read by `Update` (`0x11FE34D`) before the spread calculation |
| `identity_player_data` | `0x20` | `MyceliumIdentity` backing field of the obfuscated player-data class |
| `player_data_name` | `0x20` | Managed `string` field in that player-data class |

`PlayerController.Update` passes the measured speed to the spread calculation at `0x11E7CF0`, which reads `normalSpread` (`0x68`) and `adsSpread` (`0x6C`) from `ItemInfo`; all eight names in `GameplayItems::spread_names` remain present. Named classes, methods, and fields used by item patching, ESP, movement, camera, and shield restoration all resolve with unchanged names and types, including all 17 IL2CPP exports requested by the adapter. `RaycastHit` still has the 44-byte layout with `collider` at offset `40`, and the two-integer ammo struct still decodes as the second integer minus the first.

## Checks and limits

- Fresh metadata and native-code checks confirm the new hook targets, preserved call chain, raw field roles, and named lookup paths.
- `scripts\build_release.bat`, all three CTest suites (`feature_limits`, `config_manager`, `build_info`), and `scripts\test_installer.ps1` passed with Visual Studio 2026 (VS 18 Community, MSVC 19.52) and warnings treated as errors. A compiled detector check against a copy of the installed Steam manifest reported `current=27617449`, `supported=27617449`, and `compatible=1` with the new RVAs.
- The deterministic UI preview could not render a screenshot in this non-interactive session (`ui::init_logo` failed during Direct2D SVG rasterization); it builds cleanly with the same MSVC toolchain.
- Runtime hook or binding changes still require an explicit in-game check against build `27617449`: startup with all features disabled, menu and resize, primary-shot scoping, single-hit validation and hooked all-hits queries, moving and stationary spread restoration, item switching and crosshair refresh, movement and gravity restoration, ESP names and teams, respawn/session loss, and clean unload.
