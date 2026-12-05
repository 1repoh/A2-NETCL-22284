// @reconstructed
// NOTE: done: OnQuestProgressionUpdated (impl 0x145470c70).
// NOTE: left: ApplyQuestProgression (0x14545e970). It asserts bIsInitialized, then walks World+0x1D8 (sub_145450bc0) to bind
// NOTE: progression to world objects.
// NOTE: ctor 0x1452f3b50 zeroes three non-reflected fields at +0x30/+0x38/+0x40 (byte). They are not declared (no known reader).
// NOTE: done: Initialize (declares the UClientProgression/UServerProgression dependencies), OnWorldBeginPlay first pass (binding).
// NOTE: left (OnWorldBeginPlay): the quest-table load. It combines a content path (sub_1411131a0 + 2 strings, sub_141101310),
// NOTE: loads it to bytes (sub_1410e7c10), reads an int32 version from an FMemoryReader, then serializes FAAQuestFullTable
// NOTE: (struct vtable +744). It resolves each entry's FName against UA2DataAssetSubsystem::GetQuestAssets (logs a miss).
// NOTE: It then stores the asset map at ClientProgression+0x88, calls sub_14468de20(Client, Table) and sub_144691880(Server+0x30, Table).
// NOTE: These are non-reflected AAProgression members, so they need that module's owner.
#include "UA2ProgressionBinderSystem.h"
#include "UClientProgression.h"
#include "UServerProgression.h"
#include "Engine/World.h"

UA2ProgressionBinderSystem::UA2ProgressionBinderSystem()
{
}

void UA2ProgressionBinderSystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Collection.InitializeDependency(UClientProgression::StaticClass());
	Collection.InitializeDependency(UServerProgression::StaticClass());
}

void UA2ProgressionBinderSystem::OnWorldBeginPlay(UWorld& InWorld)
{
	// TODO(ida): quest-table load from the shipping "Quests.quests" data (see NOTE), handed to both progression subsystems.
	if (UClientProgression* Client = GetWorld()->GetSubsystem<UClientProgression>())
	{
		// TODO: Client+0x88 = quest asset map; sub_14468de20(Client, QuestTable)
		Client->OnQuestProgressionUpdated.AddDynamic(this, &UA2ProgressionBinderSystem::OnQuestProgressionUpdated);
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("UA2ProgressionBinderSystem: no UClientProgression")); // shipping uses a file-local category
	}
	if (UServerProgression* Server = GetWorld()->GetSubsystem<UServerProgression>())
	{
		// TODO: sub_144691880(Server+0x30, QuestTable)
	}
	else if (InWorld.GetNetMode() != NM_Client)
	{
		UE_LOG(LogTemp, Warning, TEXT("UA2ProgressionBinderSystem: no UServerProgression"));
	}
}

// native thunk 0x1452f69f0
void UA2ProgressionBinderSystem::OnQuestProgressionUpdated(const FAAPlayerQuestInstance& QuestProgression)
{
	if (QuestProgression.bIsInitialized)
	{
		ApplyQuestProgression(QuestProgression);
	}
}

void UA2ProgressionBinderSystem::ApplyQuestProgression(const FAAPlayerQuestInstance& QuestProgression)
{
	// TODO(ida 0x14545e970)
}
