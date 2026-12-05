// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AkAudioTypes.h"
#include "UObject/NoExportTypes.h"
#include "UAkMediaAsset.generated.h"

class UAkMediaAssetData;

// shipping size 0x78
UCLASS(Blueprintable, BlueprintType)
class AKAUDIO_API UAkMediaAsset : public UObject
{
	GENERATED_BODY()

public:
	UPROPERTY(VisibleAnywhere, Transient, Category="A2")
	TMap<FString, TObjectPtr<UAkMediaAssetData>> MediaAssetDataPerPlatform; // 0x0028

	// stand-in: skip the real class's native (non-property) export data
	virtual void Serialize(FArchive& Ar) override;
};
