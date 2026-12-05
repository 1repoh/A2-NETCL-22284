// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "Engine/LatentActionManager.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "OculusUtilsTypes.h"
#include "UOculusUtilsLibrary.generated.h"

class UActorComponent;
class UObject;

// shipping size 0x28
UCLASS(Blueprintable, BlueprintType)
class OCULUSUTILS_API UOculusUtilsLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:

	UFUNCTION(BlueprintCallable, Category="A2")
	static bool GetOculusBuildInfo(FString& SourceControlChangelist, FString& BuildDateTimeString); // thunk 0x14575a4d0
	UFUNCTION(BlueprintCallable, Category="A2")
	static TArray<UActorComponent*> SortComponentsByName(const TArray<UActorComponent*>& Components); // thunk 0x14575a5f0
	UFUNCTION(BlueprintCallable, Category="A2")
	static void TickUntil(const UObject* WorldContextObject, ETickUntilInputPin InputPin, const FLatentActionInfo& LatentInfo); // thunk 0x14575a750
};
