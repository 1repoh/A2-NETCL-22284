// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AkAudioTypes.h"
#include "UObject/NoExportTypes.h"
#include "UAkAssetPlatformData.generated.h"

class UAkAssetData;

// shipping size 0x30
UCLASS(Blueprintable, BlueprintType)
class AKAUDIO_API UAkAssetPlatformData : public UObject
{
	GENERATED_BODY()

public:
	UPROPERTY(Transient)
	TObjectPtr<UAkAssetData> CurrentAssetData; // 0x0028

	// stand-in: skip the real class's native (non-property) export data
	virtual void Serialize(FArchive& Ar) override;
};
