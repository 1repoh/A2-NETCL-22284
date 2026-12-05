// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "UObject/Interface.h"
#include "UA2OwningConnectionInterface.generated.h"

class AVRPawn;


// shipping size 0x28
UINTERFACE(BlueprintType)
class A2_API UA2OwningConnectionInterface : public UInterface
{
	GENERATED_BODY()
};

class A2_API IA2OwningConnectionInterface
{
	GENERATED_BODY()

public:
	// Non-reflected interface virtuals (I-vtable +0x10 / +0x18 in shipping; slots 0/1 are the generated dtor and _getUObject).
	// Routed by AVRPlayerController::Client_/Server_OwningConnectionInteraction so that an actor or component can talk to
	// the server or the owning client through the player's own connection. Names are descriptive; the binary has no symbols.
	/** I-vtable +0x10: called on the owning client (from Client_OwningConnectionInteraction_Implementation) */
	virtual void OnClientOwningConnectionInteraction(AVRPawn* InstigatorPawn, uint8 Argument) {}
	/** I-vtable +0x18: called on the server (from Server_OwningConnectionInteraction_Implementation) */
	virtual void OnServerOwningConnectionInteraction(AVRPawn* InstigatorPawn, uint8 Argument) {}
};
