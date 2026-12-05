// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AkAudioTypes.h"
#include "Components/Widget.h"
#include "UAkWwiseTreeSelector.generated.h"


// shipping size 0x1D8
UCLASS(Blueprintable, BlueprintType, DefaultConfig)
class AKAUDIO_API UAkWwiseTreeSelector : public UWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintAssignable)
	FOnItemSelectionChanged OnSelectionChanged; // 0x0178
	UPROPERTY(BlueprintAssignable)
	FOnItemDragDetected OnItemDragged; // 0x0188

	// stand-in: skip the real class's native (non-property) export data
	virtual void Serialize(FArchive& Ar) override;
};
