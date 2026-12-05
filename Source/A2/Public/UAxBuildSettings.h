// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Engine/DeveloperSettings.h"
#include "UAxBuildSettings.generated.h"


// shipping size 0x40
UCLASS(Blueprintable, BlueprintType, Config=Game, DefaultConfig)
class A2_API UAxBuildSettings : public UDeveloperSettings
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, Config, Category="A2")
	bool AllowDebug = false; // 0x0038
	UPROPERTY(EditAnywhere, Config, Category="A2")
	bool Retail = false; // 0x0039
};
