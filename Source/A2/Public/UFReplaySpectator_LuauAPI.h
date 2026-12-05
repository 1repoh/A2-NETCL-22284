// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "UObject/NoExportTypes.h"
#include "UFReplaySpectator_LuauAPI.generated.h"


// shipping size 0x28
UCLASS(Blueprintable, BlueprintType)
class A2_API UFReplaySpectator_LuauAPI : public UObject
{
	GENERATED_BODY()

public:

	UFUNCTION()
	FString ToJson(FReplaySpectator& Spectator); // thunk 0x14531fa00
};
