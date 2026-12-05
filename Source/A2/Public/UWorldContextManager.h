// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Subsystems/WorldSubsystem.h"
#include "UWorldContextManager.generated.h"

class UNetVarsManager;

// shipping size 0x38
UCLASS(Blueprintable, BlueprintType)
class A2_API UWorldContextManager : public UWorldSubsystem
{
	GENERATED_BODY()

public:
	UPROPERTY()
	TObjectPtr<UNetVarsManager> netVarsManager; // 0x0030
};
