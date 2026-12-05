// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AkAudioTypes.h"
#include "UAkPlatformInitialisationSettingsBase.h"
#include "UObject/NoExportTypes.h"
#include "UAkLinuxArm64InitializationSettings.generated.h"


// shipping size 0x108
UCLASS(Blueprintable, BlueprintType, Config=Game, DefaultConfig)
class AKAUDIO_API UAkLinuxArm64InitializationSettings : public UObject, public IAkPlatformInitialisationSettingsBase
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, Config, Category="A2")
	FAkCommonInitializationSettingsWithSampleRate CommonSettings; // 0x0030
	UPROPERTY(EditAnywhere, Config, Category="A2")
	FAkCommunicationSettingsWithSystemInitialization CommunicationSettings; // 0x00A8
	UPROPERTY(EditAnywhere, Config, Category="A2")
	FAkAdvancedInitializationSettingsWithMultiCoreRendering AdvancedSettings; // 0x00C8

	UFUNCTION()
	void MigrateMultiCoreRendering(bool NewValue); // thunk 0x145240a50

	// stand-in: skip the real class's native (non-property) export data
	virtual void Serialize(FArchive& Ar) override;
};
