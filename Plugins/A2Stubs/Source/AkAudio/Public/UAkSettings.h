// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AkAudioTypes.h"
#include "Engine/EngineTypes.h"
#include "UObject/NoExportTypes.h"
#include "UAkSettings.generated.h"

class UAkAcousticTexture;
class UAkAudioEvent;
class UAkAuxBus;
class UAkInitBank;
class UAkRtpc;
class UDataTable;
class UPhysicalMaterial;

// shipping size 0x420
UCLASS(Blueprintable, BlueprintType, Config=Game, DefaultConfig)
class AKAUDIO_API UAkSettings : public UObject
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, Config, Category="A2")
	uint8 MaxSimultaneousReverbVolumes = 0; // 0x0028
	UPROPERTY(EditAnywhere, Config, Category="A2")
	FFilePath WwiseProjectPath; // 0x0030
	UPROPERTY()
	FDirectoryPath WwiseSoundDataFolder; // 0x0040
	UPROPERTY(EditAnywhere, Config, Category="A2")
	FDirectoryPath RootOutputPath; // 0x0050
	UPROPERTY(Config)
	FDirectoryPath GeneratedSoundBanksFolder; // 0x0060
	UPROPERTY(EditAnywhere, Config, Category="A2")
	FDirectoryPath WwiseStagingDirectory; // 0x0070
	UPROPERTY(Config)
	bool bSoundBanksTransfered = false; // 0x0080
	UPROPERTY(Config)
	bool bAssetsMigrated = false; // 0x0081
	UPROPERTY(Config)
	bool bProjectMigrated = false; // 0x0082
	UPROPERTY(Config)
	bool bAutoConnectToWAAPI = false; // 0x0083
	UPROPERTY(EditAnywhere, Config, Category="A2")
	TEnumAsByte<ECollisionChannel> DefaultOcclusionCollisionChannel; // 0x0084
	UPROPERTY(EditAnywhere, Config, Category="A2")
	TEnumAsByte<ECollisionChannel> DefaultFitToGeometryCollisionChannel; // 0x0085
	UPROPERTY(Config)
	TMap<TSoftObjectPtr<UPhysicalMaterial>, FAkGeometrySurfacePropertiesToMap> AkGeometryMap; // 0x0088
	UPROPERTY(EditAnywhere, Config, Category="A2")
	TSoftObjectPtr<UAkAcousticTexture> DefaultAcousticTexture; // 0x00D8
	UPROPERTY(EditAnywhere, Config, Category="A2")
	float DefaultTransmissionLoss = 0.f; // 0x0100
	UPROPERTY(EditAnywhere, Config, Category="A2")
	TSoftObjectPtr<UDataTable> GeometrySurfacePropertiesTable; // 0x0108
	UPROPERTY(EditAnywhere, Config, Category="A2")
	float GlobalDecayAbsorption = 0.f; // 0x0130
	UPROPERTY(EditAnywhere, Config, Category="A2")
	TSoftObjectPtr<UAkAuxBus> DefaultReverbAuxBus; // 0x0138
	UPROPERTY(Config)
	TMap<float, TSoftObjectPtr<UAkAuxBus>> EnvironmentDecayAuxBusMap; // 0x0160
	UPROPERTY(EditAnywhere, Config, Category="A2")
	TSoftObjectPtr<UDataTable> ReverbAssignmentTable; // 0x01B0
	UPROPERTY(EditAnywhere, Config, Category="A2")
	FString HFDampingName; // 0x01D8
	UPROPERTY(EditAnywhere, Config, Category="A2")
	FString DecayEstimateName; // 0x01E8
	UPROPERTY(EditAnywhere, Config, Category="A2")
	FString TimeToFirstReflectionName; // 0x01F8
	UPROPERTY(EditAnywhere, Config, Category="A2")
	TSoftObjectPtr<UAkRtpc> HFDampingRTPC; // 0x0208
	UPROPERTY(EditAnywhere, Config, Category="A2")
	TSoftObjectPtr<UAkRtpc> DecayEstimateRTPC; // 0x0230
	UPROPERTY(EditAnywhere, Config, Category="A2")
	TSoftObjectPtr<UAkRtpc> TimeToFirstReflectionRTPC; // 0x0258
	UPROPERTY(EditAnywhere, Config, Category="A2")
	TSoftObjectPtr<UAkAudioEvent> AudioInputEvent; // 0x0280
	UPROPERTY(Config)
	TMap<FGuid, FAkAcousticTextureParams> AcousticTextureParamsMap; // 0x02A8
	UPROPERTY(Config)
	bool SplitSwitchContainerMedia = false; // 0x02F8
	UPROPERTY(Config)
	bool SplitMediaPerFolder = false; // 0x02F9
	UPROPERTY(Config)
	bool UseEventBasedPackaging = false; // 0x02FA
	UPROPERTY()
	FString CommandletCommitMessage; // 0x0300
	UPROPERTY(EditAnywhere, Config, Category="A2")
	TMap<FString, FString> UnrealCultureToWwiseCulture; // 0x0310
	UPROPERTY(EditAnywhere, Config, Category="A2")
	FString DefaultAssetCreationPath; // 0x0360
	UPROPERTY(EditAnywhere, Config, Category="A2")
	TSoftObjectPtr<UAkInitBank> InitBank; // 0x0370
	UPROPERTY(EditAnywhere, Config, Category="A2")
	EAkUnrealAudioRouting AudioRouting; // 0x0398
	UPROPERTY(EditAnywhere, Config, Category="A2")
	bool bWwiseSoundEngineEnabled = false; // 0x039C
	UPROPERTY(EditAnywhere, Config, Category="A2")
	bool bWwiseAudioLinkEnabled = false; // 0x039D
	UPROPERTY(EditAnywhere, Config, Category="A2")
	bool bAkAudioMixerEnabled = false; // 0x039E
	UPROPERTY(EditAnywhere, Config, Category="A2")
	float DefaultScalingFactor = 0.f; // 0x03A0
	UPROPERTY(Config)
	bool AskedToUseNewAssetManagement = false; // 0x03A4
	UPROPERTY(Config)
	bool bEnableMultiCoreRendering = false; // 0x03A5
	UPROPERTY(Config)
	bool MigratedEnableMultiCoreRendering = false; // 0x03A6
	UPROPERTY(Config)
	bool FixupRedirectorsDuringMigration = false; // 0x03A7
	UPROPERTY(Config)
	FDirectoryPath WwiseWindowsInstallationPath; // 0x03A8
	UPROPERTY(Config)
	FFilePath WwiseMacInstallationPath; // 0x03B8

	// stand-in: skip the real class's native (non-property) export data
	virtual void Serialize(FArchive& Ar) override;
};
