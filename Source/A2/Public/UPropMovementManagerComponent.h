// @reconstructed
// NOTE: bin1b: added ctor, BeginPlay/TickComponent overrides and the non-reflected members.
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Components/ActorComponent.h"
#include "UObject/NoExportTypes.h"
#include "UPropMovementManagerComponent.generated.h"

class APawn;
class UPropMovementComponent;

// shipping size 0x118
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UPropMovementManagerComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UPropMovementManagerComponent(); // shipping 0x1453d89e0

	virtual void BeginPlay() override; // 0x1453e0940
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override; // 0x145400580

	UPROPERTY()
	TArray<TObjectPtr<UPropMovementComponent>> PropMovementComponents; // 0x00A8
	UPROPERTY()
	TArray<TObjectPtr<UPropMovementComponent>> PriorityProps; // 0x00B8
	UPROPERTY(EditAnywhere, Category="A2")
	float PropPriorityUpdateDelay = 0.f; // 0x00D8
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	int32 PriorityPropsMaxCount = 0; // 0x00DC
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	int32 PriorityPropsMaxCheckedPerFrame = 0; // 0x00E0
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FName PriorityPropsTag; // 0x00F0
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	bool bVisualizePriorityProps = false; // 0x00F8
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FLinearColor ActivePriorityPropsColor; // 0x00FC
	UPROPERTY()
	TObjectPtr<APawn> LocalPawn; // 0x0110

	UFUNCTION()
	void UpdatePriorityProps(); // thunk 0x145336290

	// Non-reflected (shipping offsets; names are guesses)
	struct FPriorityCandidate { AActor* Actor = nullptr; float DistanceSquared = 0.f; };
	TArray<FPriorityCandidate> PriorityCandidates; // +0xC8
	bool bPriorityUpdatedThisFrame = false; // +0xE4
	int32 PriorityScanIndex = 0; // +0xE8
};
