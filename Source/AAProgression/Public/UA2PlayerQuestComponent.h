// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AAProgressionTypes.h"
#include "Components/ActorComponent.h"
#include "GameplayTagContainer.h"
#include "UImGuiDebuggable.h"
#include "UObject/NoExportTypes.h"
#include "UA2PlayerQuestComponent.generated.h"


// shipping size 0x148
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class AAPROGRESSION_API UA2PlayerQuestComponent : public UActorComponent, public IImGuiDebuggable
{
	GENERATED_BODY()

public:
	UA2PlayerQuestComponent(); // ctor 0x144684e70
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Transient, Category="A2")
	FGameplayTagContainer ProgressionTags; // 0x0100
	UPROPERTY(VisibleInstanceOnly, ReplicatedUsing=OnRep_QuestProgression, Transient, Category="A2")
	FA2QuestProgression QuestProgression; // 0x0120
	UPROPERTY(Replicated)
	bool IsInitialized = false; // 0x0140

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	// 0x144692ec0: caches Progression (bHasCachedQuestProgression = true, CachedQuestProgression = Progression) and sends
	// Server_SetQuestProgressionAndInitializeQuests(Progression) (UHT caller 0x144690190). Called by UClientProgression::SetPlayerQuestComponent.
	void CacheAndSendQuestProgression(const FA2QuestProgression& Progression);

	// shipping +0xC8 (non-reflected): set by CacheAndSendQuestProgression.
	bool bHasCachedQuestProgression = false;
	// shipping +0xD0 (non-reflected): TOptional (value 0x20 bytes, is-set flag at +0xF0).
	TOptional<FA2QuestProgression> CachedQuestProgression;
	// shipping +0xF8 (non-reflected): true while this is UClientProgression::PlayerQuestComponent (see SetPlayerQuestComponent 0x144690ff0).
	bool bIsClientProgressionComponent = false;

	// 0x14468f600 (IDA name UClientProgression::ResetQuests; called through UClientProgression::ResetQuests): clears the world's
	// USandboxStatsStore and saves it, then sends an empty progression to the server.
	void ResetQuests();

	// 0x14468c710: marks QuestProgression dirty (push model) and, on a standalone or listen server, runs OnRep_QuestProgression locally.
	void ReplicateQuestProgression();

	UFUNCTION(Client, Reliable)
	void Client_SetQuests(const FAAQuestBundle& FullTable, bool IsRemoving); // thunk 0x144694880
	UFUNCTION()
	void OnRep_QuestProgression() const; // thunk 0x144695d00
	UFUNCTION(Server, Reliable)
	void Server_SetQuests(const FAAQuestBundle& FullTable, bool IsRemoving); // thunk 0x144695f70
	UFUNCTION(Server, Reliable)
	void Server_SetProgress(const FGuid& QuestID, const uint8 Progress); // thunk 0x144695de0
	UFUNCTION(Server, Reliable)
	void Server_ClearProgress(const FGuid& QuestID); // thunk 0x144695d50
	UFUNCTION(Server, Reliable)
	void Server_SetQuestProgressionAndInitializeQuests(const FA2QuestProgression& Progression); // thunk 0x144695ec0
	UFUNCTION(Server, Reliable)
	void Server_TurnInQuests(const TArray<FGuid>& OptionalRewardQuests); // thunk 0x1446961f0
};
