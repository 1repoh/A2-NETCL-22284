// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AkAudioTypes.h"
#include "UAkComponent.h"
#include "UAkAudioInputComponent.generated.h"


// shipping size 0x470
UCLASS(Blueprintable, BlueprintType, Abstract, Config=Engine)
class AKAUDIO_API UAkAudioInputComponent : public UAkComponent
{
	GENERATED_BODY()

public:

	UFUNCTION(BlueprintCallable, BlueprintCosmetic, Category="A2")
	int32 PostAssociatedAudioInputEvent(); // thunk 0x145240d10

	// stand-in: skip the real class's native (non-property) export data
	virtual void Serialize(FArchive& Ar) override;
};
