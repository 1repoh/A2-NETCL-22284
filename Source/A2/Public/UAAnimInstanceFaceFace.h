// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Animation/AnimInstance.h"
#include "UObject/NoExportTypes.h"
#include "UAAnimInstanceFaceFace.generated.h"

class APlayerRenderer;

// shipping size 0x480
UCLASS(Blueprintable, BlueprintType, Transient)
class A2_API UAAnimInstanceFaceFace : public UAnimInstance
{
	GENERATED_BODY()

public:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="A2")
	TObjectPtr<APlayerRenderer> playerRenderer; // 0x03D0
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="A2")
	FVector lHandPos_WS; // 0x03D8
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="A2")
	FVector rHandPos_WS; // 0x03F0
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FVector leftHandOffset_LS; // 0x0408
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FVector rightHandOffset_LS; // 0x0420
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="A2")
	FRotator headRot; // 0x0438
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="A2")
	FRotator lHandRot; // 0x0450
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="A2")
	FRotator rHandRot; // 0x0468


	UAAnimInstanceFaceFace(const FObjectInitializer& ObjectInitializer); // InternalConstructor 0x145307f40 (forwards the initializer)

protected:
	virtual void NativeUpdateAnimation(float DeltaSeconds) override; // slot 101, 0x145373c40

	// non-reflected (shipping offsets), multiplied onto the renderer's head/hand component rotations
	FQuat HeadRotationOffset = FQuat(FRotator(180.0, -90.0, 0.0));     // +0x370
	FQuat LeftHandRotationOffset = FQuat(FRotator(0.0, 0.0, -90.0));   // +0x390
	FQuat RightHandRotationOffset = FQuat(FRotator(0.0, 0.0, -90.0));  // +0x3B0
};
