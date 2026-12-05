// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Engine/TriggerVolume.h"
#include "UImGuiDebuggable.h"
#include "ANetVarTriggerApplier.generated.h"

class AActor;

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

	void* AppliedNetVarConfig = nullptr; // shipping +0x308 (NetVars config handle applied on overlap; type unknown)
	bool bConfigApplied = false; // shipping +0x310
	bool bPendingApply = false; // shipping +0x311
};
