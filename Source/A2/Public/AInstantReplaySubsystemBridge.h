// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Actor.h"
#include "AInstantReplaySubsystemBridge.generated.h"


// shipping size 0x2A0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AInstantReplaySubsystemBridge : public AActor
{
	GENERATED_BODY()

public:
	AInstantReplaySubsystemBridge(); // ctor 0x145454630
	virtual void BeginPlay() override;                                       // slot 114, 0x14545b730
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override; // slot 115, 0x145461cc0

	// shipping +0x298 (plain member): set once BeginPlay subscribed the replay system to config.serverReplaySettings.
	bool bSubscribedReplaySettings = false;
};
