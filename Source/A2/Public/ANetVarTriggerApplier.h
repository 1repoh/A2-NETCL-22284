// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Engine/TriggerVolume.h"
#include "UImGuiDebuggable.h"
#include "ANetVarTriggerApplier.generated.h"

class AActor;
class FNetVarStore;

// shipping size 0x318
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API ANetVarTriggerApplier : public ATriggerVolume, public IImGuiDebuggable
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, Category="A2")
	int32 priority = 0; // 0x02F0
	UPROPERTY(EditAnywhere, Category="A2")
	FString configPath; // 0x02F8

	UFUNCTION()
	void OnOverlapBegin(AActor* OverlappedActor, AActor* OtherActor); // thunk 0x145331690
	UFUNCTION()
	void OnOverlapEnd(AActor* OverlappedActor, AActor* OtherActor); // thunk 0x145331830

	FNetVarStore* AppliedNetVarConfig = nullptr; // shipping +0x308: the config layer store loaded from configPath in BeginPlay (0x145394440)
	bool bConfigApplied = false; // shipping +0x310
	bool bPendingApply = false; // shipping +0x311

	virtual void PostInitializeComponents() override; // slot 164, 0x1453b3970
	virtual void BeginPlay() override;                // slot 114, 0x145394440
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override; // slot 115, 0x14539e7b0
	// 0x145390780: links the config layer under the default root once NetVars are ready (else on the system's ready event)
	void ApplyConfig();
};
