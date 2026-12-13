// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "UObject/NoExportTypes.h"
#include "UBallSimReplayManager.generated.h"


// shipping size 0xA0
UCLASS(Blueprintable, BlueprintType)
class A2_API UBallSimReplayManager : public UObject
{
	GENERATED_BODY()

public:
	UPROPERTY()
	FBallSimReplay Replay; // 0x0028

	/** shipping 0x14548fab0: the recorded frame for Frame (created empty when missing). */
	FBallSimReplayFrame& FindOrAddFrame(int32 Frame) { return Replay.Frames.FindOrAdd(Frame); }
	/** ABallSimManager::SimulateFrame (0x14547f7a0): stores the inputs simulated for Frame when the sim records a replay. */
	void RecordFrameInputs(int32 SimIndex, int32 Frame, const TArray<FBallSimPlayerInputs>& Inputs) { FindOrAddFrame(Frame).Inputs = Inputs; }
};
