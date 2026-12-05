// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AkAudioTypes.h"
#include "UAkAudioType.h"
#include "WwiseResourceLoaderTypes.h"
#include "UAkInitBank.generated.h"


// shipping size 0xA8
UCLASS(Blueprintable, BlueprintType)
class AKAUDIO_API UAkInitBank : public UAkAudioType
{
	GENERATED_BODY()

public:
	UPROPERTY(Transient)
	FWwiseInitBankCookedData InitBankCookedData; // 0x0050

	// stand-in: skip the real class's native (non-property) export data
	virtual void Serialize(FArchive& Ar) override;
};
