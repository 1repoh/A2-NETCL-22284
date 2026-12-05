// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
// (mc helper #30) Added: default ctor, BeginPlay and TickComponent overrides.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Components/ActorComponent.h"
#include "UObject/NoExportTypes.h"
#include "UPropHomeComponent.generated.h"

class AActor;

// shipping size 0x148
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UPropHomeComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	EPropHomeDistanceMode distanceMode; // 0x00A8
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FVector homePoint; // 0x00B0
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool disablePhysicsOnReset = false; // 0x00C8
	UPROPERTY(Replicated)
	FVector startingPoint; // 0x00D0
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TSoftObjectPtr<AActor> homeActor; // 0x00E8
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FVector homeOffset; // 0x0110
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool isHomeOffsetRelative = false; // 0x0128
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float resetOutOfBoundsDelay = 0.f; // 0x012C
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float resetAfterReleasedDelay = 0.f; // 0x0130
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float minDistanceForReleasedReset = 0.f; // 0x0134
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float resetDistance = 0.f; // 0x0138
	UPROPERTY()
	float outOfBoundsTimer = 0.f; // 0x013C
	UPROPERTY()
	float releasedTimer = 0.f; // 0x0140

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UFUNCTION(BlueprintCallable, Category="A2")
	void ReceivePropGrabbed(); // thunk 0x145335370
	UFUNCTION(BlueprintCallable, Category="A2")
	void ReceivePropReleased(); // thunk 0x145335390
	UFUNCTION(BlueprintCallable, Category="A2")
	void ResetToHome(); // thunk 0x1453353d0

	UPropHomeComponent();

	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
};
