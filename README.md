# A2-NETCL-22284

Reconstructed Unreal Engine source for **A2**, rebuilt against `A2-Win64-Shipping.exe`.
The goal is 1:1 parity with the shipping binary: code, class layouts and project config.

This is a private working repository. It holds **source and config only** — no engine,
no cooked content, no build output.

## Getting started

- **[docs/START-HERE.md](docs/START-HERE.md)** — plain-language setup, no prior experience assumed
- **[docs/SETUP.md](docs/SETUP.md)** — the same build, for people who already know Unreal
- **[CLAUDE.md](CLAUDE.md)** — context for AI agents working in this repo

Two things are **not** in this repository and must be obtained separately: the
custom engine fork (privately, licensees only) and the ~7 GB of cooked content
from the shipping build.

## What is in here

| Path | Contents |
|---|---|
| `Source/` | The ten game modules (`A2`, `SandboxEngine`, `AAProgression`, `NetVars`, `Luau`, `A2ImGui`, `AAFileWatcher`, `AAMass`, `AALevelEditor_Minimal`, `OculusUtils`) plus `ThirdParty/LuauLib` |
| `Plugins/` | `A2Stubs`, `A2InstancedRendering`, `A2Rendering`, `A2Shaders`, `A2DevTools`, `A2ForkCompat`, `A2ViewerAids`, `UnrealImGui` |
| `Config/` | Project `.ini` files, kept shipping-verbatim except where `CONFIG_DIFFS.md` records a deviation |
| `A2.uproject` | Module and plugin manifest |
| `CODE_DEVIATIONS.md` | Every deliberate difference between this code and the shipping binary, with a removal plan |
| `CONFIG_DIFFS.md` | Every deliberate difference in project config, with the shipping value alongside |
| `docs/` | Setup guides |

## What is deliberately not in here

`.gitignore` excludes `Content/`, `Binaries/`, `Intermediate/`, `Saved/`, `DerivedDataCache/`
and the generated Visual Studio files. `Content/` in particular is ~7 GB of shipping cooked,
unversioned packages — it is extracted from the shipping build, not authored here, and must be
supplied locally.

## Building

Needs the custom engine build this project is associated with (`EngineAssociation`
`{148A3847-462B-4395-816E-F0B3B628A86B}`), not a stock Epic Launcher engine. Several
deviations in `CODE_DEVIATIONS.md` exist specifically because symbols the shipping
monolithic build inlines are not `ENGINE_API`-exported in a modular editor build.

With the engine and `Content/` in place, run `BuildAll.bat <engine root>`. It builds
`ShaderCompileWorker` (the editor will not start without it) and then `A2Editor`. Launch
the editor with an **absolute** path to `A2.uproject`. Toolchain notes and troubleshooting
are in [docs/SETUP.md](docs/SETUP.md).

No audio and no online services are expected. VR needs the engine fork. See
**[KNOWN_GAPS.md](KNOWN_GAPS.md)** before trying to fix them.

## Line endings

`.gitattributes` sets `* -text`, so Git stores and checks out every file byte-for-byte.
Do not remove it: config parity is checked by byte comparison against the shipping config,
and an autocrlf clone would silently fail that check.

## Conventions

- Reconstructed files carry a `// @reconstructed` header; many also cite the shipping
  address of the function or global they correspond to.
- Any intentional divergence from shipping goes in `CODE_DEVIATIONS.md` or `CONFIG_DIFFS.md`
  **before** it is committed, with the reason and how it gets removed.
