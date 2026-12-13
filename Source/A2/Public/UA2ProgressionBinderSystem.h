// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "AAProgressionTypes.h"
#include "Subsystems/WorldSubsystem.h"
#include "UA2ProgressionBinderSystem.generated.h"


// shipping size 0x48
UCLASS(Blueprintable, BlueprintType)
class A2_API UA2ProgressionBinderSystem : public UWorldSubsystem
{
	GENERATED_BODY()

public:

	UFUNCTION()
	void OnQuestProgressionUpdated(const FAAPlayerQuestInstance& QuestProgression); // thunk 0x1452f69f0


protected:
	/** shipping 0x14545e970 ("ClientWritePersistentData" in its log records): saves the instance's progression as JSON under "player_quests". */
	void ApplyQuestProgression(const FAAPlayerQuestInstance& QuestProgression);


public:
	UA2ProgressionBinderSystem();
	virtual void Initialize(FSubsystemCollectionBase& Collection) override; // 0x1454694f0
	virtual void OnWorldBeginPlay(UWorld& InWorld) override;            // 0x145471fb0

	// ---- persistence (non-reflected; names from the log records) ----
	/** shipping 0x14545e8b0 ("ClientReadPersistentData"): one-shot load of "player_quests" through UA2PersistenceSubsystem.
	 *  Called by AVRPlayerController::HandleMothershipLoginFlowComplete. */
	void ClientReadPersistentData();
	/** shipping 0x14545e580: UA2PersistenceSubsystem::OnLoadSucceeded handler. */
	void OnClientReadPersistentDataLoaded(FString UserId, FString KeyName, FString JsonData);
	/** shipping 0x14545e7c0: UA2PersistenceSubsystem::OnLoadFailed handler. */
	void ClientPersistenceSubsystemOnLoadProgressionFailed(uint8 Code, const FString& KeyName);

	FDelegateHandle LoadSucceededHandle; // shipping +0x30 (zeroed by the ctor 0x1452f3b50)
	FDelegateHandle LoadFailedHandle;    // shipping +0x38
	bool bPersistentReadPending = false; // shipping +0x40
};
