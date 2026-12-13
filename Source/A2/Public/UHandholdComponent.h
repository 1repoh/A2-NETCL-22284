// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "ULuauBehavior.h"
#include "UObject/NoExportTypes.h"
#include "UHandholdComponent.generated.h"

class UGrabbableComponent;

// shipping size 0x450
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UHandholdComponent : public ULuauBehavior
{
	GENERATED_BODY()

public:
	UHandholdComponent(); // ctor 0x145455a70

	UFUNCTION(BlueprintPure, Category="A2")
	UGrabbableComponent* GetGrabbableComponent() const; // thunk 0x14532c190
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetHandHoldColor(const FLinearColor& Color); // thunk 0x14532d040
};
