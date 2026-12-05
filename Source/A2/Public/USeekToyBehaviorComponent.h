// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Components/ActorComponent.h"
#include "Engine/EngineTypes.h"
#include "UObject/NoExportTypes.h"
#include "USeekToyBehaviorComponent.generated.h"

class UPropMovementComponent;

// shipping size 0x118
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API USeekToyBehaviorComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UPROPERTY()
	float stateTimer = 0.f; // 0x00AC
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float liftoffSpeed = 0.f; // 0x00B0
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float liftoffSpin = 0.f; // 0x00B4
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float liftoffDuration = 0.f; // 0x00B8
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float restSpin = 0.f; // 0x00BC
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float restMinDuration = 0.f; // 0x00C0
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float restMaxDuration = 0.f; // 0x00C4
	UPROPERTY()
	FVector lastLocation; // 0x00C8
	UPROPERTY()
	FVector nextMoveLocation; // 0x00E0
	UPROPERTY()
	float movingDuration = 0.f; // 0x00F8
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float movingSpeed = 0.f; // 0x00FC
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float minMoveLocationDistance = 0.f; // 0x0100
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float maxMoveLocationDistance = 0.f; // 0x0104
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float minWallDistance = 0.f; // 0x0108
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TEnumAsByte<ECollisionChannel> surfaceTraceChannel; // 0x010C
	UPROPERTY(Instanced)
	TObjectPtr<UPropMovementComponent> movement; // 0x0110

	UFUNCTION(BlueprintCallable, Category="A2")
	void BeginLiftoff(); // thunk 0x14533d620
	UFUNCTION(BlueprintCallable, Category="A2")
	void BeginMoving(const FVector& destination); // thunk 0x14533d640
	UFUNCTION(BlueprintCallable, Category="A2")
	void BeginResting(); // thunk 0x14533d6d0
	UFUNCTION(BlueprintCallable, Category="A2")
	void DeactivateBehavior(); // thunk 0x14533d950
	UFUNCTION(BlueprintCallable, Category="A2")
	bool FindNextMoveLocation(FVector& result); // thunk 0x14533d990

	USeekToyBehaviorComponent();
	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	// Non-reflected members (shipping offsets)
	int32 BehaviorState = 0; // shipping +0xA8 (0 inactive, 1 liftoff, 2 resting, 3 moving)
};
