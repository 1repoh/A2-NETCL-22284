// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Pawn.h"
#include "AVRGorillaPawn.generated.h"

class USceneComponent;
class USphereComponent;
class UVOIPTalker;

// shipping size 0xE00
UCLASS(Blueprintable, BlueprintType, Config=Game)
class A2_API AVRGorillaPawn : public APawn
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<USphereComponent> rootCollision; // 0x0448
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<USceneComponent> head; // 0x0450
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<USceneComponent> leftHand; // 0x0458
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<USceneComponent> rightHand; // 0x0460
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UVOIPTalker> voipTalker; // 0x0468
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float maxThrusterSpeed = 0.f; // 0x0470
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float maxBigBoosterSpeed = 0.f; // 0x0474
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float smallThrusterStrength = 0.f; // 0x0478
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float bigBoosterStrength = 0.f; // 0x047C
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float brakeStrength = 0.f; // 0x0480
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float smoothTurnSpeed = 0.f; // 0x0484

	FVRControllerState ControllerState;                 // shipping +0x320 (copied from AVRPlayerController every Tick)
	FVector ControllerHeadDelta = FVector::ZeroVector;  // shipping +0x430
	/** shipping 0x1454dba80; called by AVRPlayerController::Tick (state passed by value). */
	void SetControllerState(FVRControllerState State, const FVector& HeadDelta);
};
