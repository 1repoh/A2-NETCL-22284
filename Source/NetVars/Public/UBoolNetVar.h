// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "NetVarsTypes.h"
#include "UNetVar.h"
#include "UBoolNetVar.generated.h"


// shipping size 0x98
UCLASS(Blueprintable, BlueprintType)
class NETVARS_API UBoolNetVar : public UNetVar
{
	GENERATED_BODY()

public:
	DECLARE_DYNAMIC_DELEGATE_OneParam(FUpdateEvent, bool, Value);

	UFUNCTION(BlueprintPure, Category="A2")
	UBoolNetVar* Clone(); // thunk 0x14467e660
	UFUNCTION(BlueprintPure, Category="A2")
	bool GetValue(); // thunk 0x14467e7a0
	UFUNCTION(BlueprintPure, Category="A2")
	static UBoolNetVar* MakeBool(FName VariableName, bool Value); // thunk 0x14467ed70
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetValue(bool Value); // thunk 0x14467f560
	UFUNCTION(BlueprintCallable, Category="A2")
	void Subscribe(FUpdateEvent Event); // thunk 0x14467f8e0
};
