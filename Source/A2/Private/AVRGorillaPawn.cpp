// @reconstructed
// NOTE: Only SetControllerState (0x1454dba80) is reconstructed (added by the AVRPlayerController helper); no other function of this class is done yet.
#include "AVRGorillaPawn.h"

// 0x1454dba80
void AVRGorillaPawn::SetControllerState(FVRControllerState State, const FVector& HeadDelta)
{
	if (IsLocallyControlled())
	{
		ControllerState = State;
		ControllerHeadDelta = HeadDelta;
	}
}
