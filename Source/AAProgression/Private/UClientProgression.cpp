// @reconstructed
// NOTE: Done: ApplyQuestProgression 0x14468c8e0, SetCoreQuestBundle 0x14468de20, SetPersistedQuestProgression 0x144692cc0. Glyph registration helpers done (RegisterGlyphMeshComponent 0x14468e1a0, UnregisterGlyphMeshComponent 0x144694210).
// NOTE: Non-reflected members added: GlyphMeshComponentsLock (+0x3F8, FCriticalSection). QuestEntries (+0x150) now comes from ISharedProgression.
// NOTE: SetPlayerQuestComponent (0x144690ff0) done. UFUNCTIONs done: ClearProgress, GetQuestInstance, IsQuestRunning, SetProgress, TurnInQuests, TurnInTargetQuests;
// NOTE:   StopQuest 0x144693ad0 and StartQuest 0x144693840 (QuestDelegates broadcasts); done: ResetQuests (-> UA2PlayerQuestComponent::ResetQuests 0x14468f600), SetGlyphMeshComponentColors 0x144690bf0. Added RunningQuests (+0x3E0). GetQuestDataByID done (forwards to the shared ISharedProgression body).
#include "UClientProgression.h"
#include "Misc/ScopeLock.h"
#include "UA2PlayerQuestComponent.h"
#include "UA2GlyphMeshComponent.h"
#include "AAProgressionTypes.h"
#include "Engine/World.h"

// slot 87, 0x144693730: logs when the outer is not a world, then always returns the parent result (UWorldSubsystem 0x143f89350).
bool UClientProgression::ShouldCreateSubsystem(UObject* Outer) const
{
	if (Cast<UWorld>(Outer) == nullptr)
	{
		// log record 0x14802ed38 (LogA2Progression, Error)
		UE_LOG(LogA2Progression, Error, TEXT("UClientProgression::ShouldCreateSubsystem: GetWorld() failed, returning Super()."));
	}
	return Super::ShouldCreateSubsystem(Outer);
}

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
	if (FA2QuestDelegateSet* Delegates = QuestDelegates.Find(QuestID)) // +0x1C0 (0x140b248f0 FindId, pair stride 0x50)
	{
		Delegates->OnQuestEnded.Broadcast(EndReason); // value +0x20, inlined Broadcast
	}
}

// 0x144693840
void UClientProgression::StartQuest(const FGuid& QuestID)
{
	if (IsQuestRunning(QuestID))
	{
		return;
	}
	RunningQuests.Add(QuestID); // +0x3E0
	if (FA2QuestDelegateSet* Delegates = QuestDelegates.Find(QuestID)) // +0x1C0
	{
		Delegates->OnQuestStarted.Broadcast(); // value +0x00
	}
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

// 0x14468c8e0
void UClientProgression::ApplyQuestProgression(const FA2QuestProgression& Progression)
{
	QuestInstance.bIsInitialized = true; // +0x3D9

	for (const FA2QuestStorage& Quest : Progression.Quests)
	{
		if (FA2QuestStorage* Existing = QuestInstance.QuestProgression.Find(Quest.ID))
		{
			if (Existing->Progress == Quest.Progress && Existing->CompletedVersion == Quest.CompletedVersion)
			{
				continue;
			}
			*Existing = Quest;
		}
		else
		{
			QuestInstance.QuestProgression.Add(Quest.ID, Quest); // 0x144683220
		}
		if (QuestEntries.Contains(Quest.ID))
		{
			MarkQuestProgressDirty(QuestInstance, Quest.ID);
		}
	}

	TSet<FGuid> ReplicatedIDs;
	for (const FA2QuestStorage& Quest : Progression.Quests)
	{
		ReplicatedIDs.Add(Quest.ID);
	}
	for (auto It = QuestInstance.QuestProgression.CreateIterator(); It; ++It)
	{
		const FGuid QuestID = It.Key();
		if (ReplicatedIDs.Contains(QuestID))
		{
			continue;
		}
		if (QuestEntries.Contains(QuestID))
		{
			MarkQuestProgressDirty(QuestInstance, QuestID);
		}
		It.RemoveCurrent(); // 0x14468ec70
		QuestInstance.CompletedQuests.Remove(QuestID);
		QuestInstance.ActiveQuests.Remove(QuestID);
	}

	UpdateQuestInstance(QuestInstance, false, false, TSet<FGuid>());
	OnQuestProgressionUpdated.Broadcast(QuestInstance); // 0x1446888f0
}

// 0x14468de20
void UClientProgression::SetCoreQuestBundle(const FAAQuestBundle& Bundle)
{
	AddQuestBundle(Bundle, false);
	// 0x14468de4f..0x14468df9c: shipping then copies every entry of Entries and resolves its GlyphID against QuestAssets into the COPY,
	// which is destroyed right away (no effect; AddQuestBundle already set Runtime_Glyph on QuestEntries). Not reproduced.
	if (QuestInstance.bIsInitialized)
	{
		UpdateQuestInstance(QuestInstance, false, false, TSet<FGuid>());
		OnQuestProgressionUpdated.Broadcast(QuestInstance); // 0x1446888f0
	}
}

// 0x144692cc0
void UClientProgression::SetPersistedQuestProgression(const FA2QuestProgression& Progression)
{
	FA2QuestProgression Filtered;
	Filtered.LastUpdate = Progression.LastUpdate;
	Filtered.SavedQuestProgressionVersion = Progression.SavedQuestProgressionVersion;
	for (const FA2QuestStorage& Quest : Progression.Quests)
	{
		if ((Quest.Progress != 0 || Quest.CompletedVersion != 0 || Quest.CompletedTime.GetYear() > 1) && Quest.ID.IsValid())
		{
			Filtered.Quests.Add(Quest);
		}
	}
	if (PlayerQuestComponent) // +0x3F0
	{
		PlayerQuestComponent->CacheAndSendQuestProgression(Filtered); // inlined 0x144692ec0
	}
}
