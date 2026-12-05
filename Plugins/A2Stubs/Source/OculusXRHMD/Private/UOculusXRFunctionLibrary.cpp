#include "UOculusXRFunctionLibrary.h"

// native thunk 0x144eef3b0
void UOculusXRFunctionLibrary::AddLoadingSplashScreen(UTexture2D* Texture, const FVector& TranslationInMeters, const FRotator& Rotation, const FVector2D& SizeInMeters, const FRotator& DeltaRotation, bool bClearBeforeAdd)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144eef5c0
void UOculusXRFunctionLibrary::ClearLoadingSplashScreens()
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144eef5e0
void UOculusXRFunctionLibrary::EnableOrientationTracking(bool bOrientationTracking)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144eef660
void UOculusXRFunctionLibrary::EnablePositionTracking(bool bPositionTracking)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144eef6e0
TArray<float> UOculusXRFunctionLibrary::GetAvailableDisplayFrequencies()
{
	// TODO: reconstruct from IDA
	return TArray<float>();
}

// native thunk 0x144eef760
void UOculusXRFunctionLibrary::GetBaseRotationAndBaseOffsetInMeters(FRotator& OutRotation, FVector& OutBaseOffsetInMeters)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144eef840
void UOculusXRFunctionLibrary::GetBaseRotationAndPositionOffset(FRotator& OutRot, FVector& OutPosOffset)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144eef920
EOculusXRControllerType UOculusXRFunctionLibrary::GetControllerType(EControllerHand deviceHand)
{
	// TODO: reconstruct from IDA
	return EOculusXRControllerType();
}

// native thunk 0x144eef9a0
float UOculusXRFunctionLibrary::GetCurrentDisplayFrequency()
{
	// TODO: reconstruct from IDA
	return float();
}

// native thunk 0x144eef9d0
FString UOculusXRFunctionLibrary::GetDeviceName()
{
	// TODO: reconstruct from IDA
	return FString();
}

// native thunk 0x144eefa50
EOculusXRDeviceType UOculusXRFunctionLibrary::GetDeviceType()
{
	// TODO: reconstruct from IDA
	return EOculusXRDeviceType();
}

// native thunk 0x144eefa80
bool UOculusXRFunctionLibrary::GetEyeTrackedFoveatedRenderingSupported()
{
	// TODO: reconstruct from IDA
	return bool();
}

// native thunk 0x144eefab0
EOculusXRFoveatedRenderingLevel UOculusXRFunctionLibrary::GetFoveatedRenderingLevel()
{
	// TODO: reconstruct from IDA
	return EOculusXRFoveatedRenderingLevel();
}

// native thunk 0x144eefae0
EOculusXRFoveatedRenderingMethod UOculusXRFunctionLibrary::GetFoveatedRenderingMethod()
{
	// TODO: reconstruct from IDA
	return EOculusXRFoveatedRenderingMethod();
}

// native thunk 0x144eefb10
float UOculusXRFunctionLibrary::GetGPUFrameTime()
{
	// TODO: reconstruct from IDA
	return float();
}

// native thunk 0x144eefb40
void UOculusXRFunctionLibrary::GetGPUUtilization(bool& IsGPUAvailable, float& GPUUtilization)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144eefc30
FVector UOculusXRFunctionLibrary::GetGuardianDimensions(EOculusXRBoundaryType BoundaryType)
{
	// TODO: reconstruct from IDA
	return FVector();
}

// native thunk 0x144eefcc0
TArray<FVector> UOculusXRFunctionLibrary::GetGuardianPoints(EOculusXRBoundaryType BoundaryType, bool UsePawnSpace)
{
	// TODO: reconstruct from IDA
	return TArray<FVector>();
}

// native thunk 0x144eefdd0
EOculusXRColorSpace UOculusXRFunctionLibrary::GetHmdColorDesc()
{
	// TODO: reconstruct from IDA
	return EOculusXRColorSpace();
}

// native thunk 0x144eefe00
FOculusXRGuardianTestResult UOculusXRFunctionLibrary::GetNodeGuardianIntersection(EOculusXRTrackedDeviceType DeviceType, EOculusXRBoundaryType BoundaryType)
{
	// TODO: reconstruct from IDA
	return FOculusXRGuardianTestResult();
}

// native thunk 0x144eefef0
void UOculusXRFunctionLibrary::GetPerformanceMetrics(FOculusXRPerformanceMetrics& PerformanceMetrics)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144eeffa0
FTransform UOculusXRFunctionLibrary::GetPlayAreaTransform()
{
	// TODO: reconstruct from IDA
	return FTransform();
}

// native thunk 0x144ef0030
FOculusXRGuardianTestResult UOculusXRFunctionLibrary::GetPointGuardianIntersection(const FVector& Point, EOculusXRBoundaryType BoundaryType)
{
	// TODO: reconstruct from IDA
	return FOculusXRGuardianTestResult();
}

// native thunk 0x144ef0140
void UOculusXRFunctionLibrary::GetPose(FRotator& DeviceRotation, FVector& DevicePosition, FVector& NeckPosition, bool bUseOrienationForPlayerCamera, bool bUsePositionForPlayerCamera, const FVector& PositionScale)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144ef0360
void UOculusXRFunctionLibrary::GetRawSensorData(FVector& AngularAcceleration, FVector& LinearAcceleration, FVector& AngularVelocity, FVector& LinearVelocity, float& TimeInSeconds, EOculusXRTrackedDeviceType DeviceType)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144ef05b0
void UOculusXRFunctionLibrary::GetSuggestedCpuAndGpuPerformanceLevels(EOculusXRProcessorPerformanceLevel& CpuPerfLevel, EOculusXRProcessorPerformanceLevel& GpuPerfLevel)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144ef06a0
bool UOculusXRFunctionLibrary::GetSystemHmd3DofModeEnabled()
{
	// TODO: reconstruct from IDA
	return bool();
}

// native thunk 0x144ef06d0
bool UOculusXRFunctionLibrary::GetUserProfile(FOculusXRHmdUserProfile& Profile)
{
	// TODO: reconstruct from IDA
	return bool();
}

// native thunk 0x144ef07f0
bool UOculusXRFunctionLibrary::HasInputFocus()
{
	// TODO: reconstruct from IDA
	return bool();
}

// native thunk 0x144ef0820
bool UOculusXRFunctionLibrary::HasSystemOverlayPresent()
{
	// TODO: reconstruct from IDA
	return bool();
}

// native thunk 0x144ef0850
bool UOculusXRFunctionLibrary::IsColorPassthroughSupported()
{
	// TODO: reconstruct from IDA
	return bool();
}

// native thunk 0x144ef0880
bool UOculusXRFunctionLibrary::IsDeviceTracked(EOculusXRTrackedDeviceType DeviceType)
{
	// TODO: reconstruct from IDA
	return bool();
}

// native thunk 0x144ef0900
bool UOculusXRFunctionLibrary::IsEnvironmentDepthStarted()
{
	// TODO: reconstruct from IDA
	return bool();
}

// native thunk 0x144ef0930
bool UOculusXRFunctionLibrary::IsGuardianConfigured()
{
	// TODO: reconstruct from IDA
	return bool();
}

// native thunk 0x144ef0960
bool UOculusXRFunctionLibrary::IsGuardianDisplayed()
{
	// TODO: reconstruct from IDA
	return bool();
}

// native thunk 0x144ef0990
bool UOculusXRFunctionLibrary::IsPassthroughRecommended()
{
	// TODO: reconstruct from IDA
	return bool();
}

// native thunk 0x144ef09c0
bool UOculusXRFunctionLibrary::IsPassthroughSupported()
{
	// TODO: reconstruct from IDA
	return bool();
}

// native thunk 0x144ef09f0
void UOculusXRFunctionLibrary::SetBaseRotationAndBaseOffsetInMeters(const FRotator& Rotation, const FVector& BaseOffsetInMeters, EOrientPositionSelector::Type Options)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144ef0b20
void UOculusXRFunctionLibrary::SetBaseRotationAndPositionOffset(const FRotator& BaseRot, const FVector& PosOffset, EOrientPositionSelector::Type Options)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144ef0d10
void UOculusXRFunctionLibrary::SetClientColorDesc(EOculusXRColorSpace ColorSpace)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144ef0d80
void UOculusXRFunctionLibrary::SetColorScaleAndOffset(const FLinearColor& ColorScale, const FLinearColor& ColorOffset, bool bApplyToAllLayers)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144ef0c50
void UOculusXRFunctionLibrary::SetCPUAndGPULevels(int32 CPULevel, int32 GPULevel)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144ef0e90
void UOculusXRFunctionLibrary::SetDisplayFrequency(float RequestedFrequency)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144ef0f00
void UOculusXRFunctionLibrary::SetEnvironmentDepthHandRemoval(bool RemoveHands)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144ef0f80
void UOculusXRFunctionLibrary::SetEyeBufferSharpenType(EOculusXREyeBufferSharpenType EyeBufferSharpenType)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144ef0ff0
void UOculusXRFunctionLibrary::SetFoveatedRenderingLevel(EOculusXRFoveatedRenderingLevel level, bool isDynamic)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144ef10b0
void UOculusXRFunctionLibrary::SetFoveatedRenderingMethod(EOculusXRFoveatedRenderingMethod Method)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144ef1120
void UOculusXRFunctionLibrary::SetGuardianVisibility(bool GuardianVisible)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144ef11a0
void UOculusXRFunctionLibrary::SetLocalDimmingOn(bool LocalDimmingOn)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144ef1220
void UOculusXRFunctionLibrary::SetPositionScale3D(const FVector& PosScale3D)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144ef1280
void UOculusXRFunctionLibrary::SetSuggestedCpuAndGpuPerformanceLevels(EOculusXRProcessorPerformanceLevel CpuPerfLevel, EOculusXRProcessorPerformanceLevel GpuPerfLevel)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144ef1340
void UOculusXRFunctionLibrary::SetXROcclusionsMode(UObject* WorldContextObject, EOculusXROcclusionsMode Mode)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144ef1400
void UOculusXRFunctionLibrary::StartEnvironmentDepth()
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144ef1420
void UOculusXRFunctionLibrary::StopEnvironmentDepth()
{
	// TODO: reconstruct from IDA
}


#include "UObject/LinkerLoad.h"
void UOculusXRFunctionLibrary::Serialize(FArchive& Ar)
{
	Super::Serialize(Ar);
	FLinkerLoad* Linker = GetLinker();
	if (Ar.IsLoading() && Linker && Ar.GetLinker() == static_cast<FLinker*>(Linker) && Linker->ExportMap.IsValidIndex(GetLinkerIndex()))
	{
		const FObjectExport& Export = Linker->ExportMap[GetLinkerIndex()];
		const int64 End = Export.SerialOffset + Export.SerialSize;
		if (Ar.Tell() < End)
		{
			Ar.Seek(End);
		}
	}
}
