// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "UObject/NoExportTypes.h"
#include "UAxHeadlessClientController.generated.h"


// shipping size 0x170
UCLASS(Blueprintable, BlueprintType)
class A2_API UAxHeadlessClientController : public UObject
{
	GENERATED_BODY()

public:
	// Non-reflected native layout (shipping: UObject ends at +0x28).
	uint8 Pad28[0x58 - 0x28] = {};
	/** +0x58 (0x110 bytes): the scripted controller state. AVRPawn::SetControllerState 0x1454dbb40 copies it over the real input
	 *  through 0x14549ffa0 when the pawn has a headless controller. */
	FVRControllerState ControllerState;
};
