// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "LuauTypes.h"
#include "UObject/NoExportTypes.h"
#include "ULuauNetwork.generated.h"

class UWorld;

// shipping size 0x28
UCLASS(Blueprintable, BlueprintType)
class LUAU_API ULuauNetwork : public UObject
{
	GENERATED_BODY()

public:

	UFUNCTION()
	static bool HasWorldAuthority(UWorld* World); // thunk 0x144625020
	UFUNCTION()
	static bool IsClient(UWorld* World); // thunk 0x1446250d0
	UFUNCTION()
	static bool IsDedicatedServer(UWorld* World); // thunk 0x144625180
	UFUNCTION()
	static bool IsListenServer(UWorld* World); // thunk 0x144625200
	UFUNCTION()
	static bool IsNetworkedWorld(UWorld* World); // thunk 0x1446252b0
	UFUNCTION()
	static bool IsServer(UWorld* World); // thunk 0x144625360
	UFUNCTION()
	static bool IsStandalone(UWorld* World); // thunk 0x144625410
};
