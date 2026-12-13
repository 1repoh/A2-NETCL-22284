// @wip NOT COMPLETE: PushNetVars needs the native Luau table ref + UNetVarSystem push (Luau/NetVars cluster)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SandboxEngineTypes.h"
#include "UObject/NoExportTypes.h"
#include "AModuleSlot.generated.h"

class AActor;
class ATicketManager;
class UBoxComponent;
class ULoadedGameMode;
class UModuleState;
class USceneComponent;

// shipping size 0x450
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class SANDBOXENGINE_API AModuleSlot : public AActor
{
	GENERATED_BODY()

public:
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnTeamSizesChangedBlueprint, int32, TeamIndex, int32, NewTeamSize, int32, NewMaxTeamSize);
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool bShouldUpdateBallIndicatorsWhenPlayerJoinsTeam = false; // 0x029C
	UPROPERTY()
	TArray<TObjectPtr<AActor>> DiscEntities; // 0x02A0
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<USceneComponent> GameStateManagerComponent; // 0x02B0
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<USceneComponent> GameSoundManagerComponent; // 0x02B8
	UPROPERTY()
	TArray<TWeakObjectPtr<AModuleSlot>> SlotsOnTopOfMe; // 0x02C0
	UPROPERTY(BlueprintAssignable, Category="A2")
	FOnTeamSizesChangedBlueprint OnTeamSizesChangedBlueprint; // 0x02D0
	// non-reflected (mc helper #49): handles of the UModuleState native delegates bound by the ModuleState-ready lambda of BeginPlay
	// (0x1446CD130 -> 0x1446C4BE0). They fill the shipping gap +0x2E0..+0x2F7 (asserted in AModuleSlot.cpp).
	FDelegateHandle TicketManagerSpawnedHandle; // shipping +0x2E0 (State +0x6E8, Execute 0x1446d2ab0)
	FDelegateHandle TicketManagerRemovedHandle; // shipping +0x2E8 (State +0x700, Execute 0x1446d2f00)
	FDelegateHandle TeamColorsChangedHandle;    // shipping +0x2F0 (State +0x6B8, Execute 0x1446d2a90)
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	bool bShouldLoadOnStart = false; // 0x02F8
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool bHasModuleSlotLoadedYetOnClient = false; // 0x02F9
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool bUseRollbackNetcode = false; // 0x02FA
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	bool bShouldRunUnitTests = false; // 0x02FB
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	bool bAllObjectsVisibleAtAllTimes = false; // 0x02FC
	UPROPERTY(BlueprintReadWrite, Category="A2")
	TObjectPtr<UModuleState> ModuleState; // 0x0300
	// non-reflected, shipping +0x308 (mc helper #45): callbacks queued by CallWhenModuleStateReady 0x1446DD8F0 (TFunction stride 0x40),
	// drained in BeginPlay 0x1446cbd00.
	TArray<TFunction<void(UModuleState*)>> PendingModuleStateCallbacks;
	UPROPERTY()
	FTransform LuauTransform; // 0x0320
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<USceneComponent> Root; // 0x0380
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UBoxComponent> Bounds; // 0x0388
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Replicated, Category="A2")
	FString SlotID; // 0x0390
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FString VisibleName; // 0x03A0
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="A2")
	FName GeneratedSlotID; // 0x03B0
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TSet<FName> AllowedObjectCategories; // 0x03B8
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FString SlotIDPrefix; // 0x0408
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FString DefaultGamemodePath; // 0x0418
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TArray<int32> MaximumTeamSizes; // 0x0428
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TObjectPtr<ATicketManager> TicketManager; // 0x0438
	UPROPERTY(BlueprintReadOnly, Category="A2")
	TObjectPtr<ULoadedGameMode> LoadedGameMode; // 0x0440
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Replicated, Category="A2")
	bool IsLiveSubModuleSlot = false; // 0x0448
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Replicated, Category="A2")
	bool IsADependency = false; // 0x0449

	// shipping +0x298 (non-reflected, before the first property): load progress of the slot's gamemode. 2 = loading (0x1446d3c40),
	// 6 = attaching (0x1446ee2e0), 7 = loaded. Name INFERRED.
	int32 LoadingState = 0;

	AModuleSlot(); // shipping 0x1446be8f0

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	virtual void BeginPlay() override; // slot 114, 0x1446cbd00 (mc helper #49)

	// 0x1446DD8F0 (mc helper #45, name INFERRED): runs Callback now if ModuleState is set, otherwise queues a copy for BeginPlay.
	void CallWhenModuleStateReady(TFunction<void(UModuleState*)> Callback);

	UFUNCTION(BlueprintCallable, Category="A2")
	void GenerateUniqueSlotID(FName SlotPrefix); // thunk 0x14469e7c0
	UFUNCTION(BlueprintCallable, Category="A2")
	void HandleLoadingGamemode(); // thunk 0x14469eef0
	UFUNCTION()
	FTransform LuauGetTransform(); // thunk 0x14469ef40
	UFUNCTION(BlueprintImplementableEvent, BlueprintCallable, Category="A2")
	void OnTeamColorsChangedModuleSlotEvent(const TArray<FTeamColor>& Colors); // UHT event caller 0x14469E000
	UFUNCTION(BlueprintCallable, Category="A2")
	void PushNetVars(); // thunk 0x14469f050
	UFUNCTION()
	void UpdateSlotIDFromPosition(); // thunk 0x14469fb90
};
