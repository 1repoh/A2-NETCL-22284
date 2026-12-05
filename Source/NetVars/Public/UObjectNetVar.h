// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "NetVarsTypes.h"
#include "UNetVar.h"
#include "UObjectNetVar.generated.h"

class UNetVar;
class UNumberNetVar;

// shipping size 0x98
UCLASS(Blueprintable, BlueprintType)
class NETVARS_API UObjectNetVar : public UNetVar
{
	GENERATED_BODY()

public:

	UFUNCTION(BlueprintCallable, Category="A2")
	void AddVariable(UNetVar* Variable); // thunk 0x14467e590
	UFUNCTION(BlueprintPure, Category="A2")
	UNumberNetVar* GetSubNumber(FName Name); // thunk 0x14467e720
	UFUNCTION(BlueprintPure, Category="A2")
	UObjectNetVar* GetSubObject(FName Name); // thunk 0x14467e720
};
