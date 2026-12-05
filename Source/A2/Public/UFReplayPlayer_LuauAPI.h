// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "UObject/NoExportTypes.h"
#include "UFReplayPlayer_LuauAPI.generated.h"


// shipping size 0x28
UCLASS(Blueprintable, BlueprintType)
class A2_API UFReplayPlayer_LuauAPI : public UObject
{
	GENERATED_BODY()

public:

	UFUNCTION()
	FString ToJson(FReplayPlayer& Player); // thunk 0x14531f8d0
};
