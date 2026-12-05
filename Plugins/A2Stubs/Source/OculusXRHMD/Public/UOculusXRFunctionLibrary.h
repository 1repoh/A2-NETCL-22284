// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "HeadMountedDisplayTypes.h"
#include "InputCoreTypes.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "OculusXRHMDTypes.h"
#include "UObject/NoExportTypes.h"
#include "UOculusXRFunctionLibrary.generated.h"

class UObject;
class UTexture2D;

// shipping size 0x28
UCLASS(Blueprintable, BlueprintType)
class OCULUSXRHMD_API UOculusXRFunctionLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:

	UFUNCTION(BlueprintCallable, Category="A2")
	static void AddLoadingSplashScreen(UTexture2D* Texture, const FVector& TranslationInMeters, const FRotator& Rotation, const FVector2D& SizeInMeters, const FRotator& DeltaRotation, bool bClearBeforeAdd); // thunk 0x144eef3b0
	UFUNCTION(BlueprintCallable, Category="A2")
	static void ClearLoadingSplashScreens(); // thunk 0x144eef5c0
	UFUNCTION(BlueprintCallable, Category="A2")
	static void EnableOrientationTracking(bool bOrientationTracking); // thunk 0x144eef5e0
	UFUNCTION(BlueprintCallable, Category="A2")
	static void EnablePositionTracking(bool bPositionTracking); // thunk 0x144eef660
	UFUNCTION(BlueprintPure, Category="A2")
	static TArray<float> GetAvailableDisplayFrequencies(); // thunk 0x144eef6e0
	UFUNCTION(BlueprintPure, Category="A2")
	static void GetBaseRotationAndBaseOffsetInMeters(FRotator& OutRotation, FVector& OutBaseOffsetInMeters); // thunk 0x144eef760
	UFUNCTION(BlueprintCallable, Category="A2")
	static void GetBaseRotationAndPositionOffset(FRotator& OutRot, FVector& OutPosOffset); // thunk 0x144eef840
	UFUNCTION(BlueprintPure, Category="A2")
	static EOculusXRControllerType GetControllerType(EControllerHand deviceHand); // thunk 0x144eef920
	UFUNCTION(BlueprintPure, Category="A2")
	static float GetCurrentDisplayFrequency(); // thunk 0x144eef9a0
	UFUNCTION(BlueprintPure, Category="A2")
	static FString GetDeviceName(); // thunk 0x144eef9d0
	UFUNCTION(BlueprintPure, Category="A2")
	static EOculusXRDeviceType GetDeviceType(); // thunk 0x144eefa50
	UFUNCTION(BlueprintCallable, Category="A2")
	static bool GetEyeTrackedFoveatedRenderingSupported(); // thunk 0x144eefa80
	UFUNCTION(BlueprintPure, Category="A2")
	static EOculusXRFoveatedRenderingLevel GetFoveatedRenderingLevel(); // thunk 0x144eefab0
	UFUNCTION(BlueprintCallable, Category="A2")
	static EOculusXRFoveatedRenderingMethod GetFoveatedRenderingMethod(); // thunk 0x144eefae0
	UFUNCTION(BlueprintPure, Category="A2")
	static float GetGPUFrameTime(); // thunk 0x144eefb10
	UFUNCTION(BlueprintPure, Category="A2")
	static void GetGPUUtilization(bool& IsGPUAvailable, float& GPUUtilization); // thunk 0x144eefb40
	UFUNCTION(BlueprintPure, Category="A2")
	static FVector GetGuardianDimensions(EOculusXRBoundaryType BoundaryType); // thunk 0x144eefc30
	UFUNCTION(BlueprintPure, Category="A2")
	static TArray<FVector> GetGuardianPoints(EOculusXRBoundaryType BoundaryType, bool UsePawnSpace); // thunk 0x144eefcc0
	UFUNCTION(BlueprintPure, Category="A2")
	static EOculusXRColorSpace GetHmdColorDesc(); // thunk 0x144eefdd0
	UFUNCTION(BlueprintCallable, Category="A2")
	static FOculusXRGuardianTestResult GetNodeGuardianIntersection(EOculusXRTrackedDeviceType DeviceType, EOculusXRBoundaryType BoundaryType); // thunk 0x144eefe00
	UFUNCTION(BlueprintPure, Category="A2")
	static void GetPerformanceMetrics(FOculusXRPerformanceMetrics& PerformanceMetrics); // thunk 0x144eefef0
	UFUNCTION(BlueprintPure, Category="A2")
	static FTransform GetPlayAreaTransform(); // thunk 0x144eeffa0
	UFUNCTION(BlueprintCallable, Category="A2")
	static FOculusXRGuardianTestResult GetPointGuardianIntersection(const FVector& Point, EOculusXRBoundaryType BoundaryType); // thunk 0x144ef0030
	UFUNCTION(BlueprintPure, Category="A2")
	static void GetPose(FRotator& DeviceRotation, FVector& DevicePosition, FVector& NeckPosition, bool bUseOrienationForPlayerCamera, bool bUsePositionForPlayerCamera, const FVector& PositionScale); // thunk 0x144ef0140
	UFUNCTION(BlueprintPure, Category="A2")
	static void GetRawSensorData(FVector& AngularAcceleration, FVector& LinearAcceleration, FVector& AngularVelocity, FVector& LinearVelocity, float& TimeInSeconds, EOculusXRTrackedDeviceType DeviceType); // thunk 0x144ef0360
	UFUNCTION(BlueprintCallable, Category="A2")
	static void GetSuggestedCpuAndGpuPerformanceLevels(EOculusXRProcessorPerformanceLevel& CpuPerfLevel, EOculusXRProcessorPerformanceLevel& GpuPerfLevel); // thunk 0x144ef05b0
	UFUNCTION(BlueprintPure, Category="A2")
	static bool GetSystemHmd3DofModeEnabled(); // thunk 0x144ef06a0
	UFUNCTION(BlueprintPure, Category="A2")
	static bool GetUserProfile(FOculusXRHmdUserProfile& Profile); // thunk 0x144ef06d0
	UFUNCTION(BlueprintPure, Category="A2")
	static bool HasInputFocus(); // thunk 0x144ef07f0
	UFUNCTION(BlueprintPure, Category="A2")
	static bool HasSystemOverlayPresent(); // thunk 0x144ef0820
	UFUNCTION(BlueprintCallable, Category="A2")
	static bool IsColorPassthroughSupported(); // thunk 0x144ef0850
	UFUNCTION(BlueprintPure, Category="A2")
	static bool IsDeviceTracked(EOculusXRTrackedDeviceType DeviceType); // thunk 0x144ef0880
	UFUNCTION(BlueprintPure, Category="A2")
	static bool IsEnvironmentDepthStarted(); // thunk 0x144ef0900
	UFUNCTION(BlueprintPure, Category="A2")
	static bool IsGuardianConfigured(); // thunk 0x144ef0930
	UFUNCTION(BlueprintPure, Category="A2")
	static bool IsGuardianDisplayed(); // thunk 0x144ef0960
	UFUNCTION(BlueprintCallable, Category="A2")
	static bool IsPassthroughRecommended(); // thunk 0x144ef0990
	UFUNCTION(BlueprintCallable, Category="A2")
	static bool IsPassthroughSupported(); // thunk 0x144ef09c0
	UFUNCTION(BlueprintCallable, Category="A2")
	static void SetBaseRotationAndBaseOffsetInMeters(const FRotator& Rotation, const FVector& BaseOffsetInMeters, EOrientPositionSelector::Type Options); // thunk 0x144ef09f0
	UFUNCTION(BlueprintCallable, Category="A2")
	static void SetBaseRotationAndPositionOffset(const FRotator& BaseRot, const FVector& PosOffset, EOrientPositionSelector::Type Options); // thunk 0x144ef0b20
	UFUNCTION(BlueprintCallable, Category="A2")
	static void SetClientColorDesc(EOculusXRColorSpace ColorSpace); // thunk 0x144ef0d10
	UFUNCTION(BlueprintCallable, Category="A2")
	static void SetColorScaleAndOffset(const FLinearColor& ColorScale, const FLinearColor& ColorOffset, bool bApplyToAllLayers); // thunk 0x144ef0d80
	UFUNCTION(BlueprintCallable, Category="A2")
	static void SetCPUAndGPULevels(int32 CPULevel, int32 GPULevel); // thunk 0x144ef0c50
	UFUNCTION(BlueprintCallable, Category="A2")
	static void SetDisplayFrequency(float RequestedFrequency); // thunk 0x144ef0e90
	UFUNCTION(BlueprintCallable, Category="A2")
	static void SetEnvironmentDepthHandRemoval(bool RemoveHands); // thunk 0x144ef0f00
	UFUNCTION(BlueprintCallable, Category="A2")
	static void SetEyeBufferSharpenType(EOculusXREyeBufferSharpenType EyeBufferSharpenType); // thunk 0x144ef0f80
	UFUNCTION(BlueprintCallable, Category="A2")
	static void SetFoveatedRenderingLevel(EOculusXRFoveatedRenderingLevel level, bool isDynamic); // thunk 0x144ef0ff0
	UFUNCTION(BlueprintCallable, Category="A2")
	static void SetFoveatedRenderingMethod(EOculusXRFoveatedRenderingMethod Method); // thunk 0x144ef10b0
	UFUNCTION(BlueprintCallable, Category="A2")
	static void SetGuardianVisibility(bool GuardianVisible); // thunk 0x144ef1120
	UFUNCTION(BlueprintCallable, Category="A2")
	static void SetLocalDimmingOn(bool LocalDimmingOn); // thunk 0x144ef11a0
	UFUNCTION(BlueprintCallable, Category="A2")
	static void SetPositionScale3D(const FVector& PosScale3D); // thunk 0x144ef1220
	UFUNCTION(BlueprintCallable, Category="A2")
	static void SetSuggestedCpuAndGpuPerformanceLevels(EOculusXRProcessorPerformanceLevel CpuPerfLevel, EOculusXRProcessorPerformanceLevel GpuPerfLevel); // thunk 0x144ef1280
	UFUNCTION(BlueprintCallable, Category="A2")
	static void SetXROcclusionsMode(UObject* WorldContextObject, EOculusXROcclusionsMode Mode); // thunk 0x144ef1340
	UFUNCTION(BlueprintCallable, Category="A2")
	static void StartEnvironmentDepth(); // thunk 0x144ef1400
	UFUNCTION(BlueprintCallable, Category="A2")
	static void StopEnvironmentDepth(); // thunk 0x144ef1420

	// stand-in: skip the real class's native (non-property) export data
	virtual void Serialize(FArchive& Ar) override;
};
