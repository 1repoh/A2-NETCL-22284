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
	UProgressionButtonComponent(); // ctor 0x145455be0
	UPROPERTY()
	TArray<FProgressionQuestReference> TargetQuests; // 0x0450
	UPROPERTY()
	TArray<TObjectPtr<UToggleableComponent>> TogglableTests; // 0x0460

	UFUNCTION(BlueprintCallable, Category="A2")
	void OnPressed(); // thunk 0x145335350

	virtual void LuauSlot203_BuildDefaults(FNetworkedObject* Defaults) override; // slot 203, 0x14546d7b0 (Super last); 196 = Super thunk
};
