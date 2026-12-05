// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "OculusXRHMDTypes.h"
#include "UObject/NoExportTypes.h"
#include "UOculusXRHMDRuntimeSettings.generated.h"


// shipping size 0xF0
UCLASS(Blueprintable, BlueprintType, Config=Engine, DefaultConfig)
class OCULUSXRHMD_API UOculusXRHMDRuntimeSettings : public UObject
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, Config, Category="A2")
	ESystemSplashBackgroundType SystemSplashBackground; // 0x0028
	UPROPERTY(EditAnywhere, Config, Category="A2")
	bool bAutoEnabled = false; // 0x0029
	UPROPERTY(EditAnywhere, Config, Category="A2")
	TArray<FOculusXRSplashDesc> SplashDescs; // 0x0030
	UPROPERTY(EditAnywhere, Config, Category="A2")
	EOculusXRXrApi XrApi; // 0x0040
	UPROPERTY(EditAnywhere, Config, Category="A2")
	EOculusXRColorSpace ColorSpace; // 0x0041
	UPROPERTY(EditAnywhere, Config, Category="A2")
	EOculusXRControllerPoseAlignment ControllerPoseAlignment; // 0x0042
	UPROPERTY(EditAnywhere, Config, Category="A2")
	bool bSupportsDash = false; // 0x0043
	UPROPERTY(EditAnywhere, Config, Category="A2")
	bool bCompositesDepth = false; // 0x0044
	UPROPERTY(EditAnywhere, Config, Category="A2")
	bool bHQDistortion = false; // 0x0045
	UPROPERTY(EditAnywhere, Config, Category="A2")
	FFilePath MetaXRJsonPath; // 0x0048
	UPROPERTY(EditAnywhere, Config, Category="A2")
	EOculusXRMPPoseRestoreType MPPoseRestoreType; // 0x0058
	UPROPERTY(EditAnywhere, Config, Category="A2")
	bool bUpdateHeadPoseForInactivePlayer = false; // 0x0059
	UPROPERTY(EditAnywhere, Config, Category="A2")
	bool bDynamicResolution = false; // 0x005A
	UPROPERTY(EditAnywhere, Config, Category="A2")
	float PixelDensityMin = 0.f; // 0x005C
	UPROPERTY(EditAnywhere, Config, Category="A2")
	float PixelDensityMax = 0.f; // 0x0060
	UPROPERTY(Config)
	int32 CPULevel = 0; // 0x0064
	UPROPERTY(Config)
	int32 GPULevel = 0; // 0x0068
	UPROPERTY(EditAnywhere, Config, Category="A2")
	TArray<EOculusXRSupportedDevices> SupportedDevices; // 0x0070
	UPROPERTY(EditAnywhere, Config, Category="A2")
	EOculusXRProcessorPerformanceLevel SuggestedCpuPerfLevel; // 0x0080
	UPROPERTY(EditAnywhere, Config, Category="A2")
	EOculusXRProcessorPerformanceLevel SuggestedGpuPerfLevel; // 0x0081
	UPROPERTY(EditAnywhere, Config, Category="A2")
	EOculusXRFoveatedRenderingMethod FoveatedRenderingMethod; // 0x0082
	UPROPERTY(EditAnywhere, Config, Category="A2")
	EOculusXRFoveatedRenderingLevel FoveatedRenderingLevel; // 0x0083
	UPROPERTY(EditAnywhere, Config, Category="A2")
	bool bDynamicFoveatedRendering = false; // 0x0084
	UPROPERTY(EditAnywhere, Config, Category="A2")
	bool bSupportEyeTrackedFoveatedRendering = false; // 0x0085
	UPROPERTY(EditAnywhere, Config, Category="A2")
	bool bCompositeDepthMobile = false; // 0x0086
	UPROPERTY(EditAnywhere, Config, Category="A2")
	bool bFocusAware = false; // 0x0087
	UPROPERTY(EditAnywhere, Config, Category="A2")
	bool bLateLatching = false; // 0x0088
	UPROPERTY(EditAnywhere, Config, Category="A2")
	bool bRequiresSystemKeyboard = false; // 0x0089
	UPROPERTY(EditAnywhere, Config, Category="A2")
	EOculusXRHandTrackingSupport HandTrackingSupport; // 0x008A
	UPROPERTY(EditAnywhere, Config, Category="A2")
	EOculusXRHandTrackingFrequency HandTrackingFrequency; // 0x008B
	UPROPERTY(EditAnywhere, Config, Category="A2")
	EOculusXRHandTrackingVersion HandTrackingVersion; // 0x008C
	UPROPERTY(EditAnywhere, Config, Category="A2")
	bool bInsightPassthroughEnabled = false; // 0x008D
	UPROPERTY(EditAnywhere, Config, Category="A2")
	bool bAnchorSupportEnabled = false; // 0x008E
	UPROPERTY(EditAnywhere, Config, Category="A2")
	bool bAnchorSharingEnabled = false; // 0x008F
	UPROPERTY(EditAnywhere, Config, Category="A2")
	bool bSceneSupportEnabled = false; // 0x0090
	UPROPERTY(EditAnywhere, Config, Category="A2")
	bool bBoundaryVisibilitySupportEnabled = false; // 0x0091
	UPROPERTY(EditAnywhere, Config, Category="A2")
	bool bDefaultBoundaryVisibilitySuppressed = false; // 0x0092
	UPROPERTY(EditAnywhere, Config, Category="A2")
	bool bBodyTrackingEnabled = false; // 0x0093
	UPROPERTY(EditAnywhere, Config, Category="A2")
	EOculusXRHMDBodyTrackingFidelity BodyTrackingFidelity; // 0x0094
	UPROPERTY(EditAnywhere, Config, Category="A2")
	EOculusXRHMDBodyJointSet BodyTrackingJointSet; // 0x0095
	UPROPERTY(EditAnywhere, Config, Category="A2")
	bool bEyeTrackingEnabled = false; // 0x0096
	UPROPERTY(EditAnywhere, Config, Category="A2")
	bool bFaceTrackingEnabled = false; // 0x0097
	UPROPERTY(EditAnywhere, Config, Category="A2")
	TSet<EFaceTrackingDataSourceConfig> FaceTrackingDataSource; // 0x0098
	UPROPERTY(EditAnywhere, Config, Category="A2")
	bool bDeploySoToDevice = false; // 0x00E8
	UPROPERTY(EditAnywhere, Config, Category="A2")
	bool bIterativeCookOnTheFly = false; // 0x00E9
	UPROPERTY(EditAnywhere, Config, Category="A2")
	bool bSupportExperimentalFeatures = false; // 0x00EA
	UPROPERTY(EditAnywhere, Config, Category="A2")
	EProcessorFavor ProcessorFavor; // 0x00EB
	UPROPERTY(EditAnywhere, Config, Category="A2")
	bool bTileTurnOffEnabled = false; // 0x00EC

	// stand-in: skip the real class's native (non-property) export data
	virtual void Serialize(FArchive& Ar) override;
};
