# Game reverse-engineering notes

Hackmatch targets Redmatch 2 Steam build `27617449` on Windows x64. The [December update record](2026-12-27-binding-update.md) covers the current game files, changed bindings and outstanding in-game checks. The [earlier December record](2026-12-15-binding-update.md) covers `27224601`, and the [September record](2026-09-22-binding-update.md) covers `24496548`.

The full research workspace is ignored. If `reverse_docs/README.md` exists locally, use its contracts for historical context. Its addresses and calling conventions describe the July build. Read the current evidence in this order.

1. [`bindings.md`](bindings.md) for each production binding and its evidence.
2. [`contracts.md`](contracts.md) for integration constraints and confidence.
3. [`raw-decompiles.md`](raw-decompiles.md) for compact C-like reconstructions of the relevant data flow.

`src/core/game_offsets.h` is the production authority for numeric values. These notes explain why a value exists; they must not become a second source of constants.

## Address rules

- RVA is relative to the module image base.
- VA is image base plus RVA.
- A file offset is not interchangeable with either value.
- Stable IL2CPP members are resolved by metadata name and are not duplicated here.
- Raw hooks and raw-layout ESP paths fail closed when the installed Steam build differs from `supported_build`.

## Integration modes

- `BIND`: read or write a verified field in its documented owner and lifecycle.
- `CALL`: invoke the original function only with its authentic preconditions.
- `HOOK_PRESERVE`: detour while always preserving original execution, ABI, ordering, and ownership gates.
- `OBSERVE_ONLY`: evidence is useful for understanding but insufficient for mutation.
- `REJECT`: known unsafe or semantically unsupported use.

All persistent writes must be snapshotted and restored on disable, player replacement, session loss, and unload.
