// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "SandboxEngineTypes.h"
#include "Subsystems/WorldSubsystem.h"
#include "UPerforceIntegration.generated.h"

class UPerforceItem;

// shipping size 0xE0
UCLASS(Blueprintable, BlueprintType)
class SANDBOXENGINE_API UPerforceIntegration : public UWorldSubsystem
{
	GENERATED_BODY()

public:
	UPROPERTY()
	TMap<FString, TObjectPtr<UPerforceItem>> PerforceItems; // 0x0040
};
