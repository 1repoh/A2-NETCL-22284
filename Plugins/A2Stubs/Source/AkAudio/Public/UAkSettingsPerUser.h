// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AkAudioTypes.h"
#include "UObject/NoExportTypes.h"
#include "UAkSettingsPerUser.generated.h"


// shipping size 0x88
UCLASS(Blueprintable, BlueprintType, Config=EditorPerProjectUserSettings)
class AKAUDIO_API UAkSettingsPerUser : public UObject
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, Config, Category="A2")
	FDirectoryPath WwiseWindowsInstallationPath; // 0x0028
	UPROPERTY(EditAnywhere, Config, Category="A2")
	FFilePath WwiseMacInstallationPath; // 0x0038
	UPROPERTY(EditAnywhere, Config, Category="A2")
	FDirectoryPath RootOutputPathOverride; // 0x0048
	UPROPERTY(Config)
	FDirectoryPath GeneratedSoundBanksFolderOverride; // 0x0058
	UPROPERTY(EditAnywhere, Config, Category="A2")
	FString WaapiIPAddress; // 0x0068
	UPROPERTY(EditAnywhere, Config, Category="A2")
	uint32 WaapiPort = 0; // 0x0078
	UPROPERTY(EditAnywhere, Config, Category="A2")
	bool bAutoConnectToWAAPI = false; // 0x007C
	UPROPERTY(EditAnywhere, Config, Category="A2")
	bool AutoSyncSelection = false; // 0x007D
	UPROPERTY(EditAnywhere, Config, Category="A2")
	uint32 WaapiTranslatorTimeout = 0; // 0x0080
	UPROPERTY(Config)
	bool SuppressGeneratedSoundBanksPathWarnings = false; // 0x0084
	UPROPERTY(Config)
	bool SoundDataGenerationSkipLanguage = false; // 0x0085
	UPROPERTY(EditAnywhere, Config, Category="A2")
	bool AskForWwiseAssetReload = false; // 0x0086

	// stand-in: skip the real class's native (non-property) export data
	virtual void Serialize(FArchive& Ar) override;
};
