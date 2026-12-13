// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Actor.h"
#include "UObject/NoExportTypes.h"
#include "ADebugBallPhysics.generated.h"

class USphereComponent;

// shipping size 0x2E8
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API ADebugBallPhysics : public AActor
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FVector MoveDelta; // 0x0298
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<USphereComponent> SphereComponent; // 0x02B0
	UPROPERTY()
	FSafeMoveUtil SafeMoveUtil; // 0x02B8

	UFUNCTION()
	void DoMove(); // thunk 0x145317890

	virtual void BeginPlay() override; // slot 114, 0x145362aa0


protected:
	FVector StartLocation = FVector::ZeroVector; // shipping +0x2D0 (non-reflected; DoMove resets the actor here before sweeping)

	ADebugBallPhysics(); // 0x14535dbb0
};
