// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AALevelEditor_MinimalTypes.h"
#include "UObject/Interface.h"
#include "ULevelEditorLocalPlayer.generated.h"


// shipping size 0x28
UINTERFACE(BlueprintType)
class AALEVELEDITOR_MINIMAL_API ULevelEditorLocalPlayer : public UInterface
{
	GENERATED_BODY()
};

// I-side: vptr only (sizeof 8: UA2LocalPlayer ILevelEditorLocalPlayer @+0x2D0, own members from +0x2D8).
// I-vtable (3 slots), from the only implementer UA2LocalPlayer (secondary vtable 0x148490f00): slot 0 dtor,
// slot 1 _getUObject (UHT), slot 2 below.
// Only caller: 0x1452d7250 (ALevelEditorPawn, secondary vtable 0x148465118 slot 17). It gets the local player
// (0x14403b580), Cast<ILevelEditorLocalPlayer> and calls +0x10 with three FVector2D. It copies each one to a stack
// temporary first, so the parameters are by value.
class AALEVELEDITOR_MINIMAL_API ILevelEditorLocalPlayer
{
	GENERATED_BODY()

public:
	// I-vtable slot 2 (+0x10). UA2LocalPlayer's override 0x1453623a0 stores the three vectors and enables its off-axis
	// projection; the name comes from that behaviour. No default body can be observed: the only implementer overrides
	// it, so it is declared pure.
	// NOTE: name inferred (from UA2LocalPlayer 0x1453623a0's behaviour; an I-side vtable has no symbol or string, and the only
	//   caller 0x1452d7250 is a native ALevelEditorPawn virtual, so no reflection name exists).
	virtual void SetOffAxisProjection(FVector2D InViewportSize, FVector2D InMin, FVector2D InMax) = 0;
};
