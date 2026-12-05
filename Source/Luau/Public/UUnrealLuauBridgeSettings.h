// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "Engine/DeveloperSettings.h"
#include "LuauTypes.h"
#include "UUnrealLuauBridgeSettings.generated.h"


// shipping size 0x48
UCLASS(Blueprintable, BlueprintType, Config=Game, DefaultConfig)
class LUAU_API UUnrealLuauBridgeSettings : public UDeveloperSettings
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, Config, Category="A2")
	TArray<FString> PathsToScanForBlueprints; // 0x0038
};
