// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AkAudioTypes.h"
#include "UObject/NoExportTypes.h"
#include "UAkCallbackInfo.generated.h"

class UAkComponent;

// shipping size 0x30
UCLASS(Blueprintable, BlueprintType)
class AKAUDIO_API UAkCallbackInfo : public UObject
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UAkComponent> AkComponent; // 0x0028

	// stand-in: skip the real class's native (non-property) export data
	virtual void Serialize(FArchive& Ar) override;
};
