// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Engine/DataAsset.h"
#include "UGrabConfig.generated.h"


// shipping size 0x50
UCLASS(Blueprintable, BlueprintType)
class A2_API UGrabConfig : public UDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, Category="A2")
	bool useHistory = false; // 0x0030
	UPROPERTY(EditAnywhere, Category="A2")
	float historyMaxTime = 0.f; // 0x0034
	UPROPERTY(EditAnywhere, Category="A2")
	float throwSpeedMultiplier = 0.f; // 0x0038
	UPROPERTY(EditAnywhere, Category="A2")
	int32 maxLostTrackingEstimatedPoints = 0; // 0x003C
	UPROPERTY(EditAnywhere, Category="A2")
	float linVelThrowMulti = 0.f; // 0x0040
	UPROPERTY(EditAnywhere, Category="A2")
	float angVelIntoLinVelThrowMulti = 0.f; // 0x0044
	UPROPERTY(EditAnywhere, Category="A2")
	bool allowReleaseDampening = false; // 0x0048

	UGrabConfig(const FObjectInitializer& ObjectInitializer); // 0x1453259b0
};
