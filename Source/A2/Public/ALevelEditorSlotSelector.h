// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Actor.h"
#include "ALevelEditorSlotSelector.generated.h"

class UActorComponent;

// shipping size 0x2A0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API ALevelEditorSlotSelector : public AActor
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UActorComponent> Selector; // 0x0298

	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override; // slot 115, 0x145421c90

	// shipping 0x14540b660
	ALevelEditorSlotSelector();
};
