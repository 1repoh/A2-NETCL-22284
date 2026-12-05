// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "NetVarsTypes.h"
#include "UBoolNetVar.h"
#include "UNetVar.h"
#include "UObject/NoExportTypes.h"
#include "UVectorNetVar.generated.h"


// shipping size 0x98
UCLASS(Blueprintable, BlueprintType)
class NETVARS_API UVectorNetVar : public UNetVar
{
	GENERATED_BODY()

public:
	DECLARE_DYNAMIC_DELEGATE_OneParam(FUpdateEvent, const FVector&, Value);

	UFUNCTION(BlueprintPure, Category="A2")
	UVectorNetVar* Clone(); // thunk 0x14467e6f0
	UFUNCTION(BlueprintPure, Category="A2")
	FVector GetValue(); // thunk 0x14467e9b0
	UFUNCTION(BlueprintPure, Category="A2")
	static UVectorNetVar* MakeVector(FName VariableName, const FVector& Value); // thunk 0x14467f2b0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetValue(const FVector& Value); // thunk 0x14467f830
	UFUNCTION(BlueprintCallable, Category="A2")
	void Subscribe(FUpdateEvent Event); // thunk 0x14467fb80
};
