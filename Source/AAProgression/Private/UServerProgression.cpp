// @reconstructed
// NOTE: Done: ShouldCreateSubsystem, GetPlayerQuestComponent (0x14468abf0), UpdateQuests (0x144694270), GetQuestDataByID (= ISharedProgression's, 0x14468ae70).
// NOTE: Initialize is partial: the dependency and MasterQuestTag are done. Shipping then deserializes a local FAAQuestFullTable from an EMPTY
// NOTE:   byte array (archive vtable 0x147357ea8, UScriptStruct vt+0x2E8 SerializeTaggedProperties) and discards it, so it changes no state; left as a TODO.
// NOTE: Not done: the consumer of QuestComponentsToUpdate (+0x2B0). Original source: A2\Source\AAProgression\Private\Core\ServerProgression.cpp.
#include "UServerProgression.h"
#include "UA2PlayerQuestComponent.h"
#include "UNetEventsManager.h"
#include "Engine/World.h"
#include "GameFramework/Pawn.h"
#include "Subsystems/SubsystemCollection.h"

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
	// TODO(ida 0x14468bbcf): FAAQuestFullTable Table; read from an empty TArray<uint8> through an archive (vtable 0x147357ea8, ctor tail 0x141125660)
	//   wrapped in a structured archive (0x141128370), FAAQuestFullTable::StaticStruct()->SerializeTaggedProperties(Slot, &Table, StaticStruct, nullptr, nullptr);
	//   the table is then destroyed unused. No state change.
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
