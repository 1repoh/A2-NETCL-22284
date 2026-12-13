// @reconstructed
// NOTE: Real vtable 0x148492350 (decomp\virtuals entry is a sibling's). Overrides: Initialize 0x14542ea80, Deinitialize 0x145420e80.
// NOTE: Handlers: 0x145436d70 (arena slot events), 0x145436390 / 0x1454363d0 (NetVars system created / ready), config lambda 0x145422660
// NOTE:   (functor vtable 0x148568028), RefreshFilters 0x145449020.
#include "UA2NetFilteringSubsystem.h"
#include "UNetVarsManager.h"
#include "UNetVarSystem.h"
#include "A2NetVarUtils.h"
#include "A2ConfigSchema.h"
#include "UA2Config.h"
#include "AVRPawn.h"
#include "AVRPlayerController.h"
#include "AModuleSlot.h"
#include "Engine/GameInstance.h"
#include "Engine/NetConnection.h"
#include "Kismet/GameplayStatics.h"
#include "Subsystems/SubsystemCollection.h"
#if UE_WITH_IRIS
#include "Net/Iris/ReplicationSystem/ReplicationSystemUtil.h"
#include "Net/Iris/ReplicationSystem/ActorReplicationBridge.h"
#include "Iris/ReplicationSystem/ReplicationSystem.h"
#include "Iris/ReplicationSystem/Filtering/NetObjectFilter.h"
#endif

// The manager lookup 0x14470dc80 (global override 0x149C08590 first, else the game instance's subsystem).
static UNetVarsManager* A2NetFilteringGetNetVarsManager(const UGameInstanceSubsystem* Subsystem)
{
	return Subsystem->GetGameInstance()->GetSubsystem<UNetVarsManager>();
}

// slot 88, 0x14542ea80
void UA2NetFilteringSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Collection.InitializeDependency(UNetVarsManager::StaticClass());
	AVRPawn::OnAnyPlayerEnteredArena.AddUObject(this, &UA2NetFilteringSubsystem::HandleArenaSlotChanged); // 0x143900890 on 0x1495DFA50
	AVRPawn::OnAnyPlayerLeftArena.AddUObject(this, &UA2NetFilteringSubsystem::HandleArenaSlotChanged);    // 0x1495DFA68
	UNetVarsManager* Manager = A2NetFilteringGetNetVarsManager(this);
	if (Manager->netVarSystem) // +0x58
	{
		Manager->netVarSystem->Unknown48.AddUObject(this, &UA2NetFilteringSubsystem::HandleNetVarSystemReady); // system +0x48, 0x143ef03d0
	}
	else
	{
		Manager->OnNetVarSystemCreated.AddUObject(this, &UA2NetFilteringSubsystem::HandleNetVarSystemCreated); // manager +0x38
	}
}

// slot 89, 0x145420e80
void UA2NetFilteringSubsystem::Deinitialize()
{
	// 0x1454488c0: the NetVars registry forgets every subscription this subsystem holds (UnregisterAll 0x14467be90 on system +0x80).
	if (UWorld* World = GetWorld())
	{
		if (UNetVarsManager* Manager = UNetVarsManager::Get(World))
		{
			if (Manager->netVarSystem)
			{
				Manager->netVarSystem->SubscriptionRegistry->UnregisterAll(this);
			}
		}
	}
	AVRPawn::OnAnyPlayerEnteredArena.RemoveAll(this); // 0x1410f0be0
	AVRPawn::OnAnyPlayerLeftArena.RemoveAll(this);
}

// 0x145436d70
void UA2NetFilteringSubsystem::HandleArenaSlotChanged(AVRPawn* Pawn, const FString& SlotID)
{
	if (bNetFilteringEnabled)
	{
		RefreshFilters(); // tail jump 0x145449020
	}
}

// 0x145436390
void UA2NetFilteringSubsystem::HandleNetVarSystemCreated()
{
	A2NetFilteringGetNetVarsManager(this)->netVarSystem->Unknown48.AddUObject(this, &UA2NetFilteringSubsystem::HandleNetVarSystemReady);
}

// 0x1454363d0
void UA2NetFilteringSubsystem::HandleNetVarSystemReady()
{
	UNetVarSystem* System = A2NetFilteringGetNetVarsManager(this)->netVarSystem;
	TOptional<FNetVarRef> Config = System->GetRootRef().FindChild(FName(TEXT("config")), false); // 0x1446401d0; result unused
	bNetFilteringEnabled = *UA2Config::GetConfigValuePtr(this, A2ConfigKeys::enableNetFiltering) != 0; // 0x1453703d0, key 0x149C54FC8
	// 0x14540a3c0: config.networkingSettings.enableNetFiltering (FNames 0x149C545F0 / 0x149C54B88 / 0x149C54B90), bool value subscription;
	// the functor 0x145422660 stores the value and refilters. The returned handle is dropped.
	A2SubscribeConfigValue<FNetworkedBool, bool>(this, FName(TEXT("networkingSettings")), FName(TEXT("enableNetFiltering")), GNetVarTypeId_Bool,
		[this](const bool& bValue)
		{
			bNetFilteringEnabled = bValue; // +0x30
			RefreshFilters();             // 0x145449020
		});
}

// 0x145449020
void UA2NetFilteringSubsystem::RefreshFilters()
{
	TArray<AActor*> Controllers;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), AVRPlayerController::StaticClass(), Controllers); // 0x14391cc90
	for (int32 Index = 0; Index < Controllers.Num(); ++Index)
	{
		APlayerController* Controller = Cast<AVRPlayerController>(Controllers[Index]);
		if (!Controller || !Controller->GetNetConnection()) // vtable +0x540
		{
			continue;
		}
		AVRPawn* Pawn = Cast<AVRPawn>(Controller->GetPawn()); // +0x2D8
		if (!Pawn)
		{
			continue;
		}
		const uint32 ConnectionId = Controller->GetNetConnection()->GetConnectionId(); // +0x1D54
		TBitArray<> Connections(false, 256);
#if UE_WITH_IRIS
		UReplicationSystem* ReplicationSystem = UE::Net::FReplicationSystemUtil::GetReplicationSystem(Controller); // 0x143b87ca0
		UActorReplicationBridge* Bridge = UE::Net::FReplicationSystemUtil::GetActorReplicationBridge(Controller); // 0x143b86880
		if (!Bridge)
		{
			continue;
		}
		Bridge->GetReplicatedRefHandle(Controller); // 0x143e7dfc0 on the controller, result unused
#endif
		for (int32 Other = 0; Other < Controllers.Num(); ++Other)
		{
			if (Other == Index)
			{
				continue;
			}
			APlayerController* OtherController = Cast<AVRPlayerController>(Controllers[Other]);
			if (!OtherController || !OtherController->GetNetConnection())
			{
				continue;
			}
			const uint32 OtherConnectionId = OtherController->GetNetConnection()->GetConnectionId();
			if (OtherConnectionId == ConnectionId)
			{
				continue;
			}
			AVRPawn* OtherPawn = Cast<AVRPawn>(OtherController->GetPawn());
			if (!OtherPawn || !Pawn->GameModeSlot || !OtherPawn->GameModeSlot) // +0x1D18
			{
				continue;
			}
			if (!Pawn->GameModeSlot->SlotID.Equals(OtherPawn->GameModeSlot->SlotID, ESearchCase::IgnoreCase)) // +0x390
			{
				// Shipping inserts a set bit at the other connection's id (TBitArray::Insert, the array grows by one), as written here.
				Connections.Insert(true, (int32)OtherConnectionId);
			}
		}
#if UE_WITH_IRIS
		const UE::Net::FNetRefHandle PawnHandle = Bridge->GetReplicatedRefHandle(Pawn); // 0x143e7dfc0
		if (bNetFilteringEnabled) // +0x30
		{
			ReplicationSystem->SetConnectionFilter(PawnHandle, Connections, UE::Net::ENetFilterStatus::Disallow); // 0x143ead2a0
		}
		else
		{
			ReplicationSystem->SetConnectionFilter(PawnHandle, TBitArray<>(), UE::Net::ENetFilterStatus::Disallow);
		}
#endif
	}
}
