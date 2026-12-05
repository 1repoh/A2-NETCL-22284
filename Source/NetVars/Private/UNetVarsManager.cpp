// NOTE(Theo): NOT COMPLETE (TODOs remain: CollectChanges/SendBatch/ApplyAdds etc.) - unmarked 14:2x; Do NOT regen.
// NOTE: IsNetVarSystemReady and InitNetVarSystem added (needed by AAxGameState). InitNetVarSystem: only object creation and the ready flag are done, the rest is TODO(ida).
// NOTE: gm helper #1: explicit layout (+0x50 / +0x58 / +0x60 / +0x78 PendingConnections, asserted in IsNetVarSystemReady); InitNetVarSystem
// NOTE:   creates the server endpoint (0x144668680) and hands PendingConnections to AddConnection; TickDataChannel creates the client
// NOTE:   endpoint and calls the endpoint's slot 1.
// NOTE: Get 0x144664960 done (bin0 helper #11; used by UA2FeatureFlagSubsystem). LoadJSONIntoRootObject: empty in shipping (thunk 0x14467ebf0 calls no impl; mc helper #29). TickDataChannel (0x144679c40, called by AAxGameState::Tick): control flow done, the data-channel bind and system tick are TODOs.
#include "UNetVarsManager.h"
#include "UNetVarSystem.h"
#include "NetVarEndpoint.h"
#include "Engine/World.h"
#include "Engine/GameInstance.h"
#include "Engine/LocalPlayer.h"
#include "Engine/NetConnection.h"
#include "GameFramework/PlayerController.h"

bool UNetVarsManager::bHasOverrideInstance = false;        // 0x149C08590
UNetVarsManager* UNetVarsManager::OverrideInstance = nullptr; // 0x149C08598

// 0x144664960
UNetVarsManager* UNetVarsManager::Get(const UWorld* World)
{
	if (bHasOverrideInstance)
	{
		return OverrideInstance;
	}
	return World->GetGameInstance()->GetSubsystem<UNetVarsManager>(); // World +0x1D8, no null checks; GetSubsystemInternal 0x143f82d80
}

// native thunk 0x14467ebf0 (mc helper #29, decomp ida_results\133359_26156_748f93.c:910): the thunk reads the three params, copies
// jsonFilePath by value and frees the copies; it calls no implementation, so the shipping body is empty (inlined).
void UNetVarsManager::LoadJSONIntoRootObject(const FString& jsonFilePath, bool& bOutSuccess, FString& outInfoMessage)
{
}


// 0x14466a430
bool UNetVarsManager::IsNetVarSystemReady() const
{
	// Layout asserts live in a member function because the padded members are private (gm helper #1).
#if !WITH_CASE_PRESERVING_NAME
	static_assert(STRUCT_OFFSET(UNetVarsManager, bServerInitialized) == 0x50 && STRUCT_OFFSET(UNetVarsManager, netVarSystem) == 0x58
		&& STRUCT_OFFSET(UNetVarsManager, bPendingDataChannelBind) == 0x60 && STRUCT_OFFSET(UNetVarsManager, PendingConnections) == 0x78
		&& sizeof(UNetVarsManager) == 0x98, "shipping UNetVarsManager layout (0x144655640, 0x144679c40, 0x1453f22f4; reflection size 0x98)");
#endif
	return netVarSystem->bIsReady;
}

// 0x144655640
void UNetVarsManager::InitNetVarSystem(UWorld* World, bool bAuthority)
{
	netVarSystem = NewObject<UNetVarSystem>(World); // 0x144643090

	// TODO(ida 0x144655668): looks World up in two static TMaps keyed by world pointer and resets the found entries' arrays (0x140fda4b0 / 0x1410da9b0).
	// TODO(ida 0x1446557a4): empties the array at +0x38 (0x140fda4b0, then 0x1410da9b0).
	// TODO(ida 0x1446557b6): allocates a 0x18-byte helper {this, netVarSystem, 0x1446375b0()} and stores it at +0x90.

	if (bAuthority)
	{
		bServerInitialized = true;
		netVarSystem->CreateEndpoint(true); // 0x1446557fb
		netVarSystem->bIsReady = true;
		// TODO(ida 0x144655804): verbosity-gated log, then 0x14466aa70 on netVarSystem (uses netVarSystem+0x88 ->+0x20).
		// TODO(ida 0x1446558bd): empties netVarSystem +0x48 / +0x60 (0x140fda4b0; declared as placeholder delegates in UNetVarSystem.h).
		if (PendingConnections.Num() != 0) // 0x1446558d7
		{
			for (FNetVarConnection* Connection : PendingConnections)
			{
				netVarSystem->ServerEndpoint->AddConnection(Connection); // 0x144652260
			}
			PendingConnections.Empty();
		}
		// TODO(ida 0x144655931): the rest of the authority path is not reconstructed.
	}
	else
	{
		// TODO(ida 0x1446559f6): client path. Via 0x14403b580(World) it reaches a game-instance-like object (+0x30, +0x520, +0x13c0, +0x3e80),
		// sets byte +0x60 = 0, calls netVarSystem 0x144668680(false) and then 0x1412d0300 with 0x14463a680().
	}
}

// 0x144679c40
void UNetVarsManager::TickDataChannel()
{
	if (bPendingDataChannelBind)
	{
		// No null checks on the local player / controller in shipping.
		ULocalPlayer* LocalPlayer = GetWorld()->GetGameInstance()->FindLocalPlayerFromControllerId(0); // World+0x1D8, 0x14391b460
		APlayerController* PlayerController = LocalPlayer->PlayerController;
		if (UNetConnection* Connection = PlayerController->NetConnection)
		{
			bPendingDataChannelBind = false;
			netVarSystem->CreateEndpoint(false); // 0x144679c9a (same call as InitNetVarSystem's client path)
			// TODO(ida 0x144679cb1): DataChannel = Cast<UNetVarDataChannel>(<pointer at (*(Connection + 0x13C0)) + 0x3E80>) (null if not one).
			// TODO(ida 0x144679d00): allocate a zeroed 0xA0-byte native link object L; 0x14463cb20(L+0x88, DataChannel, callback 0x144678060);
			//   0x14463ca90(DataChannel+0x80, L, callback 0x144670150); 0x144678ca0(netVarSystem <native +0x1A8>, L);
			//   then push a new 16-byte object {vtable 0x1476bf0c0, bool true} through 0x1446782d0(<netVarSystem+0x1A8>->+0x70, &Obj);
			//   finally the global dword 0x149c084d8 = 0. None of these types is reconstructed yet.
			(void)Connection;
		}
	}
	if (netVarSystem->Endpoint) // 0x144679df0
	{
		netVarSystem->Endpoint->UnknownVirtual1(); // vtable slot 1 (+0x08): the shared empty body 0x140f9a450 in both endpoints
	}
	if (netVarSystem->bIsReady)
	{
		// TODO(ida 0x144671fe0): per-frame update of the ready netVarSystem (tail call, not reconstructed).
	}
}
