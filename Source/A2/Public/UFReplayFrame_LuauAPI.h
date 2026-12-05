// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "LuauTypes.h"
#include "UObject/NoExportTypes.h"
#include "UFReplayFrame_LuauAPI.generated.h"


// shipping size 0x28
UCLASS(Blueprintable, BlueprintType)
class A2_API UFReplayFrame_LuauAPI : public UObject
{
	GENERATED_BODY()

public:

	UFUNCTION()
	FLuaRef GetLocalPlayer(FReplayFrame& Frame); // thunk 0x14531e420
	UFUNCTION()
	FLuaRef GetPlayerByID(FReplayFrame& Frame, int32 Index); // thunk 0x14531e7c0
	UFUNCTION()
	FLuaRef GetPlayerByName(FReplayFrame& Frame, const FString& Name); // thunk 0x14531e8e0
	UFUNCTION()
	FString ToJson(FReplayFrame& Frame); // thunk 0x14531f7d0
};
