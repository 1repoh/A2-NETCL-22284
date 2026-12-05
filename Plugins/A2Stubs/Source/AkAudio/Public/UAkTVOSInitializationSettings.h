// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AkAudioTypes.h"
#include "UAkPlatformInitialisationSettingsBase.h"
#include "UObject/NoExportTypes.h"
#include "UAkTVOSInitializationSettings.generated.h"


// shipping size 0x120
UCLASS(Blueprintable, BlueprintType, Config=Game, DefaultConfig)
class AKAUDIO_API UAkTVOSInitializationSettings : public UObject, public IAkPlatformInitialisationSettingsBase
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, Config, Category="A2")
	FAkCommonInitializationSettingsWithSampleRate CommonSettings; // 0x0030
	UPROPERTY(EditAnywhere, Config, Category="A2")
	FAkAudioSession AudioSession; // 0x00A8
	UPROPERTY(EditAnywhere, Config, Category="A2")
	FAkCommunicationSettingsWithSystemInitialization CommunicationSettings; // 0x00B8
	UPROPERTY(EditAnywhere, Config, Category="A2")
	FAkTVOSAdvancedInitializationSettings AdvancedSettings; // 0x00D8

	// stand-in: skip the real class's native (non-property) export data
	virtual void Serialize(FArchive& Ar) override;
};
