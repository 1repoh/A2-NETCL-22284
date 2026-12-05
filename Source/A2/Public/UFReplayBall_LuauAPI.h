// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "UObject/NoExportTypes.h"
#include "UFReplayBall_LuauAPI.generated.h"


// shipping size 0x28
UCLASS(Blueprintable, BlueprintType)
class A2_API UFReplayBall_LuauAPI : public UObject
{
	GENERATED_BODY()

public:

	UFUNCTION()
	FString ToJson(FReplayBall& Ball); // thunk 0x14531f6b0
};
