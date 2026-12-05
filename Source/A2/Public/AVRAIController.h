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
};
