// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "SandboxEngineTypes.h"
#include "UObject/NoExportTypes.h"
#include "UPerforceItem.generated.h"

class UPerforceIntegration;

// shipping size 0x58
UCLASS(Blueprintable, BlueprintType)
class SANDBOXENGINE_API UPerforceItem : public UObject
{
	GENERATED_BODY()

public:
	UPROPERTY()
	TObjectPtr<UPerforceIntegration> Integration; // 0x0028
	UPROPERTY()
	EPerforceStatus PerforceStatus; // 0x0030
	UPROPERTY()
	FString ItemLocation; // 0x0038
};
