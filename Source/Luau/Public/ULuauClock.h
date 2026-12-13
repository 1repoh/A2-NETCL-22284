// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "LuauTypes.h"
#include "UObject/NoExportTypes.h"
#include "ULuauClock.generated.h"

class UWorld;

// shipping size 0x28
UCLASS(Blueprintable, BlueprintType)
class LUAU_API ULuauClock : public UObject
{
	GENERATED_BODY()

public:

	UFUNCTION()
	static int32 CreateTimer(UWorld* World, float BetweenTime, const FLuaCallable& Callable); // thunk 0x144624d50
	UFUNCTION()
	static float GetTime(UWorld* World); // thunk 0x144624f90
	UFUNCTION()
	static float Timeout(UWorld* World, float seconds); // thunk 0x1446254c0

	// 0x144620890 (called by ULuauVM::Tick): counts the world's timers and timeouts down, fires the timers and resolves the timeouts.
	static void ProcessTimers(UWorld* World, float DeltaTime);
	// Drops every timer and timeout of World (ULuauVM::Deinitialize).
	static void ClearWorld(UWorld* World);
};
