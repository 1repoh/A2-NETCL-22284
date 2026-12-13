// @reconstructed
// NOTE: Vtable: UNetObjectPrioritizer slot 89 RemoveConnection (0x14543c4e0) and slot 94 Prioritize (0x145438770) are overridden.
// NOTE: done: RemoveConnection (Super, then ConnectionIDToPlayerController.Remove), Prioritize 0x145438770 (Super 0x143ea4760, then
// NOTE:   PrioritizeGameModeSlots 0x1454387b0 and PrioritizeSpectator 0x145438cb0), GetPawnForConnectionID 0x145427660.
// NOTE: The InternalConstructor (0x1452e6d40) only default-initializes the TMap.
// NOTE: Log source A2\Source\A2\Private\Networking\A2IrisSpherePrioritizer.cpp (LogTemp).
#include "UA2IrisSpherePrioritizer.h"
#include "AA2GameModeBase.h"
#include "AModuleSlot.h"
#include "ASpectatorCameraManagerPawn.h"
#include "ATicketManager.h"
#include "AVRPawn.h"
#include "AVRPlayerController.h"
#include "A2ConfigSchema.h"
#include "UA2Config.h"
#include "Engine/NetConnection.h"
#include "Engine/World.h"

void UA2IrisSpherePrioritizer::RemoveConnection(uint32 ConnectionId)
{
	Super::RemoveConnection(ConnectionId);
	ConnectionIDToPlayerController.Remove(ConnectionId);
}

// 0x145438770
void UA2IrisSpherePrioritizer::Prioritize(FNetObjectPrioritizationParams& PrioritizationParams)
{
	Super::Prioritize(PrioritizationParams);
	PrioritizeStep1(PrioritizationParams);
	PrioritizeStep2(PrioritizationParams);
}

// 0x145427660: the AVRPawn of a connection (cached player controller -> OwnedVRPawnOnServer +0xA50); on a miss the world's player
// controllers are searched for the one whose net connection has ConnectionId and the controller is cached.
AVRPawn* UA2IrisSpherePrioritizer::GetPawnForConnectionID(uint32 ConnectionId)
{
	if (const TObjectPtr<AVRPlayerController>* Cached = ConnectionIDToPlayerController.Find(ConnectionId))
	{
		if (*Cached != nullptr && (*Cached)->OwnedVRPawnOnServer != nullptr)
		{
			return (*Cached)->OwnedVRPawnOnServer;
		}
	}
	if (GA2PrioritizationWorld == nullptr)
	{
		UE_LOG(LogTemp, Error, TEXT("A2IrisSpherePrioritizer::GetPawnForConnectionID: ServerWorld was null"));
		return nullptr;
	}
	for (FConstPlayerControllerIterator It = GA2PrioritizationWorld->GetPlayerControllerIterator(); It; ++It)
	{
		APlayerController* PlayerController = It->Get();
		if (PlayerController == nullptr)
		{
			continue;
		}
		// shipping: PlayerController vtable +0x540 (GetNetConnection), connection +0x1D54 (the Iris connection id) compared with ConnectionId
		UNetConnection* Connection = PlayerController->GetNetConnection();
		if (Connection == nullptr || Connection->GetConnectionId() != ConnectionId)
		{
			continue;
		}
		AVRPlayerController* VRPlayerController = Cast<AVRPlayerController>(PlayerController);
		if (VRPlayerController == nullptr)
		{
			return nullptr;
		}
		ConnectionIDToPlayerController.Add(ConnectionId, VRPlayerController); // 0x1431cf290
		UE_LOG(LogTemp, Display, TEXT("A2IrisSpherePrioritizer Successfully added connection ID: %i"), ConnectionId);
		return VRPlayerController->OwnedVRPawnOnServer;
	}
	return nullptr;
}

// 0x1454387b0: game-mode slot prioritization. Objects owned by players of the viewer's own game-mode slot get priority 1; while the viewer
// is in a slot with a ticket manager every other owned object is scaled by 0.2, otherwise (viewer within 50000 units of the nearest slot
// with a ticket manager) objects of players in that slot get 1 when the game there is small (sum of MaxTeamSizes <= 8, at least one
// verified ticket holder) and the rest are scaled by 0.75. Scaled priorities never drop below 0.02.
void UA2IrisSpherePrioritizer::PrioritizeStep1(FNetObjectPrioritizationParams& PrioritizationParams)
{
	if (GA2PrioritizationWorld == nullptr)
	{
		return;
	}
	AVRPawn* ViewerPawn = GetPawnForConnectionID(PrioritizationParams.ConnectionId);
	if (ViewerPawn == nullptr)
	{
		return;
	}

	AModuleSlot* NearestSlot = nullptr;
	double NearestDistSquared = 3.4e38;
	for (ATicketManager* TicketManager : ATicketManager::GetTicketManagers(GA2PrioritizationWorld)) // 0x144723380
	{
		if (TicketManager == nullptr || TicketManager->ModuleSlot == nullptr) // +0x328
		{
			continue;
		}
		const double DistSquared = FVector::DistSquared(TicketManager->ModuleSlot->GetActorLocation(), ViewerPawn->GetActorLocation());
		if (DistSquared < NearestDistSquared)
		{
			NearestDistSquared = DistSquared;
			NearestSlot = TicketManager->ModuleSlot;
		}
	}

	bool bNearSlot = false;
	bool bSmallGame = false;
	if (NearestSlot != nullptr && NearestSlot->TicketManager != nullptr && NearestDistSquared <= 2500000000.0) // +0x438
	{
		bNearSlot = true;
		const ATicketManager* SlotTicketManager = NearestSlot->TicketManager;
		int32 TotalMaxTeamSize = 0;
		for (int32 Size : SlotTicketManager->MaxTeamSizes) // +0x3F0
		{
			TotalMaxTeamSize += Size;
		}
		bSmallGame = TotalMaxTeamSize <= 8 && SlotTicketManager->VerifiedTicketHolders.Num() >= 1; // +0x388
	}

	AModuleSlot* ViewerSlot = ViewerPawn->GameModeSlot; // +0x1D18
	const bool bViewerInGame = ViewerSlot != nullptr && ViewerSlot->TicketManager != nullptr;
	if (!bViewerInGame && !bNearSlot)
	{
		return;
	}
	for (uint32 Index = 0; Index < PrioritizationParams.ObjectCount; ++Index)
	{
		const uint32 ObjectIndex = PrioritizationParams.ObjectIndices[Index];
		const FObjectLocationInfo& Info = static_cast<const FObjectLocationInfo&>(PrioritizationParams.PrioritizationInfos[ObjectIndex]);
		AVRPawn* OwnerPawn = GetPawnForConnectionID(GetOwningConnection(Info));
		if (OwnerPawn == nullptr || OwnerPawn == ViewerPawn)
		{
			continue;
		}
		float& Priority = PrioritizationParams.Priorities[ObjectIndex];
		if (bViewerInGame)
		{
			if (OwnerPawn->GameModeSlot != nullptr && OwnerPawn->GameModeSlot == ViewerSlot)
			{
				Priority = 1.0f;
			}
			else
			{
				Priority = FMath::Max(Priority * 0.2f, 0.02f);
			}
		}
		else
		{
			if (OwnerPawn->GameModeSlot != nullptr && OwnerPawn->GameModeSlot == NearestSlot && bSmallGame)
			{
				Priority = 1.0f;
			}
			else
			{
				Priority = FMath::Max(Priority * 0.75f, 0.02f);
			}
		}
	}
}

// 0x145438cb0: spectators (connections whose controller's pawn is an ASpectatorCameraManagerPawn) get priority 1 for every object, unless
// config spectator.disableNetworkPrioritization (0x149c55054, read through 0x1453703d0) is off.
void UA2IrisSpherePrioritizer::PrioritizeStep2(FNetObjectPrioritizationParams& PrioritizationParams)
{
	if (GA2PrioritizationWorld == nullptr || *UA2Config::GetConfigValuePtr(GA2PrioritizationWorld, A2ConfigKeys::disableNetworkPrioritization) == 0)
	{
		return;
	}
	const TObjectPtr<AVRPlayerController>* PlayerController = ConnectionIDToPlayerController.Find(PrioritizationParams.ConnectionId);
	if (PlayerController == nullptr)
	{
		return;
	}
	if (Cast<ASpectatorCameraManagerPawn>((*PlayerController)->GetPawn()) == nullptr) // +0x2D8
	{
		return;
	}
	for (uint32 Index = 0; Index < PrioritizationParams.ObjectCount; ++Index)
	{
		PrioritizationParams.Priorities[PrioritizationParams.ObjectIndices[Index]] = 1.0f;
	}
}
