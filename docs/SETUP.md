# Setup

How to get A2 building from a clean machine. Expect this to take an afternoon,
mostly waiting on the engine compile.

## What you need before you start

| Requirement | Notes |
|---|---|
| Windows 10/11, x64 | The project targets Win64; there is no other target here |
| Visual Studio 2022 | With **Desktop development with C++** and **Game development with C++**. The .NET desktop workload is needed for UnrealBuildTool |
| ~200 GB free disk | Engine source + build artifacts dwarf this repo. The engine alone is well over 100 GB built |
| 32 GB RAM recommended | 16 GB works but shader compilation will hurt |
| The custom engine fork | See below — a stock Epic Launcher engine will **not** work |
| The cooked content | See below — not distributed with this repo |

## Toolchain

The fork commit is not public, so it cannot be pinned here. These combinations
are known to build `A2Editor`:

| | Maintainer machine | External report (A2-NETCL-22284) |
|---|---|---|
| OS | Windows 11 | Windows Server 2022 |
| MSVC | 14.51 (VS 2022 toolchain 14.51.36260) | 14.38 |
| Windows SDK | 10.0.18362.0 | — |

**MSVC C4756 under warnings-as-errors.** Newer MSVC flags intentional
`INFINITY` constants as "overflow in constant arithmetic" (C4756). The project
already handles its own case (`Plugins/UnrealImGui/.../ImGuiImplementation.cpp`).
The engine fork may hit the same warning in its own `.cpp` files. If it does,
add `#pragma warning(disable : 4756)` to the reported files in your engine tree.
Those are engine changes, so they stay in your engine tree and are not committed
here.

## 1. The engine

This project is pinned to a specific engine by GUID:

```json
"EngineAssociation": "{148A3847-462B-4395-816E-F0B3B628A86B}"
```

That is a **custom fork of Unreal Engine 5.4.2** (Meta/Oculus `oculus-5.4.2`
lineage) with A2-specific changes. A stock engine from the Epic Games Launcher
will fail to link: several reconstructed call sites reach engine symbols that
the shipping monolithic build inlines but that are not `ENGINE_API`-exported in
a modular build. `CODE_DEVIATIONS.md` D-CODE-1 is one example.

Engine source access requires an Epic Games account linked to GitHub and
acceptance of the Unreal Engine EULA, which puts you in the `EpicGames`
organisation. The engine fork is distributed privately to licensees only — ask
the maintainer for access; it is not in this repository and will not be.

Once you have the engine:

```bat
cd <engine root>
Setup.bat
GenerateProjectFiles.bat
```

Build `UE5` / `Development Editor` / `Win64` in Visual Studio. This is the long
part.

Then build **ShaderCompileWorker**. It is not part of the `UE5` editor target,
and without it the editor exits during init with `Couldn't launch
ShaderCompileWorker.exe` (`RequestExitWithStatus(1)`):

```bat
Engine\Build\BatchFiles\Build.bat ShaderCompileWorker Win64 Development
```

Then register the engine so the GUID resolves — easiest is to right-click
`A2.uproject`, choose **Switch Unreal Engine version**, and point it at your
engine root. That rewrites the GUID in `A2.uproject` to match your local
registration; do not commit that change.

## 2. The content

`Content/` is **not in this repo** and is gitignored. It is ~7 GB of **cooked,
unversioned** packages taken from the shipping build — there are no uncooked
source assets for this project, because it was reconstructed from a shipped
game rather than authored.

Place the extracted `Content/` directory at the repository root, so you have
`A2Project/Content/...` alongside `Source/` and `Config/`.

The editor is configured to load cooked data directly. These are the settings
that make that work, all logged as deviations in `CODE_DEVIATIONS.md`:

- `bAllowCookedDataInEditorBuilds=True`
- `cook.AllowCookedDataInEditorBuilds=1`
- `s.AllowUnversionedContentInEditor=1`
- `[AssetRegistry] LoadCookedPackagesWithoutAssetData=False` — without this the
  editor sync-loads every cooked package lacking an `IsAsset` export during
  startup, which takes an extremely long time

Without `Content/`, the project still compiles and the editor still opens — you
just get an empty world.

**`Content/LevelDefinitions/ProjectMapping.json` is required.**
`USandboxProjectManager::Initialize()` raises a `Fatal` if the file is missing or
does not parse. This is shipping behaviour (0x1446e0ed0), not a bug. Make sure
your `Content/` includes it.

## 3. Generate and build the project

```bat
cd <this repo>
```

Right-click `A2.uproject` → **Generate Visual Studio project files**, then open
`A2.sln` and build:

- Configuration: **Development Editor**
- Platform: **Win64**
- Target: **A2Editor**

Or from a command prompt, which also builds ShaderCompileWorker:

```bat
BuildAll.bat <engine root>
```

Live Coding is deliberately disabled
(`Config/DefaultEditorPerProjectUserSettings.ini`, `bEnabled=False`,
`Startup=Manual`) because it locks module DLLs and breaks command-line builds.
Leave it off.

## 4. Running

Open `A2.uproject`. With content in place the editor startup map is
`Station_Prime_P`.

If you launch from the command line, **give the absolute path to
`A2.uproject`**:

```bat
<engine root>\Engine\Binaries\Win64\UnrealEditor.exe C:\path\to\A2Project\A2.uproject
```

Unreal derives `FPaths::ProjectDir()` from that argument. A relative path is
resolved against `Engine/Binaries/Win64`, not your shell's directory, so it
gives a literal `../../../../<dir>/`. `Content/`, `Config/` and `Intermediate/`
then resolve to the wrong place. This is engine behaviour, not project code.

This is a **VR title** — `XRBase`, `OculusUtils` and `vr.InstancedStereo` are
all active. It will run flat for inspection, but anything VR-specific wants a
headset.

## Troubleshooting

**Editor exits during init: `Couldn't launch ShaderCompileWorker.exe`**
Build it: `Engine\Build\BatchFiles\Build.bat ShaderCompileWorker Win64 Development`,
or use `BuildAll.bat`.

**Fatal: `Project Mapping failed file not located`**
`Content/LevelDefinitions/ProjectMapping.json` is missing. See §2.

**Content or config not found, paths contain `../../../../`**
You launched with a relative `.uproject` path. See §4.

**No sound, no online, `libcef` error 126, or OculusXR/`OVRPlugin.dll` missing**
Expected. See `KNOWN_GAPS.md`.

**`LNK2001` on engine symbols, e.g. `GetPoolBucketIndex`**
You are building against a stock engine. See `CODE_DEVIATIONS.md` D-CODE-1 —
the modular path exists for exactly this, but you still need the fork for the
rest.

**Editor hangs on startup, scanning assets forever**
`LoadCookedPackagesWithoutAssetData` is not set to `False`. Check that your
`Config/DefaultEngine.ini` still has the appended A2 block at the end.

**Shader compiler runs out of memory**
`NumUnusedShaderCompilingThreads=8` in `[DevOptions.Shaders]` reduces worker
count. Raise it to free more cores, lower it if you have less RAM.

**Online / EOS features fail to connect**
Expected. The EOS `ClientSecret` values, `SecurityToken` and BugSplat secret in
`Config/DefaultEngine.ini` are `<REDACTED>` — they were the publisher's live
credentials and were removed before this repo was made public. Supply your own
EOS artifact if you need online, and do not commit it.

**Git wants to change every file the moment you clone**
Your Git is rewriting line endings. `.gitattributes` sets `* -text` to prevent
exactly this; make sure you did not override it with a global
`core.autocrlf=true` plus `--no-attributes`, and do not "normalise" the repo.
Config parity is a byte comparison.
