// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AkAudioTypes.h"
#include "UAkEventCallbackInfo.h"
#include "UAkDurationCallbackInfo.generated.h"


// shipping size 0x50
UCLASS(Blueprintable, BlueprintType)
class AKAUDIO_API UAkDurationCallbackInfo : public UAkEventCallbackInfo
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	float Duration = 0.f; // 0x0038
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	float EstimatedDuration = 0.f; // 0x003C
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	int32 AudioNodeID = 0; // 0x0040
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	int32 MediaID = 0; // 0x0044
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	bool bStreaming = false; // 0x0048

	// stand-in: skip the real class's native (non-property) export data
	virtual void Serialize(FArchive& Ar) override;
};
