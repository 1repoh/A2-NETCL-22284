// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AkAudioTypes.h"
#include "UAkAudioType.h"
#include "WwiseResourceLoaderTypes.h"
#include "UAkAudioDeviceShareSet.generated.h"


// shipping size 0x60
UCLASS(Blueprintable, BlueprintType)
class AKAUDIO_API UAkAudioDeviceShareSet : public UAkAudioType
{
	GENERATED_BODY()

public:
	UPROPERTY(VisibleAnywhere, Transient, Category="A2")
	FWwiseAudioDeviceShareSetCookedData AudioDeviceShareSetCookedData; // 0x0050

	// stand-in: skip the real class's native (non-property) export data
	virtual void Serialize(FArchive& Ar) override;
};
