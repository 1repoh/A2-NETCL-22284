// @reconstructed
// NOTE: Done: CacheAndSendQuestProgression (0x144692ec0, non-reflected helper; added members +0xC8/+0xD0/+0xF8), ResetQuests, ReplicateQuestProgression
// NOTE:   0x14468c710, all six RPC bodies and OnRep_QuestProgression (the quest engine is in USharedProgression/UServerProgression/UClientProgression).
#include "UA2PlayerQuestComponent.h"
#include "USandboxStatsStore.h"
#include "Engine/World.h"
#include "Net/UnrealNetwork.h"
#include "Net/Core/PushModel/PushModel.h"
#include "UClientProgression.h"
#include "UServerProgression.h"
#include "GameFramework/Pawn.h"

// slot 62, 0x14468ab90: only QuestProgression is registered (rep index 2, COND_OwnerOnly, push based). IsInitialized is CPF_Net
// (slot 84 0x1446945c0, the UHT-generated ValidateGeneratedRepEnums, names it) but shipping never registers it.
void UA2PlayerQuestComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps); // UActorComponent 0x14371a1f0
	FDoRepLifetimeParams Params;
	Params.Condition = COND_OwnerOnly;
	Params.bIsPushBased = true;
	DOREPLIFETIME_WITH_PARAMS_FAST(UA2PlayerQuestComponent, QuestProgression, Params);
}

// native thunk 0x144694880, impl 0x1446892b0
void UA2PlayerQuestComponent::Client_SetQuests_Implementation(const FAAQuestBundle& FullTable, bool IsRemoving)
{
	UWorld* World = GetWorld();
	UClientProgression* ClientProgression = World ? World->GetSubsystem<UClientProgression>() : nullptr; // 0x1446849a0
	if (!IsValid(ClientProgression))
	{
		// log record 0x14802E5C8
		UE_LOG(LogA2Progression, Error, TEXT("UA2PlayerQuestComponent::Client_SetQuests: failed to get client progression for %s."), *GetName());
		return;
	}
	ClientProgression->AddQuestBundle(FullTable, IsRemoving); // 0x144691880 on the interface subobject
	if (ClientProgression->QuestInstance.bIsInitialized) // +0x3D9
	{
		for (const FAAQuestEntry& Entry : FullTable.Table.Entries)
		{
			ClientProgression->MarkQuestProgressDirty(ClientProgression->QuestInstance, Entry.ID);
		}
		for (const FGuid& Root : ClientProgression->RootQuests)
		{
			ClientProgression->MarkQuestProgressDirty(ClientProgression->QuestInstance, Root);
		}
		ClientProgression->UpdateQuestInstance(ClientProgression->QuestInstance, true, false, TSet<FGuid>());
		ClientProgression->OnQuestProgressionUpdated.Broadcast(ClientProgression->QuestInstance); // 0x1446888f0
	}
}

// native thunk 0x144695d00, impl 0x14468d120
void UA2PlayerQuestComponent::OnRep_QuestProgression() const
{
	UWorld* World = GetWorld();
	if (!World || !bIsClientProgressionComponent) // +0xF8
	{
		return;
	}
	if (UClientProgression* ClientProgression = World->GetSubsystem<UClientProgression>()) // 0x1446849a0
	{
		ClientProgression->ApplyQuestProgression(QuestProgression); // 0x14468c8e0
	}
	else
	{
		// log record 0x14802E3F0
		UE_LOG(LogA2Progression, Error, TEXT("UA2PlayerQuestComponent::OnRep_QuestProgression: Could not get client progression."));
	}
}

// native thunk 0x144695d50, impl 0x144690060
void UA2PlayerQuestComponent::Server_ClearProgress_Implementation(const FGuid& QuestID)
{
	if (UWorld* World = GetWorld())
	{
		if (UServerProgression* Server = World->GetSubsystem<UServerProgression>()) // 0x144684aa0
		{
			Server->ClearProgress(Cast<APawn>(GetOwner()), QuestID); // 0x144688bd0
		}
	}
}

// native thunk 0x144695de0, impl 0x1446900f0
void UA2PlayerQuestComponent::Server_SetProgress_Implementation(const FGuid& QuestID, const uint8 Progress)
{
	if (UWorld* World = GetWorld())
	{
		if (UServerProgression* Server = World->GetSubsystem<UServerProgression>())
		{
			Server->SetProgress(Cast<APawn>(GetOwner()), QuestID, Progress); // 0x1446910d0
		}
	}
}

// native thunk 0x144695ec0, impl 0x144690260
void UA2PlayerQuestComponent::Server_SetQuestProgressionAndInitializeQuests_Implementation(const FA2QuestProgression& Progression)
{
	UWorld* World = GetWorld();
	if (!World)
	{
		return;
	}
	if (UServerProgression* Server = World->GetSubsystem<UServerProgression>())
	{
		Server->InitializePlayerQuests(this, Progression); // 0x14468be60
	}
	else
	{
		// log record 0x14802E510, verbosity Warning
		UE_LOG(LogA2Progression, Warning, TEXT("UA2PlayerQuestComponent::InitializeQuests failed to get server progression."));
	}
}

// native thunk 0x144695f70, impl 0x1446902f0
void UA2PlayerQuestComponent::Server_SetQuests_Implementation(const FAAQuestBundle& FullTable, bool IsRemoving)
{
	if (UWorld* World = GetWorld())
	{
		if (UServerProgression* Server = World->GetSubsystem<UServerProgression>())
		{
			Server->SetQuests(Cast<APawn>(GetOwner()), FullTable, IsRemoving); // 0x144692f30
		}
	}
}

// native thunk 0x1446961f0, impl 0x144690390
void UA2PlayerQuestComponent::Server_TurnInQuests_Implementation(const TArray<FGuid>& OptionalRewardQuests)
{
	UWorld* World = GetWorld();
	UServerProgression* Server = World ? World->GetSubsystem<UServerProgression>() : nullptr;
	if (!Server)
	{
		return;
	}
	TSet<FGuid> TargetQuests(OptionalRewardQuests); // 0x144690390..0x1446905c0 (inlined TSet build)
	Server->TurnInQuests(Cast<APawn>(GetOwner()) /* 0x144684950 */, TargetQuests); // 0x144693ee0
}

// 0x14468c710
void UA2PlayerQuestComponent::ReplicateQuestProgression()
{
	MARK_PROPERTY_DIRTY_FROM_NAME(UA2PlayerQuestComponent, QuestProgression, this); // 0x141e33770, rep index 2
	const ENetMode NetMode = GetNetMode(); // 0x1437ddc70
	if (NetMode == NM_Standalone || NetMode == NM_ListenServer)
	{
		OnRep_QuestProgression();
	}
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

// ctor 0x144684e70 (shipping; UActorComponent() first)
UA2PlayerQuestComponent::UA2PlayerQuestComponent()
{
	PrimaryComponentTick.bCanEverTick = false;          // byte +0x42 &= 0xF9
	PrimaryComponentTick.bStartWithTickEnabled = false;
	SetIsReplicatedByDefault(true);                     // 0x143728090(this, 1)
}
