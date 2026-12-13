// @reconstructed
// NOTE: Done: Complete (inlined in thunk 0x144694b00), Event / EventNumber (-> USandboxStatsStore::RecordEvent 0x14468b500). Class complete.
#include "USandboxStatsLuauAPI.h"
#include "UClientProgression.h"
#include "USandboxStatsStore.h"
#include "Engine/World.h"

// native thunk 0x144694b00
void USandboxStatsLuauAPI::Complete(UWorld* World, int32 PlayerID, const FString& QuestID)
{
	UClientProgression* ClientProgression = World->GetSubsystem<UClientProgression>();
	FGuid QuestGuid;
	FGuid::Parse(QuestID, QuestGuid);
	if (ClientProgression->QuestEntries.Contains(QuestGuid))
	{
		// inlined UClientProgression::SetProgress (same RPC FName global 0x149c08a58): progress 0xFF = complete
		World->GetSubsystem<UClientProgression>()->SetProgress(QuestGuid, 255);
	}
}

// native thunk 0x144694d70
void USandboxStatsLuauAPI::Event(UWorld* World, int32 PlayerID, const FString& EventID)
{
	USandboxStatsStore* StatsStore = World->GetSubsystem<USandboxStatsStore>(); // 0x144684a20
	if (PlayerID == -1)
	{
		StatsStore->RecordEvent(EventID, 1); // 0x14468b500 (no null check in shipping)
	}
}

// native thunk 0x144694ef0
void USandboxStatsLuauAPI::EventNumber(UWorld* World, int32 PlayerID, const FString& EventID, int32 Number)
{
	USandboxStatsStore* StatsStore = World->GetSubsystem<USandboxStatsStore>(); // 0x144684a20
	if (PlayerID == -1)
	{
		StatsStore->RecordEvent(EventID, Number); // 0x14468b500
	}
}
