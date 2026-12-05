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
	// (mc #55) non-reflected, shipping +0x450: qword zeroed by the ctor 0x14538C7C0. TODO(ida 0x14538C7C0): type/use unknown (slots 209/210 do not touch it).
	uint64 Unknown450 = 0;
	UPROPERTY(BlueprintReadWrite, Category="A2")
	FTeamColor DefaultTeamColor; // 0x0458
	UPROPERTY(EditAnywhere, Category="A2")
	TSubclassOf<AActor> TicketManagerClass; // 0x0478
	UPROPERTY()
	TObjectPtr<ATicketManager> SpawnedTicketManager; // 0x0480
	// (mc #55) non-reflected, shipping +0x488 / +0x490: qwords zeroed by the ctor 0x14538C7C0. TODO(ida 0x14538C7C0): type/use unknown (slots 209/210 do not touch it).
	uint64 Unknown488 = 0;
	uint64 Unknown490 = 0;
	UPROPERTY(BlueprintAssignable)
	FTicketManagerSpawned TicketManagerSpawned; // 0x0498
	// (mc #55) non-reflected, shipping +0x4A8..+0x4AF (sizeof 0x4B0): not written by the ctor. TODO(ida 0x14538C7C0): use unknown.
	uint8 Unknown4A8[8];

	UTicketManagerSpawnerComponent(); // shipping 0x14538C7C0

	// (mc #55) 0x1453BBE90: the ticket-manager self test bound to ATicketManager::TicketManagerTestsDelegate by the ctor. Name INFERRED.
	static bool RunTicketManagerTests(ATicketManager* Manager);

	UFUNCTION(BlueprintCallable, Category="A2")
	ATicketManager* GetSpawnedTicketManager(); // thunk 0x145350c30
	UFUNCTION(BlueprintCallable, Category="A2")
	void KillTicketManager(); // thunk 0x1453514b0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SpawnTicketManager(const TMap<FName, float>& NewMaximumTeamSizes, const TMap<FName, float>& NewTeamColors); // thunk 0x145355620
};
