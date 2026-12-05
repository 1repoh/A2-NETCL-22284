// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "SandboxEngineTypes.h"
#include "UObject/NoExportTypes.h"
#include "UEventNodeDelegateBinder.generated.h"

class UObject;

// shipping size 0x68
UCLASS(Blueprintable, BlueprintType)
class SANDBOXENGINE_API UEventNodeDelegateBinder : public UObject
{
	GENERATED_BODY()

public:
	UPROPERTY()
	TObjectPtr<UObject> Obj; // 0x0050

	UFUNCTION()
	void Event(); // thunk 0x1432d5510
};
