// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "UAkAudioInputComponent.h"
#include "UVoipInputComponent.generated.h"

class UAkAudioEvent;
class UAkRtpc;

// shipping size 0x4A0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UVoipInputComponent : public UAkAudioInputComponent
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkRtpc> VoipVolumeRTPC; // 0x0468
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> StopVoipEvent; // 0x0470
};
