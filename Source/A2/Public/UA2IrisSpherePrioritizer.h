// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Iris/ReplicationSystem/Prioritization/SphereWithOwnerBoostNetObjectPrioritizer.h"
#include "UA2IrisSpherePrioritizer.generated.h"

class AVRPlayerController;

// shipping size 0xF0
UCLASS(Blueprintable, BlueprintType, Transient)
class A2_API UA2IrisSpherePrioritizer : public USphereWithOwnerBoostNetObjectPrioritizer
{
	GENERATED_BODY()

public:
	UPROPERTY()
	TMap<uint32, TObjectPtr<AVRPlayerController>> ConnectionIDToPlayerController; // 0x00A0

	virtual void RemoveConnection(uint32 ConnectionId) override;
	virtual void Prioritize(FNetObjectPrioritizationParams& PrioritizationParams) override;

private:
	void PrioritizeStep1(FNetObjectPrioritizationParams& PrioritizationParams); // shipping 0x1454387b0 (game-mode slot boost/scaling)
	void PrioritizeStep2(FNetObjectPrioritizationParams& PrioritizationParams); // shipping 0x145438cb0 (spectator boost)
	class AVRPawn* GetPawnForConnectionID(uint32 ConnectionId);                    // shipping 0x145427660
};
