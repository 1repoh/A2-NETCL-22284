// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AkAudioTypes.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "UAkItemBoolPropertiesConv.generated.h"


// shipping size 0x28
UCLASS(Blueprintable, BlueprintType)
class AKAUDIO_API UAkItemBoolPropertiesConv : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:

	UFUNCTION(BlueprintPure, Category="A2")
	static FString Conv_FAkBoolPropertyToControlToString(const FAkBoolPropertyToControl& INAkBoolPropertyToControl); // thunk 0x145250620
	UFUNCTION(BlueprintPure, Category="A2")
	static FText Conv_FAkBoolPropertyToControlToText(const FAkBoolPropertyToControl& INAkBoolPropertyToControl); // thunk 0x145250710

	// stand-in: skip the real class's native (non-property) export data
	virtual void Serialize(FArchive& Ar) override;
};
