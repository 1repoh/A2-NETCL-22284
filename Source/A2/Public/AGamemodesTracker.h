// @reconstructed
// (mc helper #30) Added: ctor, BeginPlay/Tick overrides, non-reflected members +0x298..+0x2A8, UpdatePlayerCounts helper.
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Actor.h"
#include "SandboxEngineTypes.h"
#include "Engine/TimerHandle.h"
#include "AGamemodesTracker.generated.h"

class ATicketManager;

// shipping size 0x310
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AGamemodesTracker : public AActor
{
	GENERATED_BODY()

public:
	UPROPERTY()
	TMap<FString, TObjectPtr<ATicketManager>> ticketManagers; // 0x02B0
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing=OnRep_TrackedModes, Category="A2")
	TArray<FGamemodeInfo> trackedModes; // 0x0300

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UFUNCTION(BlueprintCallable, Category="A2")
	static FString ConvertSlotIDToName(const FString& slotID); // thunk 0x14531df50
	UFUNCTION(BlueprintCallable, Category="A2")
	static TArray<FGamemodeInfo> GlobalGetGamemodesInfo(); // thunk 0x14531ea60
	UFUNCTION()
	void OnRep_TrackedModes(); // thunk 0x1452e3e80

	AGamemodesTracker(const FObjectInitializer& ObjectInitializer);

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	// Non-reflected members (shipping offsets; zeroed by the ctor 0x1453899b0)
	float TimeSinceBeginPlay = 0.f;      // shipping +0x298 (Tick waits 5 s before the first scan)
	bool bTrackedModesBuilt = false;     // shipping +0x29C (set after the first rebuild; never read in shipping)
	int32 LastTicketManagerCount = 0;    // shipping +0x2A0
	FTimerHandle UpdatePlayerCountsTimer; // shipping +0x2A8 (10 s looping timer, BeginPlay on authority)

private:
	// 0x1453b4480: timer callback, also called after every rebuild.
	void UpdatePlayerCounts();
};
