// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Components/SceneComponent.h"
#include "USuperThrowableComponent.generated.h"

class UGrabComponent;

// shipping size 0x250
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API USuperThrowableComponent : public USceneComponent
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, Category="A2")
	float minimumSuperThrowVelocity = 0.f; // 0x0230

	UFUNCTION()
	void ApplySuperThrowOnRelease(UGrabComponent* grabComponent); // thunk 0x1453425d0
	UFUNCTION()
	void SaveVelocityAndTimeOnGrab(UGrabComponent* grabComponent); // thunk 0x145342d50


	USuperThrowableComponent(const FObjectInitializer& ObjectInitializer);
	virtual void BeginPlay() override;

protected:
	// non-reflected (shipping +0x234..+0x240); defaults from the ctor 0x1453418b0
	float SuperThrowWindow = 0.5f; // +0x234 max seconds between grab and release
	float GrabTime = 0.f;          // +0x238 world time at grab
	float GrabSpeed = 0.f;         // +0x23C speed of the primitive at grab
	float SuperThrowScale = 2.f;   // +0x240 multiplier on GrabSpeed added along the release velocity
};
