// @reconstructed (no own code: verified ctor 0x14540e090, vtable 0x148509780)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Subsystems/WorldSubsystem.h"
#include "UNetworkingGUI.generated.h"


// shipping size 0x40
UCLASS(Blueprintable, BlueprintType)
class A2_API UNetworkingGUI : public UWorldSubsystem
{
	GENERATED_BODY()

public:
	// ctor 0x14540e090 (default ctor: InternalConstructor 0x14532f370 does not forward the initializer)
	UNetworkingGUI();

	// Non-reflected. Named from its default value: no shipping reader was found (no code calls UNetworkingGUI::StaticClass 0x14532e250).
	FString ServerAddress; // shipping +0x30
};
