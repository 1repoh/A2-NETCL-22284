// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AAkSpatialAudioVolume.h"
#include "AkAudioTypes.h"
#include "AAkReverbZone.generated.h"


// shipping size 0x2E8
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class AKAUDIO_API AAkReverbZone : public AAkSpatialAudioVolume
{
	GENERATED_BODY()

public:

	// stand-in: skip the real class's native (non-property) export data
	virtual void Serialize(FArchive& Ar) override;
};
