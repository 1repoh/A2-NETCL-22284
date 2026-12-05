// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "WwiseFileHandlerTypes.h"
#include "WwiseObjectUtilsTypes.h"
#include "UWwiseExternalSourceStatics.generated.h"


// shipping size 0x28
UCLASS(Blueprintable, BlueprintType)
class WWISEFILEHANDLER_API UWwiseExternalSourceStatics : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:

	UFUNCTION(BlueprintCallable, Category="A2")
	static void SetExternalSourceMediaById(const FString& ExternalSourceName, const int32 MediaId); // thunk 0x145212180
	UFUNCTION(BlueprintCallable, Category="A2")
	static void SetExternalSourceMediaByName(const FString& ExternalSourceName, const FString& MediaName); // thunk 0x1452122b0
	UFUNCTION(BlueprintCallable, Category="A2")
	static void SetExternalSourceMediaWithIds(const FAkUniqueID& ExternalSourceCookie, const int32 MediaId); // thunk 0x145212420

	// stand-in: skip the real class's native (non-property) export data
	virtual void Serialize(FArchive& Ar) override;
};
