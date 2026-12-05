# A2Project code deviations from shipping (A2-Win64-Shipping.exe)

This file lists every place where the reconstructed code deliberately differs from what the shipping binary does. Config deviations are listed separately in CONFIG_DIFFS.md.

| ID | Where | Shipping | A2Project | Why | Removal plan |
|---|---|---|---|---|---|
| D-CODE-1 | A2InstancedRendering/Private/A2InstancedRenderPools.h (`FA2PoolPolicyBase`) | Monolithic: the pool policies call the engine's `FSharedPoolPolicyData::GetPoolBucketIndex/GetPoolBucketSize` (bucket table 0x1495C1AD0) | `#if IS_MONOLITHIC`: the engine's functions; otherwise a module-local copy using the identical table (verified byte-equal) | Those functions aren't ENGINE_API-exported, so the modular editor build can't link them (build 20 LNK2001) | Export them (ENGINE_API) in UE_A2 during Maya's next engine-header window, then delete the copy |
| D-CODE-2 | Source/NetVars/Public/UNetVarsManager.h | UModuleState::InitNetVars (0x1446E89B0) reads the private, non-reflected bServerInitialized (+0x50) directly | `friend class UModuleState;` in UNetVarsManager | a possibly NON-ORIGINAL access path: the original source may have used friend, a public member, or an inlined accessor. No layout or behavior change (Boss-approved) | revisit if the original access pattern is identified |
