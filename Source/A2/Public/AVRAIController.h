// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/PlayerController.h"
#include "UObject/NoExportTypes.h"
#include "AVRAIController.generated.h"

class AVRPawn;
class UInputAction;
class UInputMappingContext;
class USceneComponent;

// shipping size 0xA00
UCLASS(Blueprintable, BlueprintType, Config=Game, NotPlaceable)
class A2_API AVRAIController : public APlayerController
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadWrite, Category="A2")
	bool bRandomMovement = false; // 0x0860
	UPROPERTY(BlueprintReadWrite, Category="A2")
	bool bPatrolMovement = false; // 0x0861
	UPROPERTY(BlueprintReadWrite, Category="A2")
	bool bOverrideBeginPlay = false; // 0x0862
	UPROPERTY(BlueprintReadWrite, Category="A2")
	float PatrolForwardDistance = 0.f; // 0x0864
	UPROPERTY(BlueprintReadWrite, Category="A2")
	FVector HomePos; // 0x0868
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputMappingContext> inputMapping; // 0x0888
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputAction> MKBInputPunch; // 0x0890
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputAction> MKBInputPrint; // 0x0898
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<USceneComponent> root; // 0x08A0
	UPROPERTY(EditDefaultsOnly, Instanced, Category="A2")
	TObjectPtr<USceneComponent> leftHand; // 0x08A8
	UPROPERTY(EditDefaultsOnly, Instanced, Category="A2")
	TObjectPtr<USceneComponent> rightHand; // 0x08B0
	UPROPERTY(EditDefaultsOnly, Instanced, Category="A2")
	TObjectPtr<USceneComponent> head; // 0x08B8
	UPROPERTY()
	TObjectPtr<AVRPawn> randomPlayer; // 0x09F0

	AVRAIController(); // 0x14535e780

	virtual void BeginPlay() override; // slot 114, 0x145363800 (EndPlay slot 115 0x14536eea0 is a jmp to APlayerController::EndPlay)
	virtual void Tick(float DeltaSeconds) override; // slot 158, 0x14537b010 (the random-input test bot)

	// Non-reflected state of the test bot (shipping offsets)
	bool bChaseRandomPlayer = false;      // +0x880 steer at / grab randomPlayer (no writer found in shipping; ctor leaves it 0)
	float DecisionTimer = 0.f;            // +0x8C0 seconds since the last decision
	bool bReachedTarget = false;          // +0x8C4
	FVector MoveTarget = FVector::ZeroVector; // +0x8C8
	FVRControllerState ControllerState;   // +0x8E0 (0x110) the simulated controller input handed to the pawn
	float NextDecisionTime = 5.f;         // +0x9F8 (ctor 5.0f)
	bool bPatrolMoving = false;           // +0x9FC
	bool bHasGravityTarget = false;       // +0x9FD

	// 0x1453722a0 (name INFERRED): the hands' / head's relative transforms and the thrusters (on until the target is reached, then the
	// brake and a 180-degree local turn of the pawn) into ControllerState, handed to the AVRPawn (0x1454dbb40).
	void SendControllerState(const FVector& Direction);

protected:
	virtual void OnPossess(APawn* InPawn) override; // slot 249, 0x1453749f0
};
