// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "UObject/NoExportTypes.h"
#include "UFReplayTransform_LuauAPI.generated.h"


// shipping size 0x28
UCLASS(Blueprintable, BlueprintType)
class A2_API UFReplayTransform_LuauAPI : public UObject
{
	GENERATED_BODY()

public:

	UFUNCTION()
	FString ToJson(FReplayTransform& Transform); // thunk 0x14531fb00
};
