// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "LuauTypes.h"
#include "UObject/NoExportTypes.h"
#include "USacrificialUClass.generated.h"

class ULuauScriptRunner;
class UTypeContainer;

// shipping size 0x50
UCLASS(Blueprintable, BlueprintType)
class LUAU_API USacrificialUClass : public UObject
{
	GENERATED_BODY()

public:
	UPROPERTY()
	TObjectPtr<UTypeContainer> TypeContainer; // 0x0030
	UPROPERTY(Instanced)
	TObjectPtr<ULuauScriptRunner> OwningScriptRunner; // 0x0038

	UFUNCTION()
	void Event(); // thunk 0x1432d5510
};
