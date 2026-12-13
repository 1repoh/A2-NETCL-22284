// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "SandboxEngineTypes.h"
#include "ULuauBehavior.h"
#include "UTicketManagerSpawnerComponent.generated.h"

class AActor;
class ATicketManager;

// shipping size 0x4B0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UTicketManagerSpawnerComponent : public ULuauBehavior
{
	GENERATED_BODY()

public:
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FTicketManagerSpawned);
	// non-reflected, shipping +0x450: qword zeroed by the ctor 0x14538C7C0; no reader/writer in any slot body of the class (unused).
	uint64 Unknown450 = 0;
	UPROPERTY(BlueprintReadWrite, Category="A2")
	FTeamColor DefaultTeamColor; // 0x0458
	UPROPERTY(EditAnywhere, Category="A2")
	TSubclassOf<AActor> TicketManagerClass; // 0x0478
	UPROPERTY()
	TObjectPtr<ATicketManager> SpawnedTicketManager; // 0x0480
	// non-reflected, shipping +0x488: FString (data +0x488, num/max +0x490; the ctor zeroes both qwords). Slot 199 copies
	// ObjectPrefabComponent->Gamemode->AttachedSlot->SlotID into it (as UBallSpawnerComponent::AttachedSlotID).
	FString AttachedSlotID;
	UPROPERTY(BlueprintAssignable)
	FTicketManagerSpawned TicketManagerSpawned; // 0x0498
	// non-reflected, shipping +0x4A8..+0x4AF (sizeof 0x4B0): not written by the ctor and not accessed by any slot body (padding/unused).
	uint8 Unknown4A8[8];

	UTicketManagerSpawnerComponent(); // shipping 0x14538C7C0

	// (mc #55) 0x1453BBE90: the ticket-manager self test bound to ATicketManager::TicketManagerTestsDelegate by the ctor. Name INFERRED.
	static bool RunTicketManagerTests(ATicketManager* Manager);

	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;              // slot 119, 0x14539ef10
	// ULuauBehavior game virtual overrides (primary vtable 0x148546318)
	virtual void LuauSlot195_OnGameDataChanged() override;                                // slot 195, 0x1453ae0c0
	virtual void LuauSlot199_BindGameData() override;                                     // slot 199, 0x145392fc0
	virtual void LuauSlot200_UnbindNetVars() override;                                    // slot 200, empty 0x140f9a450 (no Super call)
	virtual void LuauSlot202_ApplyDefaults(FNetworkedObject* Defaults, FNetworkedObject* Properties) override; // slot 202, 0x1453a5ac0
	virtual void LuauSlot203_BuildDefaults(FNetworkedObject* Defaults) override;          // slot 203, 0x1453a83c0
	virtual FLuauBehaviorTypeDefinitions LuauSlot204_GetLuauTypeDefinitions() override;   // slot 204, 0x1453a0e80
	virtual void LuauSlot206_DrawImGuiDebug() override;                                   // slot 206, 0x1453b98a0

	UFUNCTION(BlueprintCallable, Category="A2")
	ATicketManager* GetSpawnedTicketManager(); // thunk 0x145350c30
	UFUNCTION(BlueprintCallable, Category="A2")
	void KillTicketManager(); // thunk 0x1453514b0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SpawnTicketManager(const TMap<FName, float>& NewMaximumTeamSizes, const TMap<FName, float>& NewTeamColors); // thunk 0x145355620
};
