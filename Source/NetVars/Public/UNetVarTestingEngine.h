// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "NetVarsTypes.h"
#include "UObject/NoExportTypes.h"
#include "UNetVarTestingEngine.generated.h"

class UNetVarSystem;

// shipping size 0x500
UCLASS(Blueprintable, BlueprintType)
class NETVARS_API UNetVarTestingEngine : public UObject
{
	GENERATED_BODY()

public:
	UPROPERTY()
	TObjectPtr<UNetVarSystem> serverSystem; // 0x0028
	UPROPERTY()
	TArray<TObjectPtr<UNetVarSystem>> clientSystems; // 0x0030
};
