# Compact data-flow reconstructions

These sketches describe the [current build](2026-12-27-binding-update.md) and carry forward the [earlier December observations](2026-12-15-binding-update.md). Names stand for observed roles. Branches outside the [integration contracts](contracts.md) are omitted. Use [the binding header](../../src/core/game_offsets.h) for numeric values.

## Movement

`PlayerController.Update` selects a movement statistic using sprint state and writes smoothed movement intent. `FixedUpdate` measures speed from successive positions and the fixed time step. On the local path it transforms the movement vector into world space, accounts for other movement contributions and checks the path before moving the Rigidbody.

## Spread and crosshair

The local update and primary shot both pass Rigidbody speed to the controller's spread calculation. The remote update passes measured speed. The game selects the hip or aiming coefficients using animator state.

```text
fraction = clamp(speed, 0, 5) / 5
base = selectedBaseSpread + item.bulletSpread
player.bulletSpread = base * (1 + fraction * selectedMultiplier) + fraction * selectedAdditive
```

`PlayerCrosshair.Update` passes `player.ads` and `player.bulletSpread` to the crosshair handler. The former controller-owned direction arrays and style index no longer describe this path.

## Primary shot

The local update calls the original shot method with the current shot definition. The method calculates spread before checking `useFixedSpread`. Both direction generators receive the result and both contain random sampling. Each direction reaches the four-argument all-hits wrapper, which forwards to the five-argument overload. The game retains hit handling, feedback, ammo accounting and recoil.

## Local shield pair

The deactivation path checks the identity, performs presentation work, clears the controller flag and calls `shieldObject.SetActive(false)`. Only the last two values participate in local restoration.
