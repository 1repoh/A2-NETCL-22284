// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "NetVarsTypes.h"
#include "UBoolNetVar.h"
#include "UNetVar.h"
#include "UStringNetVar.generated.h"


// shipping size 0x98
UCLASS(Blueprintable, BlueprintType)
class NETVARS_API UStringNetVar : public UNetVar
{
	GENERATED_BODY()

public:
	DECLARE_DYNAMIC_DELEGATE_OneParam(FUpdateEvent, const FString&, Value);

	UFUNCTION(BlueprintPure, Category="A2")
	UStringNetVar* Clone(); // thunk 0x14467e6c0
	UFUNCTION(BlueprintPure, Category="A2")
	FString GetValue(); // thunk 0x14467e880
	UFUNCTION(BlueprintPure, Category="A2")
	static UStringNetVar* MakeString(FName VariableName, const FString& Value); // thunk 0x14467f090
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetValue(const FString& Value); // thunk 0x14467f6c0
	UFUNCTION(BlueprintCallable, Category="A2")
	void Subscribe(FUpdateEvent Event); // thunk 0x14467faa0
};
