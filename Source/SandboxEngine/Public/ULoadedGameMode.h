// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "SandboxEngineTypes.h"
#include "UImGuiDebuggable.h"
#include "NetVarRef.h"
#include "UObject/NoExportTypes.h"
#include "ULoadedGameMode.generated.h"

class AActor;
class AModuleSlot;
class ATicketManager;
class UModuleState;
class UModuleStateLuaAPI;
class UPrefabComponent;
class USandboxEngine;
class USandboxModuleFile;
class USandboxProject;
class UWorld;

// shipping size 0x338
UCLASS(Blueprintable, BlueprintType)
class SANDBOXENGINE_API ULoadedGameMode : public UObject, public IImGuiDebuggable
{
	GENERATED_BODY()

public:
	UPROPERTY()
	TObjectPtr<UWorld> World; // 0x0060
	UPROPERTY()
	TObjectPtr<ATicketManager> SpawnedTicketManager; // 0x0068
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool IsLoaded = false; // 0x011C
	// Non-reflected (bin0 #2 for UPhysicalComponent, approved by Theo 2026-12-05; SandboxEngine #4 owns this file). Read by
	// UPhysicalComponent::HideLua 0x1453a2c20 / ShowLua 0x1453c1580 (via UPrefabComponent::Gamemode): when set they write the Luau
	// property "isVisible" instead of calling USceneComponent::SetVisibility. Also gates the BeginPlay of newly spawned prefabs (0x1446ef420 +0x11D).
	bool bUnknown_0x11D = false; // 0x011D (reconstructed layout does not reproduce shipping offsets, so no static_assert)
	UPROPERTY()
	TObjectPtr<USandboxEngine> ObjectPrefabManagerSystem; // 0x0120
	UPROPERTY()
	TObjectPtr<AActor> parentActor; // 0x0128
	UPROPERTY(BlueprintReadOnly, Category="A2")
	TWeakObjectPtr<UModuleState> ModuleState; // 0x028C
	UPROPERTY()
	TObjectPtr<UModuleStateLuaAPI> ModuleStateLuaAPI; // 0x0298
	UPROPERTY()
	TArray<TObjectPtr<AActor>> SpawnedBalls; // 0x02A0
	UPROPERTY()
	TObjectPtr<USandboxModuleFile> ModuleFile; // 0x02B0
	UPROPERTY()
	TObjectPtr<USandboxProject> Project; // 0x02B8
	UPROPERTY()
	TArray<TObjectPtr<UPrefabComponent>> loadedPrefabs; // 0x02C0
	UPROPERTY(BlueprintReadOnly, Category="A2")
	TObjectPtr<AModuleSlot> AttachedSlot; // 0x0320

	UFUNCTION(BlueprintCallable, Category="A2")
	void EnterImportanceVolume(); // thunk 0x1446acb90
	UFUNCTION(BlueprintCallable, Category="A2")
	void ExitImportanceVolume(); // thunk 0x1446acbb0
	UFUNCTION(BlueprintPure, Category="A2")
	FString GetSlotID(); // thunk 0x1446acc90
	UFUNCTION()
	void PushNetVars(); // thunk 0x1446ad350

	// ---- non-reflected runtime (shipping offsets in the comments; the class layout itself is not reproduced) ----
	bool bRunning = false;                 // +0x70 the entry's "running" bool (Init 0x1446e6a00, kept current by the running subscription)
	FString GamemodeName;                  // +0x78 settings.name
	FString SlotIDString;                  // +0x88 the attached slot's SlotID (AttachToSlot)
	FString ProjectID;                     // +0x98 project.projectID
	int32 GamemodeId = 0;                  // +0x118 settings.id (Atoi)
	FString ProjectFolder;                 // the project folder the scripts resolve against (shipping: Project +0x2B8 / ModuleFile +0x2B0)
	FNetVarRef SettingsRef;                // +0x130
	FNetVarRef ScriptsRef;                 // +0x178
	FNetVarRef RootRef;                    // +0x218 the gamemode's entry under "loadedGamemodes"
	FNetVarRef ObjectsRef;                 // the entry's "objects"

	// 0x1446e6a00: RootRef = Entry, then running / settings (id, name) / scripts from it.
	void Init(const FNetVarRef& Entry);
	// 0x1446ee2e0: binds to Slot (slot state 6, settings / project / running / scripts subscriptions, the ModuleStateLuaAPI, the slot's module state
	// on "moduleState"), then follows the "objects" children (existing ones spawned right away).
	void AttachToSlot(USandboxEngine* Engine, AModuleSlot* Slot);
	// 0x1446ef420: spawns the prefab of a new "objects" child (USandboxEngine::SpawnPrefab 0x14472a980) and activates it.
	void OnObjectAdded(const FNetVarRef& Child);
	// 0x1446efa50: despawns the prefab of a removed "objects" child.
	void OnObjectRemoved(const FNetVarRef& Child);
	// 0x1446f0660 / 0x1446efce0 / 0x1446eff30 / 0x1446f01f0: the settings / project / running / scripts subscriptions.
	void OnSettingsChanged();
	void OnProjectChanged();
	void OnRunningChanged();
	void OnScriptsChanged();
	// Detaches every subscription and despawns the loaded prefabs (UGamemodesManager child-removed path 0x1446ec3b0).
	void Unload();

	// slot 22, 0x1446cb180
	virtual void BeginDestroy() override;
	// 0x1446f1500 (BeginDestroy while loaded; also UGamemodesManager::RemoveSlot 0x1446f5980): slot state 8, clears IsLoaded / +0x11D,
	// despawns every "objects" child, drops this listener's subscriptions (when attached), slot state 1. Name INFERRED.
	void UnloadGamemode();
	// shipping +0x328 (non-reflected): set at the end of AttachToSlot 0x1446ee2e0, gates the UnregisterAll in UnloadGamemode. Name INFERRED.
	bool bAttachedToSlot = false;
};
