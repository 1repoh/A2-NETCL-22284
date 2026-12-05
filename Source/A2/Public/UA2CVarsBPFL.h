// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "UA2CVarsBPFL.generated.h"

class UObject;

// shipping size 0x28
UCLASS(Blueprintable, BlueprintType)
class A2_API UA2CVarsBPFL : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:

	UFUNCTION(BlueprintPure, Category="A2")
	static float GetHUDScale(const UObject* Context); // thunk 0x1452e35e0
};
