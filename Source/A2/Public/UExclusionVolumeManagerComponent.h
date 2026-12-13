// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "AAxGameState.h"
#include "Components/ActorComponent.h"
#include "Engine/TimerHandle.h"
#include "UExclusionVolumeManagerComponent.generated.h"

class AA2ExclusionVolume;
class AAxGameState;
class ULevel;

// shipping size 0x160
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UExclusionVolumeManagerComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnWorldReady);
	UPROPERTY()
	FOnWorldReady OnWorldReady; // 0x00A8
	UPROPERTY()
	TObjectPtr<AAxGameState> GameStateRef; // 0x00B8
	UPROPERTY()
	TObjectPtr<ULevel> LastLevelProcessed; // 0x0100
	UPROPERTY()
	TArray<TObjectPtr<ULevel>> LevelAssetsLeftToExclude; // 0x0118
	UPROPERTY()
	TArray<TObjectPtr<ULevel>> LevelAssetsLeftToInclude; // 0x0128
	UPROPERTY()
	TArray<TObjectPtr<ULevel>> LevelAssetsOnExclusionList; // 0x0138
	UPROPERTY()
	TArray<TObjectPtr<ULevel>> LevelAssetsThatExistOnInclusionVolumes; // 0x0148
	UPROPERTY()
	bool bShouldBeIncludingLevels = false; // 0x0158

	UExclusionVolumeManagerComponent(); // 0x1453d7ff0

	virtual void BeginPlay() override; // slot 118, 0x1453de980
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override; // slot 119, 0x1453e85a0
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override; // slot 121, 0x1453fc5a0

	/** 0x1453e7db0 (name from its log line). false: every exclusion volume is exited, every inclusion volume entered, the vista
	 *  levels hidden, and bInclusionExclusionSystemDisabled set; true: bInclusionExclusionSystemDisabled cleared, volumes re-evaluated against the local pawn. Called by 0x1454c6750. */
	void EnableInclusionExclusionSystem(bool bEnable);
	/** 0x1453f1a40: shows (bInclude) / hides the static meshes of up to MaxActorsPerTick actors of Level, resumable. */
	void ProcessLevel(ULevel* Level, bool bInclude);
	/** 0x1453ee9b0: ProcessLevel over a copy of a level list until the per-tick budget is used up. */
	void ProcessLevelList(TArray<ULevel*> Levels, bool bInclude);
	/** 0x1453f5d80: ProcessLevel on every loaded TKB_/CLB_/PKR_Vista streaming level. */
	void ProcessVistaLevels(bool bInclude);
	/** 0x1453f5990: like ProcessVistaLevels but sorted by distance to Location, skipping the closest one. */
	void ProcessVistaLevelsExceptClosest(bool bInclude, FVector Location);

	// Non-reflected members (shipping offsets).
	// shipping +0xC0: "inclusion/exclusion system disabled" (set by EnableInclusionExclusionSystem(false), cleared by (true));
	// while set, volume overlap events are ignored and inclusion volumes always enter. (formerly bFlagC0).
	bool bInclusionExclusionSystemDisabled = false;
	bool bWorldReady = false; // shipping +0xC1 (overlap events are only handled once this is set)
	TArray<TObjectPtr<AA2ExclusionVolume>> ExclusionVolumes; // shipping +0xC8
	TArray<TObjectPtr<AA2ExclusionVolume>> InclusionVolumes; // shipping +0xD8
	uint16 UnknownE8 = 0;            // shipping +0xE8 (zeroed by the ctor, no reader found)
	int32 ReadyCheckFrameCounter = 0; // shipping +0xEC (the world-ready check runs every 360th tick)
	int32 MaxActorsPerTick = 50;      // shipping +0xF0 (ctor and BeginPlay store 50)
	int32 ActorsProcessedThisTick = 0; // shipping +0xF4
	uint16 LevelProcessCounter = 0;   // shipping +0xF8 (incremented per ProcessLevel call, never read)
	int32 CurrentActorIndex = 0;      // shipping +0xFC (resume index into LastLevelProcessed->Actors)
	bool bLastLevelIncluding = false; // shipping +0x108
	FTimerHandle UnknownTimerHandle;  // shipping +0x110 (cleared in EndPlay; no setter found)
};
