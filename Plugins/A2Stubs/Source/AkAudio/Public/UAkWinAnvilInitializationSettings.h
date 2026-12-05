// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AkAudioTypes.h"
#include "UAkWinGDKInitializationSettings.h"
#include "UAkWinAnvilInitializationSettings.generated.h"


// shipping size 0x110
UCLASS(Blueprintable, BlueprintType, Config=Game, DefaultConfig)
class AKAUDIO_API UAkWinAnvilInitializationSettings : public UAkWinGDKInitializationSettings
{
	GENERATED_BODY()

public:

	// stand-in: skip the real class's native (non-property) export data
	virtual void Serialize(FArchive& Ar) override;
};
