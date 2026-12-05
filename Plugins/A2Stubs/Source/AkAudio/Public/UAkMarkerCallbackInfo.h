// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AkAudioTypes.h"
#include "UAkEventCallbackInfo.h"
#include "UAkMarkerCallbackInfo.generated.h"


// shipping size 0x50
UCLASS(Blueprintable, BlueprintType)
class AKAUDIO_API UAkMarkerCallbackInfo : public UAkEventCallbackInfo
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	int32 Identifier = 0; // 0x0038
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	int32 Position = 0; // 0x003C
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FString Label; // 0x0040

	// stand-in: skip the real class's native (non-property) export data
	virtual void Serialize(FArchive& Ar) override;
};
