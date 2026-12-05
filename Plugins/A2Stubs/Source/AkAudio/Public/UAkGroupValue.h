// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AkAudioTypes.h"
#include "UAkAudioType.h"
#include "WwiseResourceLoaderTypes.h"
#include "UAkGroupValue.generated.h"


// shipping size 0x70
UCLASS(Blueprintable, BlueprintType, Abstract)
class AKAUDIO_API UAkGroupValue : public UAkAudioType
{
	GENERATED_BODY()

public:
	UPROPERTY(VisibleAnywhere, Transient, Category="A2")
	FWwiseGroupValueCookedData GroupValueCookedData; // 0x0050
	UPROPERTY()
	uint32 GroupShortID = 0; // 0x0064

	// stand-in: skip the real class's native (non-property) export data
	virtual void Serialize(FArchive& Ar) override;
};
