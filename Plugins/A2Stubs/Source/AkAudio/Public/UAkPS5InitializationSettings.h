// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AkAudioTypes.h"
#include "UAkPlatformInitialisationSettingsBase.h"
#include "UObject/NoExportTypes.h"
#include "UAkPS5InitializationSettings.generated.h"


// shipping size 0x110
UCLASS(Blueprintable, BlueprintType, Config=Game, DefaultConfig)
class AKAUDIO_API UAkPS5InitializationSettings : public UObject, public IAkPlatformInitialisationSettingsBase
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, Config, Category="A2")
	FAkCommonInitializationSettings CommonSettings; // 0x0030
	UPROPERTY(EditAnywhere, Config, Category="A2")
	FAkCommunicationSettingsWithSystemInitialization CommunicationSettings; // 0x00A0
	UPROPERTY(EditAnywhere, Config, Category="A2")
	FAkPS5AdvancedInitializationSettings AdvancedSettings; // 0x00C0

	// stand-in: skip the real class's native (non-property) export data
	virtual void Serialize(FArchive& Ar) override;
};
