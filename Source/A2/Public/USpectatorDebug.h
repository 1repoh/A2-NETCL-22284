// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "UObject/NoExportTypes.h"
#include "USpectatorDebug.generated.h"

class ULuauCameraPlugin;

// shipping size 0x38
UCLASS(Blueprintable, BlueprintType)
class A2_API USpectatorDebug : public UObject
{
	GENERATED_BODY()

public:
	UPROPERTY(Instanced)
	TObjectPtr<ULuauCameraPlugin> CameraPlugin; // 0x0028
	UPROPERTY()
	bool GoalExplosions = false; // 0x0030
	UPROPERTY()
	bool ScrapRunSpinners = false; // 0x0031
	UPROPERTY()
	bool PlaceBallHereVisuals = false; // 0x0032
	UPROPERTY()
	float ReplayBallScaleMultiplier = 0.f; // 0x0034

	UFUNCTION()
	void SetBallScaleMultiplier(const float BallScale); // thunk 0x145343560
	UFUNCTION()
	void SetGoalExplosions(bool bEnabled); // thunk 0x1453437b0
	UFUNCTION()
	void SetPlaceBallHereEnabled(const bool bEnabled); // thunk 0x145343f80
	UFUNCTION()
	void SetSpinners(bool bEnabled); // thunk 0x1453440c0
};
