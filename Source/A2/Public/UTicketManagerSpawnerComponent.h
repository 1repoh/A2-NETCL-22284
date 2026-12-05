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
	UPROPERTY(BlueprintReadWrite, Category="A2")
	FTeamColor DefaultTeamColor; // 0x0458
	UPROPERTY(EditAnywhere, Category="A2")
	TSubclassOf<AActor> TicketManagerClass; // 0x0478
	UPROPERTY()
	TObjectPtr<ATicketManager> SpawnedTicketManager; // 0x0480
	UPROPERTY(BlueprintAssignable)
	FTicketManagerSpawned TicketManagerSpawned; // 0x0498

	UFUNCTION(BlueprintCallable, Category="A2")
	ATicketManager* GetSpawnedTicketManager(); // thunk 0x145350c30
	UFUNCTION(BlueprintCallable, Category="A2")
	void KillTicketManager(); // thunk 0x1453514b0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SpawnTicketManager(const TMap<FName, float>& NewMaximumTeamSizes, const TMap<FName, float>& NewTeamColors); // thunk 0x145355620
};
