// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "SandboxEngineTypes.h"
#include "UTeamChangeButton.generated.h"

class AActor;

// shipping size 0xA8
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class SANDBOXENGINE_API UTeamChangeButton : public UActorComponent
{
	GENERATED_BODY()

public:

	UFUNCTION(BlueprintCallable, Category="A2")
	void TeamChange(AActor* OtherActor, int32 teamIndex); // thunk 0x1446adab0
};
