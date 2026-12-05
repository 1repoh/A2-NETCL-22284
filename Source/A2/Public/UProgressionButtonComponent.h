// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "SandboxEngineTypes.h"
#include "ULuauBehavior.h"
#include "UProgressionButtonComponent.generated.h"

class UToggleableComponent;

// shipping size 0x470
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UProgressionButtonComponent : public ULuauBehavior
{
	GENERATED_BODY()

public:
	UPROPERTY()
	TArray<FProgressionQuestReference> TargetQuests; // 0x0450
	UPROPERTY()
	TArray<TObjectPtr<UToggleableComponent>> TogglableTests; // 0x0460

	UFUNCTION(BlueprintCallable, Category="A2")
	void OnPressed(); // thunk 0x145335350
};
