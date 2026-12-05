// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AkAudioTypes.h"
#include "UAkAudioInputComponent.h"
#include "UAkSubmixInputComponent.generated.h"

class USoundSubmix;

// shipping size 0x490
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class AKAUDIO_API UAkSubmixInputComponent : public UAkAudioInputComponent
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TObjectPtr<USoundSubmix> SubmixToRecord; // 0x0468

	// stand-in: skip the real class's native (non-property) export data
	virtual void Serialize(FArchive& Ar) override;
};
