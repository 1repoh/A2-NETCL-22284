# Known gaps

What this reconstruction deliberately does **not** do yet. If something on this
list is missing or broken for you, that is expected. Please don't rebuild it
from scratch without checking here first. Code-level deviations from shipping
are in `CODE_DEVIATIONS.md`. Config deviations are in `CONFIG_DIFFS.md`.

## No audio (by design, for now)

`Plugins/Wwise` holds the integration source and editor content, but **not** the
Audiokinetic Wwise SDK. `Plugins/Wwise/ThirdParty/` is excluded by the
integration's own `.gitignore` (`**/ThirdParty/*`), and `Binaries/` is build
output. The SDK is Audiokinetic's licensed software and is not redistributable
from this repository. Without it, the only sound engine backend that works is
`WwiseSoundEngine_Null`: its API calls return `nullptr` or do nothing, so the
game runs silently.

To get real audio, install the matching SDK yourself through the Audiokinetic
Launcher. The exact version is **Wwise 2023.1.5.8522** (`Wwise.uplugin`,
`VersionName 2023.1.5.8522.3070`), Windows `x64_vc170` libraries. Put it at
`Plugins/Wwise/ThirdParty/`.

## VR comes from the engine fork, not this repo

OculusXR is **not** stubbed. Since commit `f8904c7` the project enables the
engine's own `OculusXR` plugin. The custom engine fork includes both the plugin
(`Engine/Plugins/Runtime/OculusXR/OculusXR`) and the runtime
(`Engine/Binaries/ThirdParty/Oculus/OVRPlugin/OVRPlugin/Win64/OVRPlugin.dll`),
so VR works on the fork.

If OculusXR headers are missing or `OVRPlugin.dll` cannot be found, you are not
on the fork. That can be a stock engine or an older checkout that still has the
removed `A2Stubs` OculusXRHMD stand-in.

## No online services

The EOS client secrets, `SecurityToken` and BugSplat secret in
`Config/DefaultEngine.ini` are `<REDACTED>` (see `CONFIG_DIFFS.md`). The EOS
online subsystem plugin is also absent. Login, Mothership auth, cloud projects
and crash upload will not work.

## Embedded browser on Windows Server

`WebBrowserWidget` (CEF) fails to load `libcef.dll` with error **126** on Windows
Server SKUs, because media components it depends on are missing. Install the
*Media Foundation* / *Server Media Foundation* feature, or ignore it: browser
widgets are not needed to load levels.

## Not in this repository

| Item | Why | How to get it |
|---|---|---|
| The custom engine fork | Licensee-only | See `docs/SETUP.md` §1 |
| Prebuilt `Binaries/` for the project or plugins | Build output. It would also be tied to one engine build | Build locally (`BuildAll.bat`) |
| Wwise SDK | Third-party licensed binaries | Audiokinetic Launcher |
| Engine-side warning fixes | Engine source is licensee-only | See `docs/SETUP.md`, "Toolchain" |
