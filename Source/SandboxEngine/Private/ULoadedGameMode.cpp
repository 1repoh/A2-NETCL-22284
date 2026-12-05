// @reconstructed
// NOTE: done: EnterImportanceVolume, ExitImportanceVolume, GetSlotID (all inlined into their exec thunks).
// NOTE: left: PushNetVars native push (TODO ida 0x1446720F0). No ctor/virtual dump exists for this class.
// NOTE: finding: importance volume toggles a per-prefab flag in USandboxEngine::LODSystem's native LOD table (entry +0x19).
// NOTE: finding: the NetVarsManager lookup has a global override (byte_149C08590 / qword_149C08598) used before GetSubsystem.
#include "ULoadedGameMode.h"
#include "AModuleSlot.h"
#include "USandboxEngine.h"
#include "UPrefabLODSystem.h"
#include "UPrefabComponent.h"
#include "UNetVarsManager.h"
#include "Engine/World.h"
#include "Engine/GameInstance.h"

// native thunk 0x1446acb90
void ULoadedGameMode::EnterImportanceVolume()
{
	UPrefabLODSystem* LODSystem = ObjectPrefabManagerSystem->LODSystem;
	for (UPrefabComponent* Prefab : loadedPrefabs)
	{
		if (Prefab->LODIndex != INDEX_NONE)
		{
			LODSystem->LODEntries[Prefab->LODIndex].bInImportanceVolume = true;
		}
	}
}

// native thunk 0x1446acbb0
void ULoadedGameMode::ExitImportanceVolume()
{
	UPrefabLODSystem* LODSystem = ObjectPrefabManagerSystem->LODSystem;
	for (UPrefabComponent* Prefab : loadedPrefabs)
	{
		if (Prefab->LODIndex != INDEX_NONE)
		{
			LODSystem->LODEntries[Prefab->LODIndex].bInImportanceVolume = false;
		}
	}
}

// native thunk 0x1446acc90
FString ULoadedGameMode::GetSlotID()
{
	return AttachedSlot->SlotID;
}

// native thunk 0x1446ad350
void ULoadedGameMode::PushNetVars()
{
	// Binary: GetWorld() (vtable +0x188), then a global override instance if set (byte_149C08590 / qword_149C08598),
	// otherwise World->OwningGameInstance->GetSubsystem<UNetVarsManager>().
	UNetVarsManager* NetVarsManager = GetWorld()->GetGameInstance()->GetSubsystem<UNetVarsManager>();
	UNetVarSystem* NetVarSystem = NetVarsManager->netVarSystem;
	// TODO(ida 0x1446720F0): NetVarSystem pushes a copy of this gamemode's native NetVars Luau table ref
	// (shipping +0x220..+0x268; addref 0x144651EF0, release 0x144675A60). The 0x48-byte Luau ref type is not reconstructed yet.
	(void)NetVarSystem;
}
