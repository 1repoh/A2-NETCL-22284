// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "UA2Entity.h"
#include "UA2BallEntity.generated.h"

class UStaticMeshComponent;
class UPropMovementComponent;

// shipping size 0x108
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UA2BallEntity : public UA2Entity
{
	GENERATED_BODY()

public:
	UPROPERTY(Transient, Instanced)
	TObjectPtr<UStaticMeshComponent> BallMeshComponent; // 0x00D8

	UA2BallEntity();
	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	// Non-reflected members (shipping offsets)
	UPropMovementComponent* PropMovementComponent = nullptr; // shipping +0xD0
	uint8 NonReflected_E0[2] = { 0, 0 }; // shipping +0xE0 ([0] = in the ball sim, see SetInBallSim; [1] = renderer easing back onto the ball, AddRenderOffset)
	FVector InitialOwnerLocation = FVector::ZeroVector; // shipping +0xE8 (owner location at BeginPlay; AddRenderOffset keeps it at the latest location)
	bool bNonReflected_100 = false; // shipping +0x100 (cleared in BeginPlay; skips the mesh lookup when set)

	/** shipping 0x1453792f0: hand the ball to (or take it back from) the ball rollback simulation. */
	void SetInBallSim(bool bInSim);
	/** shipping 0x145379aa0: after a ball sim frame moved the ball by Offset, shift the spawned renderer with it and ease it back onto the
	 *  ball (VInterpTo at 10/s over one 0.011112 s step); bSnapStart starts the easing (NonReflected_E0[1]). */
	void AddRenderOffset(bool bStartInterpolation, const FVector& Offset);
};
