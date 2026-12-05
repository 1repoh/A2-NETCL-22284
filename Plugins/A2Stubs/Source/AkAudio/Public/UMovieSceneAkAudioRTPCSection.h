// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AkAudioTypes.h"
#include "Channels/MovieSceneFloatChannel.h"
#include "Curves/RichCurve.h"
#include "MovieSceneSection.h"
#include "UMovieSceneAkAudioRTPCSection.generated.h"

class UAkRtpc;

// shipping size 0x2C8
UCLASS(Blueprintable, BlueprintType)
class AKAUDIO_API UMovieSceneAkAudioRTPCSection : public UMovieSceneSection
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, Category="A2")
	TObjectPtr<UAkRtpc> RTPC; // 0x00F0
	UPROPERTY(EditAnywhere, Category="A2")
	FString Name; // 0x00F8
	UPROPERTY()
	FRichCurve FloatCurve; // 0x0108
	UPROPERTY()
	FMovieSceneFloatChannelSerializationHelper FloatChannelSerializationHelper; // 0x0188
	UPROPERTY()
	FMovieSceneFloatChannel RTPCChannel; // 0x01B8

	// stand-in: skip the real class's native (non-property) export data
	virtual void Serialize(FArchive& Ar) override;
};
