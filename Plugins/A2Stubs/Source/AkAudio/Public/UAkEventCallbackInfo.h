// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AkAudioTypes.h"
#include "UAkCallbackInfo.h"
#include "UAkEventCallbackInfo.generated.h"


// shipping size 0x38
UCLASS(Blueprintable, BlueprintType)
class AKAUDIO_API UAkEventCallbackInfo : public UAkCallbackInfo
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	int32 PlayingID = 0; // 0x0030
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	int32 EventID = 0; // 0x0034

	// stand-in: skip the real class's native (non-property) export data
	virtual void Serialize(FArchive& Ar) override;
};
