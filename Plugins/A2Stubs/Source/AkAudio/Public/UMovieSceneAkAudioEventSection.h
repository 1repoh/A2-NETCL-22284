// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AkAudioTypes.h"
#include "MovieSceneSection.h"
#include "UMovieSceneAkAudioEventSection.generated.h"

class UAkAudioEvent;

// shipping size 0x170
UCLASS(Blueprintable, BlueprintType)
class AKAUDIO_API UMovieSceneAkAudioEventSection : public UMovieSceneSection
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, Category="A2")
	TObjectPtr<UAkAudioEvent> Event; // 0x0118
	UPROPERTY(EditAnywhere, Category="A2")
	bool RetriggerEvent = false; // 0x0120
	UPROPERTY(EditAnywhere, Category="A2")
	int32 ScrubTailLengthMs = 0; // 0x0124
	UPROPERTY(EditAnywhere, Category="A2")
	bool StopAtSectionEnd = false; // 0x0128
	UPROPERTY(EditAnywhere, Category="A2")
	FString EventName; // 0x0130
	UPROPERTY(VisibleAnywhere, Category="A2")
	float MaxSourceDuration = 0.f; // 0x0140
	UPROPERTY()
	FString MaxDurationSourceID; // 0x0148

	// stand-in: skip the real class's native (non-property) export data
	virtual void Serialize(FArchive& Ar) override;
};
