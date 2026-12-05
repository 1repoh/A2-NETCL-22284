// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "AAxGameState.h"
#include "Components/ActorComponent.h"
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

	// Non-reflected members (shipping offsets), added for AA2ExclusionVolume.
	bool bFlagC0 = false;    // shipping +0xC0 (TODO: name; when set, overlap events are ignored and inclusion volumes always enter)
	bool bWorldReady = false; // shipping +0xC1 (overlap events are only handled once this is set)
	TArray<TObjectPtr<AA2ExclusionVolume>> ExclusionVolumes; // shipping +0xC8
	TArray<TObjectPtr<AA2ExclusionVolume>> InclusionVolumes; // shipping +0xD8
};
