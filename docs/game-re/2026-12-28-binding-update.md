# Redmatch 2 build 27728707

Hackmatch 1.2.4 targets the installed Steam build `27728707`, replacing [build 27617449](2026-12-27-binding-update.md). All three raw native method RVAs and the supported build identifier moved; all seven raw field offsets and every named metadata binding were rechecked and retained. The checks below used local game files and offline disassembly. **In-game behavior remains unverified.**

## Inputs

The installed Steam manifest for app `1280770` reported `buildid` `27728707` and depot `1280771` manifest `5679966769952894488`.

| File | SHA-256 |
| --- | --- |
| `GameAssembly.dll` | `14ac096e5b7f16fa9079660379c34436847bd524435863fd6ab449049e770847` |
| `global-metadata.dat` | `6ffeca445709604851048df1da787a4987ef6a234b8584850d642c02f44f40a0` |

Il2CppDumper 6.7.46 read metadata 24.4 and selected native layout 24.5. The generated `dump.cs`, `il2cpp.h`, and `script.json` were inspected offline; they are not project inputs and are not committed. No running process supplied these bytes.

## Native changes

Each retained method matched one declaration by name and complete generated signature. All three new RVAs are exact function starts in the x64 `.pdata` exception table. [The header](../../src/core/game_offsets.h) owns the production constants.

| Method | Previous RVA | Current RVA | Evidence |
| --- | --- | --- | --- |
| `fire_primary_shot` | `0x11F6470` | `0x3D00C0` | `PlayerController` method taking `ItemInfo.ShotInfo`; called from `PlayerController.Update` (`0x3D5D90`) at `0x3D77C2`, calls the four-argument `Physics.RaycastAll` wrapper (`0x231CFE0`) at `0x3D04B6`, then handles hits, ammo, feedback and recoil |
| `physics_raycast` | `0x10CFF00` | `0x231E2F0` | Five-argument `Physics.Raycast` returning `bool`; forwards to `PhysicsScene.Raycast` at `0x231BC50` |
| `physics_raycast_all` | `0x10CEC40` | `0x231D030` | Five-argument `Physics.RaycastAll` returning `RaycastHit[]`; called by the four-argument wrapper at `0x231D01B` |

The retained signatures below use descriptive identifiers in place of generated names.

```cpp
void FirePrimaryShot(PlayerController_o*, ItemInfo_ShotInfo_o*, const MethodInfo*);
bool Raycast(UnityEngine_Vector3_o, UnityEngine_Vector3_o, float, int32_t, int32_t, const MethodInfo*);
UnityEngine_RaycastHit_array* RaycastAll(UnityEngine_Vector3_o, UnityEngine_Vector3_o, float,
                                         int32_t, int32_t, const MethodInfo*);
```

The non-allocating raycast overload remains unused. The existing `HOOK_PRESERVE`, `CALL`, and local-shot-scope contracts are unchanged.

## Fields, layouts, and metadata

The seven raw field offsets in `PlayerController` and the identity chain are unchanged. Native accesses corroborate their roles:

| Binding | Offset | Check |
| --- | --- | --- |
| `player_shield_state` | `0x100` | `bool` read in update/deactivation paths (for example `0x3C4824`) |
| `player_stats` | `0x108` | `Dictionary<string, StatInfo>` read in both `Update` and `FixedUpdate` (`0x3D6611`, `0x3C4452`) |
| `player_movement` | `0x114` | `Vector3` written by `Update` and consumed by `FixedUpdate` (`0x3D6304`, `0x3C414E`) |
| `player_sprinting` | `0x15C` | `bool` set and cleared by `Update` (`0x3D6A3E`, `0x3D6B24`) |
| `player_measured_speed` | `0x270` | `float` written by `FixedUpdate` (`0x3C3F5E`) and read by `Update` (`0x3C3F0D`) |
| `identity_player_data` | `0x20` | `MyceliumIdentity` backing field of the obfuscated player-data class |
| `player_data_name` | `0x20` | Managed `string` field in that player-data class |

All eight names in `GameplayItems::spread_names` remain on `ItemInfo`. Named classes, methods, and fields used by item patching, ESP, movement, camera, and shield restoration all resolve with unchanged names and types, including all 17 IL2CPP exports requested by the adapter. `RaycastHit` still has the 44-byte layout with `collider` at offset `40`, and the two-integer ammo struct still decodes as the second integer minus the first.

## Checks and limits

- Fresh metadata and native-code checks confirm the new hook targets, preserved call chain, raw field roles, and named lookup paths.
- `scripts\build_release.bat`, all three CTest suites (`feature_limits`, `config_manager`, `build_info`), and `scripts\test_installer.ps1` passed with Visual Studio 2026 (VS 18 Community, MSVC 19.52) and warnings treated as errors. A compiled detector check against a copy of the installed Steam manifest reported `current=27728707`, `supported=27728707`, and `compatible=1` with the new RVAs.
- Runtime hook or binding changes still require an explicit in-game check against build `27728707`: startup with all features disabled, menu and resize, primary-shot scoping, single-hit validation and hooked all-hits queries, moving and stationary spread restoration, item switching and crosshair refresh, movement and gravity restoration, ESP names and teams, respawn/session loss, and clean unload.
