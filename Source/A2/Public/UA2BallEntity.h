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
	uint8 NonReflected_E0[2] = { 0, 0 }; // shipping +0xE0 (two flags cleared by the ctor; uses not identified)
	FVector InitialOwnerLocation = FVector::ZeroVector; // shipping +0xE8 (owner location at BeginPlay)
	bool bNonReflected_100 = false; // shipping +0x100 (cleared in BeginPlay; skips the mesh lookup when set)
};
