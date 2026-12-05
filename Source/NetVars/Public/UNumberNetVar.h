// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "NetVarsTypes.h"
#include "UBoolNetVar.h"
#include "UNetVar.h"
#include "UNumberNetVar.generated.h"


// shipping size 0x98
UCLASS(Blueprintable, BlueprintType)
class NETVARS_API UNumberNetVar : public UNetVar
{
	GENERATED_BODY()

public:
	DECLARE_DYNAMIC_DELEGATE_OneParam(FUpdateEvent, float, Value);

	UFUNCTION(BlueprintPure, Category="A2")
	UNumberNetVar* Clone(); // thunk 0x14467e690
	UFUNCTION(BlueprintPure, Category="A2")
	float GetValue(); // thunk 0x14467e810
	UFUNCTION(BlueprintPure, Category="A2")
	static UNumberNetVar* MakeNumber(FName VariableName, float Value); // thunk 0x14467ef00
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetValue(float Value); // thunk 0x14467f610
	UFUNCTION(BlueprintCallable, Category="A2")
	void Subscribe(FUpdateEvent Event); // thunk 0x14467f9c0
};
