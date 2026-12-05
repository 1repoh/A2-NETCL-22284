// @reconstructed
// NOTE: Only the glyph registration helpers are done (RegisterGlyphMeshComponent 0x14468e1a0, UnregisterGlyphMeshComponent 0x144694210).
// NOTE: Non-reflected members added: GlyphMeshComponentsLock (+0x3F8, FCriticalSection). QuestEntries (+0x150) now comes from ISharedProgression.
// NOTE: SetPlayerQuestComponent (0x144690ff0) done. UFUNCTIONs done: ClearProgress, GetQuestInstance, IsQuestRunning, SetProgress, TurnInQuests, TurnInTargetQuests;
// NOTE:   partial: StopQuest (delegate broadcast TODO); done: ResetQuests (-> UA2PlayerQuestComponent::ResetQuests 0x14468f600), SetGlyphMeshComponentColors 0x144690bf0. Added RunningQuests (+0x3E0). GetQuestDataByID done (forwards to the shared ISharedProgression body).
#include "UClientProgression.h"
#include "Misc/ScopeLock.h"
#include "UA2PlayerQuestComponent.h"
#include "UA2GlyphMeshComponent.h"

// 0x14468e1a0
void UClientProgression::RegisterGlyphMeshComponent(const FGuid& QuestID, UA2GlyphMeshComponent* Glyph)
{
	FScopeLock Lock(&GlyphMeshComponentsLock);
	GlyphMeshComponents.Add(QuestID, Glyph);
}

// 0x144694210
void UClientProgression::UnregisterGlyphMeshComponent(const FGuid& QuestID)
{
	FScopeLock Lock(&GlyphMeshComponentsLock);
	GlyphMeshComponents.Remove(QuestID);
}

// native thunk 0x1446947b0
void UClientProgression::ClearProgress(const FGuid& QuestID)
{
	if (PlayerQuestComponent)
	{
		PlayerQuestComponent->Server_ClearProgress(QuestID);
	}
}

// native thunk 0x1446956c0
FAAPlayerQuestInstance UClientProgression::GetQuestInstance()
{
	return QuestInstance; // copy (0x144687070 = FAAPlayerQuestInstance copy-assign)
}

// native thunk 0x1446959b0
bool UClientProgression::IsQuestRunning(const FGuid& QuestID) const
{
	return RunningQuests.Contains(QuestID); // 0x143f34340 (folded TArray<FGuid>::Contains)
}

// native thunk 0x144695d20
void UClientProgression::ResetQuests() const
{
	if (PlayerQuestComponent)
	{
		PlayerQuestComponent->ResetQuests(); // 0x14468f600
	}
}

// native thunk 0x144696290
void UClientProgression::SetGlyphMeshComponentColors(const FGuid& MasterQuestID, const FA2GlyphColors& Colors)
{
	// No GlyphMeshComponentsLock here in shipping.
	if (TObjectPtr<UA2GlyphMeshComponent>* Found = GlyphMeshComponents.Find(MasterQuestID))
	{
		if (UA2GlyphMeshComponent* Glyph = *Found)
		{
			Glyph->SetColors(Colors); // inlined
		}
	}
	FAAQuestEntry QuestEntry;
	if (GetQuestDataByID(MasterQuestID, QuestEntry)) // ISharedProgression vtable +0x10
	{
		for (const FAAQuestRelationship& Child : QuestEntry.ChildQuests)
		{
			SetGlyphMeshComponentColors(Child.ID, Colors);
		}
	}
}

// native thunk 0x144696420
void UClientProgression::SetProgress(const FGuid& QuestID, const uint8 Progress)
{
	if (PlayerQuestComponent)
	{
		PlayerQuestComponent->Server_SetProgress(QuestID, Progress);
	}
}

// native thunk 0x144696bc0
void UClientProgression::StopQuest(const FGuid& QuestID, EQuestDelegateEndReason EndReason)
{
	// 0x144693ad0 (5 callers)
	if (!IsQuestRunning(QuestID))
	{
		return;
	}
	RunningQuests.Remove(QuestID);
	// TODO(ida 0x144693c4c): Listener = <native TMap<FGuid, 0x38-byte value> at shipping +0x1C0 (in the ISharedProgression subobject, +0x190)>.Find(QuestID);
	//   if found, the TMulticastDelegate<void(EQuestDelegateEndReason)> at value+0x20 is Broadcast(EndReason). Value type not modeled yet.
	(void)EndReason;
}

// native thunk 0x144697230
void UClientProgression::TurnInQuests() const
{
	if (PlayerQuestComponent)
	{
		// 0x144694120: Server_TurnInQuests(Set.Array()) on an empty set
		PlayerQuestComponent->Server_TurnInQuests(TSet<FGuid>().Array());
	}
}

// native thunk 0x144697290
void UClientProgression::TurnInTargetQuests(const TSet<FGuid>& TargetQuests) const
{
	if (PlayerQuestComponent)
	{
		// 0x144694120 with a copy of TargetQuests
		PlayerQuestComponent->Server_TurnInQuests(TargetQuests.Array());
	}
}

// native thunk 0x144695450
bool UClientProgression::GetQuestDataByID(const FGuid& QuestID, FAAQuestEntry& QuestEntry)
{
	// ISharedProgression vtable slot 2 = 0x14468ae70 (shared body)
	return ISharedProgression::GetQuestDataByID(QuestID, QuestEntry);
}


// 0x144690ff0
void UClientProgression::SetPlayerQuestComponent(UA2PlayerQuestComponent* NewPlayerQuestComponent)
{
	if (NewPlayerQuestComponent == PlayerQuestComponent)
	{
		return;
	}

	NewPlayerQuestComponent->bIsClientProgressionComponent = true;
	if (UA2PlayerQuestComponent* OldPlayerQuestComponent = PlayerQuestComponent)
	{
		OldPlayerQuestComponent->bIsClientProgressionComponent = false;
		if (OldPlayerQuestComponent->IsInitialized)
		{
			NewPlayerQuestComponent->CacheAndSendQuestProgression(OldPlayerQuestComponent->QuestProgression);
		}
		else if (OldPlayerQuestComponent->bHasCachedQuestProgression)
		{
			// shipping passes the TOptional's storage directly (no IsSet check)
			NewPlayerQuestComponent->CacheAndSendQuestProgression(OldPlayerQuestComponent->CachedQuestProgression.GetValue());
		}
	}
	PlayerQuestComponent = NewPlayerQuestComponent;
}
