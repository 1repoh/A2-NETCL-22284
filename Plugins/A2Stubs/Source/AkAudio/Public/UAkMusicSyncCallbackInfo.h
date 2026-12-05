// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AkAudioTypes.h"
#include "UAkCallbackInfo.h"
#include "UAkMusicSyncCallbackInfo.generated.h"


// shipping size 0x70
UCLASS(Blueprintable, BlueprintType)
class AKAUDIO_API UAkMusicSyncCallbackInfo : public UAkCallbackInfo
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	int32 PlayingID = 0; // 0x0030
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FAkSegmentInfo SegmentInfo; // 0x0034
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	EAkCallbackType MusicSyncType; // 0x0058
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FString UserCueName; // 0x0060

	// stand-in: skip the real class's native (non-property) export data
	virtual void Serialize(FArchive& Ar) override;
};
