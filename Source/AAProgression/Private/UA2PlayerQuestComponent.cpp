// @reconstructed
// NOTE: Done: CacheAndSendQuestProgression (0x144692ec0, non-reflected helper; added members +0xC8/+0xD0/+0xF8). UFUNCTION bodies are still stubs.
#include "UA2PlayerQuestComponent.h"
#include "USandboxStatsStore.h"
#include "Engine/World.h"
#include "Net/UnrealNetwork.h"

void UA2PlayerQuestComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(UA2PlayerQuestComponent, QuestProgression);
	DOREPLIFETIME(UA2PlayerQuestComponent, IsInitialized);
}

// native thunk 0x144694880
void UA2PlayerQuestComponent::Client_SetQuests_Implementation(const FAAQuestBundle& FullTable, bool IsRemoving)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144695d00
void UA2PlayerQuestComponent::OnRep_QuestProgression() const
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144695d50
void UA2PlayerQuestComponent::Server_ClearProgress_Implementation(const FGuid& QuestID)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144695de0
void UA2PlayerQuestComponent::Server_SetProgress_Implementation(const FGuid& QuestID, const uint8 Progress)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144695ec0
void UA2PlayerQuestComponent::Server_SetQuestProgressionAndInitializeQuests_Implementation(const FA2QuestProgression& Progression)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144695f70
void UA2PlayerQuestComponent::Server_SetQuests_Implementation(const FAAQuestBundle& FullTable, bool IsRemoving)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x1446961f0
void UA2PlayerQuestComponent::Server_TurnInQuests_Implementation(const TArray<FGuid>& OptionalRewardQuests)
{
	// TODO: reconstruct from IDA
}


// 0x144692ec0
void UA2PlayerQuestComponent::CacheAndSendQuestProgression(const FA2QuestProgression& Progression)
{
	bHasCachedQuestProgression = true;
	CachedQuestProgression = Progression;
	Server_SetQuestProgressionAndInitializeQuests(Progression);
}

// 0x14468f600
void UA2PlayerQuestComponent::ResetQuests()
{
	if (GetWorld())
	{
		if (USandboxStatsStore* StatsStore = GetWorld()->GetSubsystem<USandboxStatsStore>()) // 0x144684a20
		{
			StatsStore->Events.Empty();
			StatsStore->Totals.Empty();
			StatsStore->SortedTotals.Empty();
			StatsStore->SaveStats(); // 0x14468fdd0
		}
		Server_SetQuestProgressionAndInitializeQuests(FA2QuestProgression()); // UHT caller 0x144690190
	}
}
