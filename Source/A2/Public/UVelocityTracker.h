// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "AVRPawn.h"
#include "Components/SceneComponent.h"
#include "UVelocityTracker.generated.h"


// shipping size 0x2C0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UVelocityTracker : public USceneComponent
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, Category="A2")
	bool doManualTick = false; // 0x0230
	UPROPERTY(EditDefaultsOnly, Category="A2")
	int32 maxDataPoints = 0; // 0x0234

	UVelocityTracker(); // 0x14549a1f0

	virtual void BeginPlay() override; // slot 118, 0x1454a26a0
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override; // slot 121, 0x1454ce040

	// ---- Non-reflected (mc helper #27): the same 0x40-byte sampler type as AVRPawn +0x720 (Init 0x1454B12C0, AddSample 0x1454D1D90). ----
	// No native code reads them back (every GetAverage 0x1454ABFD0 caller is AVRPawn). Names INFERRED from the Tick inputs.
	FA2PawnVelocitySampler ParentLocationSampler; // shipping +0x238: AttachParent's RelativeLocation, or the own world location without a parent
	FA2PawnVelocitySampler LocationSampler;       // shipping +0x278: own world location (ComponentToWorld translation)
};
