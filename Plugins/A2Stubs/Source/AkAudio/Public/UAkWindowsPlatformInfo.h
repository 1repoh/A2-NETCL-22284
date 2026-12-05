// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AkAudioTypes.h"
#include "UAkWin64PlatformInfo.h"
#include "UAkWindowsPlatformInfo.generated.h"


// shipping size 0x70
UCLASS(Blueprintable, BlueprintType)
class AKAUDIO_API UAkWindowsPlatformInfo : public UAkWin64PlatformInfo
{
	GENERATED_BODY()

public:

	// stand-in: skip the real class's native (non-property) export data
	virtual void Serialize(FArchive& Ar) override;
};
