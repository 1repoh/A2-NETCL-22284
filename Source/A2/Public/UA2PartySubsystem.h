// @reconstructed
// NOTE: bin1b: added OnWorldBeginPlay (slot 91) and the +0x30 int.
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Subsystems/WorldSubsystem.h"
#include "UA2PartySubsystem.generated.h"


// shipping size 0x38
UCLASS(Blueprintable, BlueprintType)
class A2_API UA2PartySubsystem : public UWorldSubsystem
{
	GENERATED_BODY()

public:
	virtual void OnWorldBeginPlay(UWorld& InWorld) override; // slot 91, 0x1454380e0

	// Non-reflected (shipping +0x30): next party id, post-incremented by AVRPawn::Server_ApplyParty (0x145501f70); reset to 0 on listen servers
	int32 NextPartyId = 0;
};
