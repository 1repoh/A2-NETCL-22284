// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Components/SceneComponent.h"
#include "UGrabbableReference.generated.h"

class UGrabbableComponent;

// shipping size 0x240
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UGrabbableReference : public USceneComponent
{
	GENERATED_BODY()

public:
	UPROPERTY(Instanced)
	TObjectPtr<UGrabbableComponent> BaseGrabbable; // 0x0230
	UPROPERTY()
	bool bFollowRefEvenIfAlreadyGrabbed = false; // 0x0238

	UGrabbableReference();
};
