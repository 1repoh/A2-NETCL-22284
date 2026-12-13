// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "UOfflineBallSimSubsystem.generated.h"

class ABallSimManager;
class AVRPawn;
class UPropMovementComponent;

// shipping size 0x58
UCLASS(Blueprintable, BlueprintType)
class A2_API UOfflineBallSimSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	UPROPERTY()
	TWeakObjectPtr<AVRPawn> LocalPlayer; // 0x0034
	UPROPERTY()
	TWeakObjectPtr<ABallSimManager> BallSimManager; // 0x003C
	UPROPERTY()
	TArray<TWeakObjectPtr<UPropMovementComponent>> Props; // 0x0048

	/** shipping +0x30 (ctor 0x14532f380): SimIndex of the local offline ball simulation (RefreshOfflineSimulation 0x14547ad70). */
	int32 OfflineSimIndex = -2;

	/** shipping 0x14547ad70: rebuilds the offline simulation from LocalPlayer and every prop that is not already in a networked sim. */
	void RefreshOfflineSimulation();
};
