# A2Project config deviations from shipping

Owner: Theo. Started 2026-12-05 on the Boss's order (config parity is part of 1:1).
Source of truth: C:/RE/A2/Extracted/A2/Config (the shipping project config). Backup of the pre-parity configs: C:/RE/A2/config_backup_1434.

## Copied VERBATIM from shipping (no deviation)
DefaultGame.ini (whole file: every FeatureFlag as shipped, incl. MothershipAuthEnabled=True and IsDevMode=False; never flip auth/entitlement flags), DefaultInput.ini, DefaultDeviceProfiles.ini, DefaultImGui.ini, DefaultMass.ini, DefaultGameplayTags.ini, Tags/ProgressionGameplayTags.ini, Windows/WindowsEngine.ini, Windows/WindowsGame.ini.
DefaultInput.ini replaced the earlier project file. The earlier file had stock-template values: Gamepad_RightY bInvert=False, mouse capture CapturePermanently_IncludingInitialMouseDown, a DefaultVirtualJoysticks touch interface, bEnableInputDeviceSubsystem, and no Caret console key. Those were not intentional, so it is now shipping again.

## DefaultEngine.ini
The shipping file is kept VERBATIM, and a marked block is appended at the end; later entries override earlier ones. Deviations:
| id | setting | shipping | A2Project | why |
|---|---|---|---|---|
| D1 | CookerSettings bAllowCookedDataInEditorBuilds; cook.AllowCookedDataInEditorBuilds; s.AllowUnversionedContentInEditor | False / unset | True / 1 / 1 | the editor loads the shipping cooked, unversioned packages directly (no uncooked source assets exist) |
| D2 | [AssetRegistry] LoadCookedPackagesWithoutAssetData | default | False | stops the editor sync-loading every cooked package that lacks an IsAsset export during the startup scan |
| D3 | +ClassRedirects ReplicationGraphNode_GridSpatialization3D -> /Script/A2EngineFork | none | added | shipping's forked engine class lives in our A2EngineFork module |
| D4 | [DevOptions.Shaders] NumUnusedShaderCompilingThreads | default | 8 | A2ViewerAids (Maya): 12 ShaderCompileWorkers ran out of memory on this machine (editor-only) |
| D5 | AndroidFileServerRuntimeSettings SecurityToken | AC8B...10E (shipping) | BDBF...BE | the token the A2Project editor generated; kept by Boss order (editor-only setting) |

Earlier project overrides that are now DROPPED, because shipping covers them:
- vr.InstancedStereo=True: shipping already sets it.
- The renderer post-process defaults: these are the shipping values.
- r.Streaming.PoolSize: the project had 2000 in [ConsoleVariables]. Shipping sets 1500 in RendererSettings, which is still a cap and is lower, so it fits the 8 GB GPU.
- GameDefaultMap=Station_Prime: shipping is /Game/EntryLevel. EditorStartupMap is Station_Prime_P in shipping too.
- The AndroidFileServer block: shipping has its own.

## Editor-only project files (not in shipping)
- DefaultEditorPerProjectUserSettings.ini: Live Coding off (bEnabled=False, Startup=Manual). Live Coding locks the module DLLs and stops the team's command-line builds.

## Not copied (out of project-config scope)
- Plugin configs under Extracted/A2/Plugins/*/Config: Wwise BaseWwise.ini and DefaultWwise.ini, Simplygon BaseSimplygon.ini, MetaXRHaptics BaseMetaXRHaptics.ini, and the FilterPlugin.ini files. They belong with their plugins. They get copied when each real plugin replaces its A2Stubs stand-in (e.g. the real OculusXR/MetaXR plugin task).

## Known startup notes with the shipping config (commandlet check 2026-12-05, exit 0)
- "OSS: LoadSubsystemModule([EOS]) failed". Shipping config selects EOS, and the EOS online subsystem plugin is not in A2Project. This is a pending plugin-parity item, not a config change.
- "Feature Flag X wasn't provided a default value" for LoadReplay, CoolFeatureInt/Float/Bool. This is shipping behaviour: these flags have no default in shipping's DefaultGame.ini either.

## Bugsplat (crash upload): disabled in our editor builds
- DefaultEngine.ini carries the shipping [/Script/BugSplatRuntime.BugSplatEditorSettings] section and the DataRouterUrl verbatim (config parity).
- The BugSplat plugin is NOT present or enabled in A2Project, so nothing reads those settings and no crash data leaves this PC.
- If the plugin is reconstructed later (plugin-parity list), it must stay disabled or pointed nowhere in editor builds. Any change that could send data off this PC needs the Boss's approval first.
- Same caveat for the Simplygon settings: the plugin is absent, so the settings are inert.

## Incident: full21 regen overwrote DefaultEngine.ini (restored 2026-12-05)
- The plugin-move regen replaced DefaultEngine.ini with genproject's pre-parity 49-line file. vr.InstancedStereo was lost, and Maya's editor61 crashed at frame 0.
- The file was restored as shipping VERBATIM (lines 1-1505, byte-checked) + the D1-D4 block + D5. The clobbered copy is kept at C:/RE/A2/config_clobbered_full21.ini.
- regen.py now NEVER writes Config/.
