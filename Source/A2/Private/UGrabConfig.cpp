// @reconstructed
// NOTE: complete. ctor 0x1453259b0 (forwards the incoming FObjectInitializer to UDataAsset). No game overrides (vtables.json was wrong for this class).
#include "UGrabConfig.h"

// 0x1453259b0
UGrabConfig::UGrabConfig(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	historyMaxTime = 0.1f;
	throwSpeedMultiplier = 1.f;
	maxLostTrackingEstimatedPoints = 2;
	linVelThrowMulti = 1.f;
	angVelIntoLinVelThrowMulti = 0.f;
	allowReleaseDampening = false;
}
