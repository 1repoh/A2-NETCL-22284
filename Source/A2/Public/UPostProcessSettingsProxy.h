// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "UObject/NoExportTypes.h"
#include "UPostProcessSettingsProxy.generated.h"


// shipping size 0x58
UCLASS(Blueprintable, BlueprintType)
class A2_API UPostProcessSettingsProxy : public UObject
{
	GENERATED_BODY()

public:
	UPROPERTY()
	float BloomIntensity = 0.f; // 0x0030
	UPROPERTY()
	float BloomThreshold = 0.f; // 0x0034
	UPROPERTY()
	float DepthOfFieldFstop = 0.f; // 0x0038
	UPROPERTY()
	float DepthOfFieldFocalDistance = 0.f; // 0x003C
	UPROPERTY()
	float DepthOfFieldSensorWidth = 0.f; // 0x0040
	UPROPERTY()
	float ChromaticAberrationIntensity = 0.f; // 0x0044
	UPROPERTY()
	float MotionBlurAmount = 0.f; // 0x0048
	UPROPERTY()
	float VignetteIntensity = 0.f; // 0x004C
	UPROPERTY()
	float AutoExposureBias = 0.f; // 0x0050

	UFUNCTION()
	float GetAutoExposureBias(); // thunk 0x145334b70
	UFUNCTION()
	float GetBloomIntensity(); // thunk 0x145334ba0
	UFUNCTION()
	float GetBloomThreshold(); // thunk 0x145334bd0
	UFUNCTION()
	float GetChromaticAberrationIntensity(); // thunk 0x145334c00
	UFUNCTION()
	float GetDepthOfFieldFocalDistance(); // thunk 0x145334c30
	UFUNCTION()
	float GetDepthOfFieldFstop(); // thunk 0x145334c60
	UFUNCTION()
	float GetDepthOfFieldSensorWidth(); // thunk 0x145334c90
	UFUNCTION()
	float GetMotionBlurAmount(); // thunk 0x145334cc0
	UFUNCTION()
	float GetVignetteIntensity(); // thunk 0x145334cf0
	UFUNCTION()
	void Reset(); // thunk 0x1453353b0
	UFUNCTION()
	void SetAutoExposureBias(float Value); // thunk 0x1453358b0
	UFUNCTION()
	void SetBloomIntensity(float Value); // thunk 0x145335940
	UFUNCTION()
	void SetBloomThreshold(float Value); // thunk 0x1453359d0
	UFUNCTION()
	void SetChromaticAberrationIntensity(float Value); // thunk 0x145335a60
	UFUNCTION()
	void SetDepthOfFieldFocalDistance(float Value); // thunk 0x145335af0
	UFUNCTION()
	void SetDepthOfFieldFstop(float Value); // thunk 0x145335b80
	UFUNCTION()
	void SetDepthOfFieldSensorWidth(float Value); // thunk 0x145335c10
	UFUNCTION()
	void SetMotionBlurAmount(float Value); // thunk 0x145335d30
	UFUNCTION()
	void SetVignetteIntensity(float Value); // thunk 0x145335f90

	// Non-reflected (shipping +0x28): the post-process settings that every UFUNCTION accessor reads/writes.
	// Never assigned inside this class (ctor 0x141770f80 only sets the vtable); the owner (ULuauCameraPlugin?) sets it.
	struct FPostProcessSettings* Settings = nullptr; // shipping +0x28
};
