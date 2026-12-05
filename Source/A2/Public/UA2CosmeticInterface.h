// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "UObject/Interface.h"
#include "UA2CosmeticInterface.generated.h"

class UA2CosmeticLoadout;

// shipping size 0x28
UINTERFACE(NotBlueprintable)
class A2_API UA2CosmeticInterface : public UInterface
{
	GENERATED_BODY()
};

class A2_API IA2CosmeticInterface
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category="A2")
	virtual UA2CosmeticLoadout* GetCosmeticLoadout(); // thunk 0x14484ce80
};
