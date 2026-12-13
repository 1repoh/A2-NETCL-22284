// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Components/ActorComponent.h"
#include "UServerSwitcherComponent.generated.h"


// shipping size 0xB0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UServerSwitcherComponent : public UActorComponent
{
	GENERATED_BODY()

public:

	UFUNCTION(Server, Reliable, WithValidation)
	void RequestServerTravel(const FString& map); // thunk 0x14533e400

	virtual void BeginPlay() override;                                       // slot 118, 0x145364360
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override; // slot 119, 0x14536ef10

	// Non-reflected (shipping +0xA8): the ALevelSwitcher::OnLevelSwitchRequested binding added by BeginPlay. Name INFERRED.
	FDelegateHandle LevelSwitchRequestedHandle;
};
