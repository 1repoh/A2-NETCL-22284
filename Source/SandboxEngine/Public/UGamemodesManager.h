// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "SandboxEngineTypes.h"
#include "Subsystems/WorldSubsystem.h"
#include "UImGuiDebuggable.h"
#include "NetVarRef.h"
#include "UGamemodesManager.generated.h"

class FNetVarStoreInstance;
struct FNetVarRef;

class AModuleSlot;
class ULoadedGameMode;
class UModuleStateExternalLuaAPI;
class UNetVarSystem;
class UObject;
class USandboxEngine;
class UWorld;

// shipping size 0x478
UCLASS(Blueprintable, BlueprintType)
class SANDBOXENGINE_API UGamemodesManager : public UTickableWorldSubsystem, public IImGuiDebuggable
{
	GENERATED_BODY()

public:
	virtual TStatId GetStatId() const override
	{
		RETURN_QUICK_DECLARE_CYCLE_STAT(UGamemodesManager, STATGROUP_Tickables);
	}

public:
	UPROPERTY()
	TObjectPtr<USandboxEngine> SandboxEngine; // 0x0060
	UPROPERTY()
	TMap<FString, TObjectPtr<AModuleSlot>> knownSlots; // 0x0068
	UPROPERTY()
	TMap<FString, TObjectPtr<ULoadedGameMode>> gamemodesWaitingForSlots; // 0x02B0
	UPROPERTY()
	TArray<TObjectPtr<AModuleSlot>> GamemodeSlotsToInitializeImmediately; // 0x0300
	UPROPERTY()
	TMap<FString, TObjectPtr<AModuleSlot>> loadedSlots; // 0x0310
	UPROPERTY()
	TArray<TObjectPtr<ULoadedGameMode>> loadedGamemodes; // 0x0368
	UPROPERTY()
	TMap<FString, TObjectPtr<ULoadedGameMode>> loadedGamemodesMap; // 0x0378
	UPROPERTY()
	TObjectPtr<UNetVarSystem> NetVarSystem; // 0x03C8

	UFUNCTION(BlueprintCallable, Category="A2")
	void AddSlot(AModuleSlot* gamemodeSlot); // thunk 0x14469e530
	UFUNCTION()
	static UModuleStateExternalLuaAPI* GetGamemode(UWorld* World, const FString& SlotID); // thunk 0x14469e880
	UFUNCTION(BlueprintCallable, Category="A2")
	AModuleSlot* GetModuleSlotFromID(const UObject* WorldContextObject, const FString& ID); // thunk 0x14469ec80

	virtual void BeginDestroy() override;
	// Loads at most one queued default gamemode per tick (spreads the prefab spawns of a district over frames).
	virtual void Tick(float DeltaTime) override;
	TArray<TWeakObjectPtr<AModuleSlot>> PendingDefaultLoads;

	bool bGamemodesInitialized = false;                          // shipping +0xB9 (until set, AddSlot only queues into GamemodeSlotsToInitializeImmediately)
	// shipping +0xC8 (name inferred): true while any player is in the level editor. Written by ULevelEditorMinimalSubsystem
	// RegisterPlayer 0x1452d6b90 / UnregisterPawn 0x1452d6c40 / UnregisterLevelEditorPawn 0x1452d6d70 (= !PlayersInLevelEditor.IsEmpty());
	// read only by 0x1446fafd0 (called from 0x1454cab20), which skips its work while it is set.
	bool bPlayersInLevelEditor = false;
	TMap<FVector, TArray<TObjectPtr<AModuleSlot>>> SlotsByLocation; // shipping +0xD0 (keyed by the slot's root location)

	// shipping +0xC0: the "Gamemodes" net var store instance (Id 1; created by Init). Its root holds "loadedGamemodes".
	FNetVarStoreInstance* GamemodesInstance = nullptr;

	// 0x1446e1af0: creates and registers the "Gamemodes" store instance, binds OnGamemodesReady to its ready delegate, creates
	// "loadedGamemodes" on the authority (then commits and marks the instance ready), and binds the project net events.
	void Init(USandboxEngine* InSandboxEngine, UNetVarSystem* InNetVarSystem);
	// 0x1446c5ed0: the store is ready: follow the "loadedGamemodes" children, then add the slots queued until now.
	void OnGamemodesReady();
	// 0x1446eee90 / 0x1446ec3b0: a gamemode entry appeared / disappeared under "loadedGamemodes".
	void OnGamemodeAdded(const FNetVarRef& Entry);
	void OnGamemodeRemoved(const FNetVarRef& Entry);
	// 0x1446d3c40 + continuation 0x1446c8870: loads Slot's DefaultGamemodePath on the authority and publishes it as the slot's entry.
	void LoadDefaultGamemode(AModuleSlot* Slot);
	// Publishes a parsed level ({"value": {...}}) as the gamemode entry of SlotID under "loadedGamemodes" (authority only).
	void ApplyPrefabDefaults(class FNetworkedVariable* EntryNode);
	// The migrations pass of the project loader 0x144700210 (0x144701741..0x144701fd0): for every SandboxEngine migration step after the
	// project's SandboxMigrationVersion (MigrationChanges[FileVersion + 1 .. CurrentMigrationVersion]), every (component name, new version) of
	// the step whose migration exists in LuaBlueprintMigrationStates[name].Migrations runs on the server data (+0x228) of every "objects" entry
	// whose prefab carries a ULuauBehavior with that ComponentName.
	void ApplyMigrations(class FNetworkedVariable* EntryNode, int32 FileMigrationVersion);
	// The object-upgrade loop of the project loader 0x144700210: for every file version step from the project's MetaProjectVersion up
	// to the current one (9, global 0x14b5e0e24), every ULuauBehavior template of every object's prefab gets slot 192
	// UpgradeObjectData(NewVersion, server data) (e.g. UDataTableComponent re-encodes its pre-versioning byte blobs).
	void ApplyObjectUpgrades(class FNetworkedVariable* EntryNode, int32 FileVersion);
	bool PublishGamemode(const FString& SlotID, const TSharedPtr<class FJsonObject>& Level, const FString& ProjectFolder);
	// 0x1446ebe70: attaches Gamemode to Slot (project folder, slot +0x440, ULoadedGameMode::AttachToSlot).
	void AttachGamemode(AModuleSlot* Slot, ULoadedGameMode* Gamemode);
	// The "loadedGamemodes" object of the store.
	TOptional<FNetVarRef> GetLoadedGamemodesRef() const;
	// Net event handlers bound by Init (0x144700000 / 0x1446eb860): a level editor upload request and a project load into a slot.
	void HandleRequestUploadProject(FString SlotID);
	void HandleLoadProject(FString SlotID, FString ProjectPath);

	// project folders by slot, recorded when a gamemode is published (shipping keeps the USandboxProject per slot)
	TMap<FString, FString> ProjectFoldersBySlot;

	// ---- native delegates (non-reflected; ctor 0x14469a930 zeroes them, CompactionThreshold 2) ----
	// Per-slot gamemode events. AddSlot 0x1446c9580 binds two lambdas [this, Slot] on the slot's UModuleState (OnGameStartedNative +0x650,
	// functor vtable 0x14804f6a0, Execute 0x1446d2e90; OnGameStoppedNative +0x668, vtable 0x14804f708, Execute 0x1446d2ee0) that broadcast
	// these with the slot (TMulticastDelegate::Broadcast 0x14303a410). Bound by UA2StationDashboardSubsystem 0x1454c93c0. Names INFERRED.
	DECLARE_MULTICAST_DELEGATE_OneParam(FOnGamemodeSlotEvent, AModuleSlot* /*Slot*/);
	FOnGamemodeSlotEvent OnGamemodeStarted; // shipping +0x3E8
	FOnGamemodeSlotEvent OnGamemodeStopped; // shipping +0x400
	// shipping +0x418: single-cast (Key, Value) delegate bound by UA2StationDashboardSubsystem::Initialize 0x1454b13d0 (lambda 0x145490e90:
	// posts {Key: Value} to the deployment config). Name INFERRED. No ExecuteIfBound site was found in the SandboxEngine code
	// (0x144600000..0x144800000 scanned for +0x418/+0x420 accesses: only the ctor 0x14469a930 and the dtor 0x14469b680 touch it).
	DECLARE_DELEGATE_TwoParams(FOnGamemodeConfigValue, FString /*Key*/, FString /*Value*/);
	FOnGamemodeConfigValue OnConfigValue;

	// 0x1446fafd0 (caller UA2StationDashboardSubsystem 0x1454cab20, the dashboard "custom gamemodes" poll): CustomGamemodes maps slot id ->
	// cloud project identifier. Skipped entirely while bPlayersInLevelEditor; otherwise each slot that is loaded and does not already run
	// that project gets it loaded. Taken by value (the callee destroys the map).
	void ApplyCustomGamemodes(TMap<FString, FString> CustomGamemodes);
};
