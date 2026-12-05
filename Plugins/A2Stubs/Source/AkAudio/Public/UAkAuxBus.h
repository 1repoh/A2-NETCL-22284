// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AkAudioTypes.h"
#include "UAkAudioType.h"
#include "WwiseResourceLoaderTypes.h"
#include "UAkAuxBus.generated.h"

class UAkAudioBank;

// shipping size 0xC8
UCLASS(Blueprintable, BlueprintType)
class AKAUDIO_API UAkAuxBus : public UAkAudioType
{
	GENERATED_BODY()

public:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Transient, Category="A2")
	float MaxAttenuationRadius = 0.f; // 0x0050
	UPROPERTY(EditAnywhere, Transient, Category="A2")
	FWwiseLocalizedAuxBusCookedData AuxBusCookedData; // 0x0058
	UPROPERTY()
	TObjectPtr<UAkAudioBank> RequiredBank; // 0x00B8

	// stand-in: skip the real class's native (non-property) export data
	virtual void Serialize(FArchive& Ar) override;
};
