// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "SandboxEngineTypes.h"
#include "Subsystems/WorldSubsystem.h"
#include "UImGuiDebuggable.h"
#include "USandboxEngine.generated.h"

// (details, title, message)
DECLARE_MULTICAST_DELEGATE_ThreeParams(FSandboxContentErrorEvent, const FString&, const FString&, const FString&);

class UGamemodesManager;
class ULoadedGameMode;
class UObjectPrefabCollection;
class UObjectPrefabDefinition;
class UPrefabComponent;
class UPrefabFolder;
class UPrefabLODSystem;
class USandboxProjectManager;
class UWorld;
class AActor;
struct FNetVarRef;
struct FNetworkedObjectPrefabData;

// shipping size 0x368
UCLASS(Blueprintable, BlueprintType)
class SANDBOXENGINE_API USandboxEngine : public UWorldSubsystem, public IImGuiDebuggable
{
	GENERATED_BODY()

public:
	UPROPERTY()
	TObjectPtr<UGamemodesManager> GamemodesManager; // 0x00C8
	UPROPERTY()
	TObjectPtr<USandboxProjectManager> SandboxProjectManager; // 0x00D0
	UPROPERTY()
	TObjectPtr<UPrefabLODSystem> LODSystem; // 0x00D8
	UPROPERTY()
	TObjectPtr<UPrefabFolder> RootFolder; // 0x00E0
	UPROPERTY()
	TArray<TObjectPtr<UObjectPrefabCollection>> prefabCollections; // 0x00E8
	UPROPERTY()
	TArray<TObjectPtr<UObjectPrefabDefinition>> RawPrefabs; // 0x00F8
	UPROPERTY()
	TMap<FName, TObjectPtr<UObjectPrefabDefinition>> prefabTypes; // 0x0108
	UPROPERTY(EditAnywhere, Category="A2")
	FString levelDefinitionFileName; // 0x0158
	UPROPERTY()
	TArray<TObjectPtr<ULoadedGameMode>> loadedGamemodes; // 0x0180
	UPROPERTY()
	TMap<FString, TObjectPtr<UPrefabComponent>> objectMap; // 0x02A0
	UPROPERTY()
	TObjectPtr<UWorld> world; // 0x02F8
	UPROPERTY()
	bool isAuthority = false; // 0x0300

	UFUNCTION()
	virtual void BeginPlay(); // thunk 0x143730060 (exec thunk calls vtable slot 95, impl 0x14471a620)

	USandboxEngine();

	// USubsystem / UWorldSubsystem
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void OnWorldBeginPlay(UWorld& InWorld) override;
	virtual void BeginDestroy() override;

	FDelegateHandle NetVarsReadyHandle; // shipping +0x240 (handle returned by the UNetVarsManager delegate registration in OnWorldBeginPlay)
	FTimerHandle RecompileTimerHandle; // shipping +0xC0
	bool bEngineStarted = false; // shipping +0x302
	// shipping +0x303: zeroed by the ctor 0x144717f80 and read only by AModuleSlot::BeginPlay (0x1446cbf0f: a slot also loads on start while it
	// is set). A byte-pattern search of the binary for stores to +0x303 finds only two unrelated classes, so it keeps its zero. Name unknown.
	bool bUnknown303 = false;
	bool bLocalSpectatorMode = false; // shipping +0x305; name reconstructed. Zeroed by the ctor 0x144717f80, set true by AVRPlayerController::EnableSpectatorMode (0x14550f77c), read at 0x1446cbf28 (with UGamemodesManager), 0x145142abd and 0x145145018.
	bool bPrefabTypesSetUp = false; // shipping +0x2F0 (SetupPrefabTypes 0x144725100 runs once)
	bool bHasContentErrors = false; // shipping +0x50 (duplicate prefab UniqueIDs, or no prefab collection)

	/** shipping global map 0x149581180: ULuauBehavior subclasses by their CDO's ComponentName (filled by SetupPrefabTypes). */
	static TMap<FName, UClass*> LuauBehaviorClassesByName;

	FMigrationHistoryFullState MigrationHistory; // shipping +0x58 (SandboxMigrations.json; +0xA8 version, +0xB0 changes)
	/** shipping +0x338: error reports (title, message, details) raised while loading content (listener array at its +0x38, notify 0x14470e370). */
	FSandboxContentErrorEvent OnContentError;

protected:
	/** shipping 0x14472c6f0: every concrete ULuauBehavior class's CDO migrations (slot 191) become the latest per-component state, keyed by
	 *  ComponentName; components whose version changed are collected (the editor-only save of that change list is stripped). */
	void UpdateMigrationState();
	/** shipping 0x144726f80: the PrefabsRoot collection, every UObjectPrefabDefinition under /Game/A2/Prefabs/ (RawPrefabs, filed into the
	 *  RootFolder tree by path) and a transient definition for each prefab blueprint there without one. */
	void LoadPrefabCollections();
	/** shipping 0x144725100: one-time setup: collection tree parents, prefabTypes by UniqueID, ULuauBehavior CDOs and their ComponentName registry. */
	void SetupPrefabTypes();
	/** shipping 0x14472d020: logs prefabs that share a UniqueID and flags bHasContentErrors. */
	void ValidateUniquePrefabIDs();

public:
	/** shipping 0x14472a980: spawns the actor of a prefab (class from prefabTypes[Data.PrefabType]) under Gamemode, wires its UPrefabComponent,
	 *  behaviors and script component, registers it in objectMap / the LOD system and subscribes it to its node. Null when not spawned. */
	/** Net event "Recompile_Script" (0x144710ff0): every loaded prefab script is reloaded from disk and started again. */
	void HandleRecompileScript();
	AActor* SpawnPrefab(const FNetworkedObjectPrefabData& Data, const FNetVarRef& Ref, ULoadedGameMode* Gamemode);
	/** shipping 0x1446efa50 (body): the prefab Idx leaves objectMap, its LOD entry is cleared and its actors are destroyed. */
	void DespawnPrefab(const FString& Idx, ULoadedGameMode* Gamemode);
};
