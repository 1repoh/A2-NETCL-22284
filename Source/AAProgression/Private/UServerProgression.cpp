// @reconstructed
// NOTE: Done: ShouldCreateSubsystem, GetPlayerQuestComponent (0x14468abf0), UpdateQuests (0x144694270), GetQuestDataByID (= ISharedProgression's, 0x14468ae70).
// NOTE: Initialize: the dependency, MasterQuestTag, then (mc #37) the shipping read of a local FAAQuestFullTable from an EMPTY byte array
// NOTE:   through an FMemoryReader (vtable 0x147357ea8) with SerializeTaggedProperties; the table is discarded, so no state changes.
// NOTE: Not done: the consumer of QuestComponentsToUpdate (+0x2B0). Original source: A2\Source\AAProgression\Private\Core\ServerProgression.cpp.
#include "UServerProgression.h"
#include "UA2PlayerQuestComponent.h"
#include "UNetEventsManager.h"
#include "Engine/World.h"
#include "GameFramework/Pawn.h"
#include "Subsystems/SubsystemCollection.h"
#include "Serialization/MemoryReader.h"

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
		UE_LOG(LogA2Progression, Error, TEXT("ServerProgression, UpdateQuests: Invalid component %s or quest data table."), *GetNameSafe(QuestComponent));
		return;
	}
	// 0x1446846c0: TSet add by hash (FWeakObjectPtr hash = index ^ serial). Repetition is not used in shipping.
	QuestComponentsToUpdate.Add(QuestComponent);
}

// native thunk 0x144695450 (ISharedProgression vtable slot 2 = 0x14468ae70, shared with UClientProgression)
bool UServerProgression::GetQuestDataByID(const FGuid& QuestID, FAAQuestEntry& QuestEntry)
{
	return ISharedProgression::GetQuestDataByID(QuestID, QuestEntry);
}
