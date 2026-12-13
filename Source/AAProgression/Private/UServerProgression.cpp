// @reconstructed
// NOTE: Done: ShouldCreateSubsystem, GetPlayerQuestComponent (0x14468abf0), UpdateQuests (0x144694270), GetQuestDataByID (= ISharedProgression's, 0x14468ae70).
// NOTE: Initialize: the dependency, MasterQuestTag, then (mc #37) the shipping read of a local FAAQuestFullTable from an EMPTY byte array
// NOTE:   through an FMemoryReader (vtable 0x147357ea8) with SerializeTaggedProperties; the table is discarded, so no state changes.
// NOTE: Done: the server quest engine on PlayerInstances (+0x2B0): InitializePlayerQuests 0x14468be60, ClearProgress 0x144688bd0, SetProgress 0x1446910d0,
// NOTE:   SetQuests 0x144692f30, TurnInQuests 0x144693ee0. Original source: A2\Source\AAProgression\Private\Core\ServerProgression.cpp.
#include "UServerProgression.h"
#include "UA2PlayerQuestComponent.h"
#include "UNetEventsManager.h"
#include "Engine/World.h"
#include "GameFramework/Pawn.h"
#include "Subsystems/SubsystemCollection.h"
#include "Serialization/MemoryReader.h"
#include "Net/Core/PushModel/PushModel.h"

// slot 87 0x1446937a0
bool UServerProgression::ShouldCreateSubsystem(UObject* Outer) const
{
	if (const UWorld* World = Cast<UWorld>(Outer))
	{
		return World->GetNetMode() != NM_Client && Super::ShouldCreateSubsystem(Outer);
	}
	UE_LOG(LogA2Progression, Error, TEXT("UServerProgression::ShouldCreateSubsystem: GetWorld() failed, returning Super()."));
	return Super::ShouldCreateSubsystem(Outer);
}

// slot 88 0x14468bae0
void UServerProgression::Initialize(FSubsystemCollectionBase& Collection)
{
	Collection.InitializeDependency<UNetEventsManager>();
	MasterQuestTag = FGameplayTag::RequestGameplayTag(FName(TEXT("Quest.Type.Master")), true);
	// 0x14468bb87..0x14468bcdd: locals Table (rsp+0x38, 0x20 bytes) and Bytes (rsp+0x58, empty, never filled in shipping).
	// FMemoryReader: FArchive ctor 0x141121be0, vtable 0x147357ea8 (its GetArchiveName literal L"FMemoryReader" sits at 0x147357e88),
	// SetIsLoading(true) 0x141125660, vt+0xF0 SetIsPersistent(false). The FArchive& SerializeTaggedProperties overload is the inline
	// FStructuredArchiveFromArchive(Ar).GetSlot() wrapper (0x141128370 / 0x14108c690 / dtor 0x1411284d0) around vt+0x2E8.
	FAAQuestFullTable Table;
	TArray<uint8> Bytes;
	FMemoryReader Reader(Bytes);
	FAAQuestFullTable::StaticStruct()->SerializeTaggedProperties(Reader, (uint8*)&Table, FAAQuestFullTable::StaticStruct(), nullptr);
}

// 0x14468abf0
UA2PlayerQuestComponent* UServerProgression::GetPlayerQuestComponent(APawn* Pawn)
{
	if (!Pawn)
	{
		UE_LOG(LogA2Progression, Error, TEXT("UServerProgression::GetPlayerQuestComponent can't get player quest component from an invalid pawn."));
		return nullptr;
	}

	UServerProgression* ServerProgression = Pawn->GetWorld()->GetSubsystem<UServerProgression>();
	if (!ServerProgression)
	{
		UE_LOG(LogA2Progression, Error, TEXT("UServerProgression::GetPlayerQuestComponent can't get the server progression system instance."));
		return nullptr;
	}

	if (const TObjectPtr<UA2PlayerQuestComponent>* Found = ServerProgression->PawnMapping.Find(Pawn))
	{
		if (*Found)
		{
			return *Found;
		}
	}
	UE_LOG(LogA2Progression, Error, TEXT("UServerProgression::GetPlayerQuestComponent can't find the pawn in the pawn mapping to return the player quest component."));
	return nullptr;
}

// 0x144694270
void UServerProgression::UpdateQuests(APawn* Pawn, EA2QuestRepetition Repetition)
{
	UA2PlayerQuestComponent* QuestComponent = GetPlayerQuestComponent(Pawn);
	if (!QuestComponent)
	{
		// log record 0x14802F718
		UE_LOG(LogA2Progression, Error, TEXT("ServerProgression, UpdateQuests: Invalid component %s or quest data table."), *GetNameSafe(QuestComponent));
		return;
	}
	// 0x1446846c0: PlayerInstances lookup whose result is discarded; Repetition is not read either. Nothing else happens in shipping.
	PlayerInstances.Find(QuestComponent);
}

// 0x14468be60
void UServerProgression::InitializePlayerQuests(UA2PlayerQuestComponent* Component, const FA2QuestProgression& Progression)
{
	Component->ProgressionTags.Reset(); // 0x143392ae0
	MARK_PROPERTY_DIRTY_FROM_NAME(UA2PlayerQuestComponent, QuestProgression, Component); // 0x141e33770, rep index 2
	Component->QuestProgression = Progression; // 0x144686fd0
	MARK_PROPERTY_DIRTY_FROM_NAME(UA2PlayerQuestComponent, IsInitialized, Component); // rep index 3
	Component->IsInitialized = true;

	const TWeakObjectPtr<UA2PlayerQuestComponent> Key(Component);
	PlayerInstances.Add(Key, FAAPlayerQuestInstance()); // 0x144683500 (replaces an existing instance)
	FAAPlayerQuestInstance& Instance = PlayerInstances.FindChecked(Key);
	Instance.bIsInitialized = true;
	for (const FA2QuestStorage& Quest : Component->QuestProgression.Quests)
	{
		Instance.QuestProgression.Add(Quest.ID, Quest); // 0x144683220
	}

	// delegate instance vtable 0x14802FAE0, Execute 0x14468a4d0 -> 0x144682f70
	Instance.OnGrantQuestRewards.BindLambda([this, Component](const FGuid& QuestID)
	{
		// shipping dereferences the entry without a null check (FindQuestEntry miss -> &nullptr->Rewards)
		if (const FAAQuestEntry* Entry = QuestEntries.Find(QuestID))
		{
			Component->ProgressionTags.AppendTags(Entry->Rewards); // 0x1453ea820
		}
	});
	// delegate instance vtable 0x14802FB48, Execute 0x14468a4f0 -> 0x1446877a0
	Instance.OnQuestProgressionChanged.BindLambda([this, Component]()
	{
		const FAAPlayerQuestInstance& Current = PlayerInstances.FindChecked(TWeakObjectPtr<UA2PlayerQuestComponent>(Component));
		FA2QuestProgression NewProgression;
		NewProgression.LastUpdate = Current.LastUpdate;
		NewProgression.SavedQuestProgressionVersion = 3;
		for (const TPair<FGuid, FA2QuestStorage>& Pair : Current.QuestProgression)
		{
			NewProgression.Quests.Add(Pair.Value);
		}
		MARK_PROPERTY_DIRTY_FROM_NAME(UA2PlayerQuestComponent, QuestProgression, Component);
		Component->QuestProgression = MoveTemp(NewProgression);
	});

	UpdateQuestInstance(PlayerInstances.FindChecked(Key), false, false, TSet<FGuid>());

	for (const TPair<FString, FAAQuestBundle>& Pair : QuestBundles) // +0x38 (interface +0x08)
	{
		Component->Client_SetQuests(Pair.Value, false); // 0x144689030
	}

	Component->ReplicateQuestProgression();
}

// 0x144688bd0
void UServerProgression::ClearProgress(APawn* Pawn, const FGuid& QuestID)
{
	UA2PlayerQuestComponent* Component = GetPlayerQuestComponent(Pawn);
	if (!Component)
	{
		// log record 0x14802F530 (shipping reuses the SetProgress text)
		UE_LOG(LogA2Progression, Error, TEXT("ServerProgression, SetProgress: Invalid component %s or quest data table."), *GetNameSafe(Component));
		return;
	}
	FAAPlayerQuestInstance* Instance = PlayerInstances.Find(Component);
	if (!Instance)
	{
		// log record 0x14802F550
		UE_LOG(LogA2Progression, Error, TEXT("ServerProgression, SetProgress: PlayerInstances does not contain Component."));
		return;
	}
	const FAAQuestEntry* Entry = FindQuestEntry(QuestID);
	if (!Entry)
	{
		// log record 0x14802F570
		UE_LOG(LogA2Progression, Error, TEXT("%s, %s could not find %s quest, cannot set progress."), *GetNameSafe(this), *GetNameSafe(Pawn), *QuestID.ToString());
		return;
	}
	MarkQuestProgressDirty(*Instance, QuestID);
	FA2QuestStorage* Storage = Instance->QuestProgression.Find(QuestID);
	if (!Storage)
	{
		FA2QuestStorage NewStorage;
		NewStorage.ID = QuestID;
		Storage = &Instance->QuestProgression.Add(QuestID, NewStorage); // 0x1446842f0
	}
	if (Entry->ChildQuests.Num() == 0)
	{
		Storage->Progress = 0;
	}
	Storage->CompletedVersion = 0;
	Storage->CompletedTime = FDateTime(0);
	UpdateQuestInstance(*Instance, true, false, TSet<FGuid>());
	Component->ReplicateQuestProgression(); // 0x14468c710
}

// 0x1446910d0
void UServerProgression::SetProgress(APawn* Pawn, const FGuid& QuestID, uint8 Progress)
{
	UA2PlayerQuestComponent* Component = GetPlayerQuestComponent(Pawn);
	if (!Component)
	{
		// log record 0x14802F2A8
		UE_LOG(LogA2Progression, Error, TEXT("ServerProgression, SetProgress: Invalid component %s or quest data table."), *GetNameSafe(Component));
		return;
	}
	FAAPlayerQuestInstance* Instance = PlayerInstances.Find(Component);
	if (!Instance)
	{
		// log record 0x14802F368
		UE_LOG(LogA2Progression, Error, TEXT("ServerProgression, SetProgress: PlayerInstances does not contain Component."));
		return;
	}
	if (!FindQuestEntry(QuestID))
	{
		// log record 0x14802F498
		UE_LOG(LogA2Progression, Error, TEXT("%s, %s could not find %s quest, cannot set progress."), *GetNameSafe(this), *GetNameSafe(Pawn), *QuestID.ToString());
		return;
	}
	MarkQuestProgressDirty(*Instance, QuestID);
	FA2QuestStorage* Storage = Instance->QuestProgression.Find(QuestID);
	if (!Storage)
	{
		FA2QuestStorage NewStorage;
		NewStorage.ID = QuestID;
		Storage = &Instance->QuestProgression.Add(QuestID, NewStorage); // 0x1446842f0
	}
	Storage->Progress = Progress;
	// log record 0x14802F428 (verbosity Display)
	UE_LOG(LogA2Progression, Display, TEXT("Quest %s progress was set to %d."), *QuestID.ToString(), (int32)Progress);
	UpdateQuestInstance(*Instance, true, false, TSet<FGuid>());
	Component->ReplicateQuestProgression(); // 0x14468c710
}

// 0x144692f30
void UServerProgression::SetQuests(APawn* Pawn, const FAAQuestBundle& Bundle, bool bIsRemoving)
{
	for (TPair<TWeakObjectPtr<UA2PlayerQuestComponent>, FAAPlayerQuestInstance>& Pair : PlayerInstances)
	{
		if (!Pair.Key.IsValid()) // 0x1413ec260
		{
			continue;
		}
		FAAPlayerQuestInstance& Instance = Pair.Value;
		for (const FGuid& Root : RootQuests)
		{
			MarkQuestProgressDirty(Instance, Root);
		}
		// inlined UpdateQuestInstance(Instance, true, false, {})
		UpdateQuestInstance(Instance, true, false, TSet<FGuid>());
		Pair.Key.Get()->Client_SetQuests(Bundle, bIsRemoving); // 0x144689030
	}
	AddQuestBundle(Bundle, bIsRemoving);
}

// 0x144693ee0
void UServerProgression::TurnInQuests(APawn* Pawn, const TSet<FGuid>& TargetQuests)
{
	UA2PlayerQuestComponent* Component = GetPlayerQuestComponent(Pawn);
	if (!Component)
	{
		// log record 0x14802F658
		UE_LOG(LogA2Progression, Error, TEXT("ServerProgression, TurnInQuests: Invalid component %s or quest data table."), *GetNameSafe(Component));
		return;
	}
	if (FAAPlayerQuestInstance* Instance = PlayerInstances.Find(Component))
	{
		Instance->CalculatedState.Reset();
		UpdateQuestInstance(*Instance, true, true, TargetQuests);
		Component->ReplicateQuestProgression(); // inlined 0x14468c710
	}
}

// native thunk 0x144695450 (ISharedProgression vtable slot 2 = 0x14468ae70, shared with UClientProgression)
bool UServerProgression::GetQuestDataByID(const FGuid& QuestID, FAAQuestEntry& QuestEntry)
{
	return ISharedProgression::GetQuestDataByID(QuestID, QuestEntry);
}
