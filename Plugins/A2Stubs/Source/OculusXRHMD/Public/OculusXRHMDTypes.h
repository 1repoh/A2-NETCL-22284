// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "OculusXRHMDTypes.generated.h"


UENUM(BlueprintType)
enum class EFaceTrackingDataSourceConfig : uint8
{
	Visual = 0,
	Audio = 1,
	MAX = 2,
};

UENUM(BlueprintType)
enum class EOculusXRBoundaryType : uint8
{
	Boundary_Outer = 0,
	Boundary_PlayArea = 1,
};

UENUM(BlueprintType)
enum EOculusXRColorMapType : int
{
	ColorMapType_None = 0,
	ColorMapType_GrayscaleToColor = 1,
	ColorMapType_Grayscale = 2,
	ColorMapType_ColorAdjustment = 3,
	ColorMapType_ColorLut = 4,
	ColorMapType_ColorLut_Interpolated = 5,
	ColorMapType_MAX = 255,
};

UENUM(BlueprintType)
enum class EOculusXRColorSpace : uint8
{
	Unknown = 0,
	Unmanaged = 1,
	Rec_2020 = 2,
	Rec_709 = 3,
	Rift_CV1 = 4,
	Rift_S = 5,
	Quest = 6,
	P3 = 7,
	Adobe_RGB = 8,
};

UENUM(BlueprintType)
enum class EOculusXRControllerPoseAlignment : uint8
{
	Default = 0,
	Grip = 1,
	Aim = 2,
};

UENUM(BlueprintType)
enum class EOculusXRControllerType : uint8
{
	None = 0,
	MetaQuestTouch = 1,
	MetaQuestTouchPro = 2,
	MetaQuestTouchPlus = 3,
	Unknown = 127,
};

UENUM(BlueprintType)
enum class EOculusXRDeviceType : uint8
{
	OculusMobile_Deprecated0 = 0,
	OculusQuest_Deprecated = 1,
	OculusQuest2 = 2,
	MetaQuestPro = 3,
	MetaQuest3 = 4,
	Rift = 100,
	Rift_S = 101,
	Quest_Link_Deprecated = 102,
	Quest2_Link = 103,
	MetaQuestProLink = 104,
	MetaQuest3Link = 105,
	OculusUnknown = 200,
};

UENUM(BlueprintType)
enum class EOculusXREyeBufferSharpenType : uint8
{
	SLST_None = 0,
	SLST_Normal = 1,
	SLST_Quality = 2,
	SLST_Auto = 3,
	SLST_MAX = 4,
};

UENUM(BlueprintType)
enum class EOculusXRFoveatedRenderingLevel : uint8
{
	Off = 0,
	Low = 1,
	Medium = 2,
	High = 3,
	HighTop = 4,
};

UENUM(BlueprintType)
enum class EOculusXRFoveatedRenderingMethod : uint8
{
	FixedFoveatedRendering = 0,
	EyeTrackedFoveatedRendering = 1,
};

UENUM(BlueprintType)
enum class EOculusXRHMDBodyJointSet : uint8
{
	UpperBody = 0,
	FullBody = 1,
};

UENUM(BlueprintType)
enum class EOculusXRHMDBodyTrackingFidelity : uint8
{
	Unset = 0,
	Low = 1,
	High = 2,
};

UENUM(BlueprintType)
enum class EOculusXRHandTrackingFrequency : uint8
{
	LOW = 0,
	HIGH = 1,
	MAX = 2,
};

UENUM(BlueprintType)
enum class EOculusXRHandTrackingSupport : uint8
{
	ControllersOnly = 0,
	ControllersAndHands = 1,
	HandsOnly = 2,
};

UENUM(BlueprintType)
enum class EOculusXRHandTrackingVersion : uint8
{
	Default = 0,
	V1 = 1,
	V2 = 2,
};

UENUM(BlueprintType)
enum class EOculusXRMPPoseRestoreType : uint8
{
	Disabled = 0,
	PositionOnly = 1,
	PositionAndRotation = 2,
};

UENUM(BlueprintType)
enum class EOculusXROcclusionsMode : uint8
{
	Disabled = 0,
	HardOcclusions = 1,
	SoftOcclusions = 2,
};

UENUM(BlueprintType)
enum EOculusXRPassthroughLayerOrder : int
{
	PassthroughLayerOrder_Overlay = 0,
	PassthroughLayerOrder_Underlay = 1,
	PassthroughLayerOrder_MAX = 255,
};

UENUM(BlueprintType)
enum class EOculusXRProcessorPerformanceLevel : uint8
{
	PowerSavings = 0,
	SustainedLow = 1,
	SustainedHigh = 2,
	Boost = 3,
};

UENUM()
enum class EOculusXRSupportedDevices : uint8
{
	Quest2 = 1,
	QuestPro = 2,
	Quest3 = 3,
};

UENUM(BlueprintType)
enum class EOculusXRTrackedDeviceType : uint8
{
	None = 0,
	HMD = 1,
	LTouch = 2,
	RTouch = 3,
	Touch = 4,
	DeviceObjectZero = 5,
	All = 6,
};

UENUM(BlueprintType)
enum class EOculusXRXrApi : uint8
{
	OVRPluginOpenXR = 0,
	NativeOpenXR = 1,
};

UENUM(BlueprintType)
enum class EProcessorFavor : uint8
{
	FavorEqually = 0,
	FavorCPU = 1,
	FavorGPU = 2,
};

UENUM(BlueprintType)
enum class ESystemSplashBackgroundType : uint8
{
	Black = 0,
	Contextual = 1,
};

// size 0x38
USTRUCT(BlueprintType)
struct OCULUSXRHMD_API FOculusXRGuardianTestResult
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	bool IsTriggering = false; // 0x0000
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	EOculusXRTrackedDeviceType DeviceType; // 0x0001
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	float ClosestDistance = 0.f; // 0x0004
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FVector ClosestPoint; // 0x0008
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FVector ClosestPointNormal; // 0x0020
};

// size 0x20
USTRUCT(BlueprintType)
struct OCULUSXRHMD_API FOculusXRHmdUserProfileField
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite, Category="A2")
	FString FieldName; // 0x0000
	UPROPERTY(BlueprintReadWrite, Category="A2")
	FString FieldValue; // 0x0010
};

// size 0x50
USTRUCT(BlueprintType)
struct OCULUSXRHMD_API FOculusXRHmdUserProfile
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite, Category="A2")
	FString Name; // 0x0000
	UPROPERTY(BlueprintReadWrite, Category="A2")
	FString Gender; // 0x0010
	UPROPERTY(BlueprintReadWrite, Category="A2")
	float PlayerHeight = 0.f; // 0x0020
	UPROPERTY(BlueprintReadWrite, Category="A2")
	float EyeHeight = 0.f; // 0x0024
	UPROPERTY(BlueprintReadWrite, Category="A2")
	float IPD = 0.f; // 0x0028
	UPROPERTY(BlueprintReadWrite, Category="A2")
	FVector2D NeckToEyeDistance; // 0x0030
	UPROPERTY(BlueprintReadWrite, Category="A2")
	TArray<FOculusXRHmdUserProfileField> ExtraFields; // 0x0040
};

// size 0x38
USTRUCT(BlueprintType)
struct OCULUSXRHMD_API FOculusXRPerformanceMetrics
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	float AppCpuTime = 0.f; // 0x0000
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	float AppGpuTime = 0.f; // 0x0004
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	float ComCpuTime = 0.f; // 0x0008
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	float ComGpuTime = 0.f; // 0x000C
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	int32 DroppedFrames = 0; // 0x0010
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	float GpuUtil = 0.f; // 0x0014
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	float CpuUtilAvg = 0.f; // 0x0018
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	float CpuUtilWorst = 0.f; // 0x001C
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	int32 ComSpaceWarpMode = 0; // 0x0020
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TArray<float> CpuCoreUtil; // 0x0028
};

// size 0xF0
USTRUCT(BlueprintType)
struct OCULUSXRHMD_API FOculusXRSplashDesc
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, Config, Category="A2")
	FSoftObjectPath TexturePath; // 0x0000
	UPROPERTY(EditAnywhere, Config, Category="A2")
	FTransform TransformInMeters; // 0x0020
	UPROPERTY(EditAnywhere, Config, Category="A2")
	FVector2D QuadSizeInMeters; // 0x0080
	UPROPERTY(EditAnywhere, Config, Category="A2")
	FQuat DeltaRotation; // 0x0090
	UPROPERTY(EditAnywhere, Config, Category="A2")
	FVector2D TextureOffset; // 0x00B0
	UPROPERTY(EditAnywhere, Config, Category="A2")
	FVector2D TextureScale; // 0x00C0
	UPROPERTY(EditAnywhere, Config, Category="A2")
	bool bNoAlphaChannel = false; // 0x00D0
};

