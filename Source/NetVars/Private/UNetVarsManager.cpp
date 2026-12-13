// @reconstructed
// NOTE: Done: Get 0x144664960, IsNetVarSystemReady 0x14466a430, LoadJSONIntoRootObject (empty in shipping: thunk 0x14467ebf0 calls no impl),
// NOTE:   InitNetVarSystem 0x144655640 (per-world listeners 0x14957CD70, debug link +0x90, server: endpoint, config.json load 0x14466aa70,
// NOTE:   pending connections, the two config subscriptions; client: data-channel bind), TickDataChannel 0x144679c40 (bind retry, endpoint
// NOTE:   slot 1, FlushValueUpdates 0x144671fe0). The debug inspector of the +0x90 link is not built (see the NOTE in InitNetVarSystem).
#include "UNetVarsManager.h"
#include "UNetVarSystem.h"
#include "NetVarEndpoint.h"
#include "NetVarSubscriptionRegistry.h"
#include "UNetVarDataChannel.h"
#include "Engine/World.h"
#include "Engine/GameInstance.h"
#include "Engine/LocalPlayer.h"
#include "Engine/NetConnection.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/GameStateBase.h"
#include "GameFramework/GameModeBase.h"
#include "GameFramework/GameSession.h"
#include "GameFramework/PlayerState.h"
#include "TimerManager.h"
#include "Misc/Paths.h"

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

// 0x14957CD70: per-world one-shot listeners for the system's creation (see UNetVarsManager.h).
TMap<UWorld*, TMulticastDelegate<void()>> GNetVarsSystemCreatedByWorld;

// The value-subscription lambda of the "config.manualResetTrigger" binding (0x1446637e0 -> 0x14464fde0, captures the manager). The changed
// value itself is not read.
static void NetVarsManagerOnManualResetTrigger(UNetVarsManager* Manager)
{
	UWorld* World = Manager->GetWorld(); // vtable +0x188, called again for each use in shipping
	if (World->TimeSeconds >= 30.0)      // World +0x6C0 (double)
	{
		AGameStateBase* GameState = World->GetGameState(); // World +0x160
		for (int32 Index = 0; Index < GameState->PlayerArray.Num(); ++Index) // +0x2B0 / +0x2B8
		{
			APlayerState* PlayerState = GameState->PlayerArray[Index];
			// PlayerState +0x148 (Owner) through the inlined IsA(APlayerController) class-depth test; null when not a controller.
			APlayerController* PlayerController = PlayerState ? Cast<APlayerController>(PlayerState->GetOwner()) : nullptr;
			// World +0x158 (AuthorityGameMode) -> +0x2F0 (GameSession) -> vtable +0x798 = KickPlayer(Controller, FText 0x1410501e0).
			World->GetAuthGameMode()->GameSession->KickPlayer(PlayerController, FText::FromString(FString(TEXT("Server is restarting"))));
		}
		// World->GetTimerManager() 0x14403cd20, SetTimer 0x143fcc4a0 (Rate 5.0, bLoop false, FirstDelay -1.0) with the TFunction 0x144656960:
		// FPlatformMisc::RequestExit(false, nullptr) 0x140fed8b0.
		FTimerHandle Handle;
		World->GetTimerManager().SetTimer(Handle, []()
		{
			FPlatformMisc::RequestExit(false);
		}, 5.0f, false, -1.0f);
	}
}

// 0x1446447b0 / 0x144644a20 (two instantiations of one header template: bool / string): the value subscription of Listener to
// root."config".Key of the manager's system. The "config" object is created under the root ref when missing (0x1446401d0 miss -> 0x144643880
// + AddChild 0x14463ba30), the leaf through the typed find-or-add (0x144640660 / 0x144640870); then a heap value subscription
// (0x1446486a0) wrapping Callback is registered with Listener (registry 0x144652bb0). The returned handle is dropped by the caller.
template<typename TNode, typename TValue>
static FNetVarSubscriptionHandle NetVarsManagerSubscribeConfig(UNetVarsManager* Listener, FName Key, uint8 ValueTypeId, TFunction<void(const TValue&)> Callback)
{
	UNetVarSystem* System = UNetVarsManager::Get(Listener->GetWorld())->netVarSystem; // GetWorld vtable +0x188, Get 0x144664960, +0x58
	const FNetVarRef& Root = System->RootRef;                                            // +0x150
	FNetVarRef Config = FNetVarRef::FindOrAddObject(Root, FName(TEXT("config")));
	FNetVarRef Leaf = FNetVarRef::FindOrAddLeaf<TNode>(Config, Key);
	return System->SubscriptionManager->template SubscribeValue<TNode, TValue>(Leaf, Listener, ValueTypeId, MoveTemp(Callback)); // +0x30
}

// 0x144655640 (decomp: scratch of this pass; 0x6A4 bytes)
void UNetVarsManager::InitNetVarSystem(UWorld* World, bool bAuthority)
{
	netVarSystem = NewObject<UNetVarSystem>(World); // 0x144643090

	// 0x144655668: the one-shot listeners queued for this world (static map 0x14957CD70, PointerHash key) are broadcast (0x140fda4b0) and
	// cleared (0x1410da9b0); the map entry itself stays.
	if (TMulticastDelegate<void()>* WorldListeners = GNetVarsSystemCreatedByWorld.Find(World))
	{
		WorldListeners->Broadcast();
		WorldListeners->Clear();
	}
	OnNetVarSystemCreated.Broadcast(); // 0x1446557a4 (0x140fda4b0)
	OnNetVarSystemCreated.Clear();     // 0x1410da9b0

	// 0x1446557b6: the 0x18-byte debug link {this, netVarSystem, 0x1446375b0()} at +0x90.
	DebugLink = new FNetVarsManagerDebugLink{ this, netVarSystem, nullptr };
	// NOTE: shipping's third member comes from 0x1446375b0: it allocates the NetVars debug inspector (Malloc 0x2D8, ctor 0x1446371e0: sixteen
	// TSets/TMaps, a 0x170-byte child 0x144637780, a "Blueprints.json" panel 0x14801CB38) and stores it in the global 0x149C080B8. That
	// inspector draws through the per-type ImGui editor tables 0x14957D620 / 0x14957D630 ("%.3f" InputFloat etc.) and has no other reader in
	// the NetVars runtime; the NetVars module has no ImGui dependency, so it is left null here.

	if (bAuthority)
	{
		bServerInitialized = true;           // +0x50
		netVarSystem->CreateEndpoint(true);  // 0x144668680 (0x1446557fb)
		netVarSystem->bIsReady = true;       // +0x41
		bServerInitialized = true;           // stored again (0x144655808)

		// Function-local statics (thread-safe init): the info message 0x149C086E8 = "" and the path 0x149C08700 =
		// FPaths::ProjectContentDir() (0x1411131a0) + "NetVars/config.json" (operator+ 0x140fc2a60). The success flag is the global 0x14957D640.
		static FString InfoMessage(TEXT(""));
		static FString ConfigPath = FPaths::ProjectContentDir() + FString(TEXT("NetVars/config.json"));
		static bool bLoadSucceeded = false;
		netVarSystem->LoadJsonFileIntoRoot(ConfigPath, bLoadSucceeded, InfoMessage); // 0x14466aa70 (path copied by value)

		netVarSystem->bIsReady = true;       // 0x1446558b9
		netVarSystem->Unknown48.Broadcast(); // 0x1446558bd (0x140fda4b0; not cleared)
		netVarSystem->Unknown60.Broadcast(); // the deferred UFunction calls (e.g. USandboxEngine BeginPlay)
		if (PendingConnections.Num() != 0)   // 0x1446558d7
		{
			for (FNetVarConnection* Connection : PendingConnections)
			{
				netVarSystem->ServerEndpoint->AddConnection(Connection); // 0x144652260 (system +0x1A0)
			}
			PendingConnections.Empty();
		}

		// 0x144655931: two config subscriptions with this manager as the listener (handles discarded).
		NetVarsManagerSubscribeConfig<FNetworkedBool, bool>(this, FName(TEXT("manualResetTrigger")), GNetVarTypeId_Bool, // 0x1446447b0
			[this](const bool&)
			{
				NetVarsManagerOnManualResetTrigger(this); // lambda vtable 0x1480243F8, Execute 0x1446637e0 -> 0x14464fde0
			});
		NetVarsManagerSubscribeConfig<FNetworkedString, FString>(this, FName(TEXT("developmentInsightsProfileURL")), GNetVarTypeId_String, // 0x144644a20
			[](const FString&)
			{
				// lambda vtable 0x14733D6D0: its Execute slot is the shared empty body 0x140f9a450.
			});
		return;
	}

	// 0x1446559f6: client path. The first local player's connection (UWorld::GetFirstLocalPlayerFromController 0x14403b580, no null check;
	// LocalPlayer +0x30 PlayerController, +0x520 NetConnection). Without one, the bind is retried by TickDataChannel.
	APlayerController* PlayerController = World->GetFirstLocalPlayerFromController()->PlayerController;
	UNetConnection* Connection = PlayerController->NetConnection;
	if (!Connection)
	{
		bPendingDataChannelBind = true; // +0x60
		return;
	}
	bPendingDataChannelBind = false;
	netVarSystem->CreateEndpoint(false); // 0x144668680
	// The data channel (Connection +0x13C0 = Channels data, slot 2000 at +0x3E80), cast through IsA 0x141390300. Unlike TickDataChannel this
	// path only binds when the channel is a UNetVarDataChannel.
	UNetVarDataChannel* DataChannel = Cast<UNetVarDataChannel>(Connection->Channels.GetData()[2000]);
	if (DataChannel)
	{
		BindDataChannel(DataChannel);
	}
}

// The shared tail of InitNetVarSystem's client path (0x144655a6c..) and TickDataChannel (0x144679cd5..), inlined in both. Name INFERRED.
void UNetVarsManager::BindDataChannel(UNetVarDataChannel* DataChannel)
{
	FNetVarConnection* Link = new FNetVarConnection(); // Malloc 0xA0 + memset, delegates zeroed field by field
	Link->SendData.BindUObject(DataChannel, &UNetVarDataChannel::SendData);              // 0x14463cb20 (callback 0x144678060)
	DataChannel->OnDataReceived.BindRaw(Link, &FNetVarConnection::ReceiveData);          // 0x14463ca90 (DataChannel +0x80, callback 0x144670150)
	netVarSystem->ClientEndpoint->SetConnection(Link);                                   // 0x144678ca0 (system +0x1A8)
	// A 16-byte message {vtable 0x1476BF0C0, Code 1} (the "send me the snapshot" request the server answers in HandleMessage10).
	TUniquePtr<FNetVarMessage> Request(new FNetVarMessage());
	Request->Code = 1;
	netVarSystem->ClientEndpoint->Connection->SendMessage(MoveTemp(Request)); // 0x1446782d0 on endpoint +0x70
	GNetVarNodeCount = 0;                                                       // dword 0x149C084D8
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
			// 0x144679cb1: Channels[2000] cast to UNetVarDataChannel (null if not one). Shipping binds even when it is null (the raw bind then
			// writes through a null channel); kept as is.
			UNetVarDataChannel* DataChannel = Cast<UNetVarDataChannel>(Connection->Channels.GetData()[2000]);
			BindDataChannel(DataChannel);
		}
	}
	if (netVarSystem->Endpoint) // 0x144679df0
	{
		netVarSystem->Endpoint->UnknownVirtual1(); // vtable slot 1 (+0x08): the shared empty body 0x140f9a450 in both endpoints
	}
	if (netVarSystem->bIsReady)
	{
		netVarSystem->FlushValueUpdates(); // 0x144671fe0 (tail call)
	}
}

// ctor 0x144641fb0 (shipping; UGameInstanceSubsystem() first)
UNetVarsManager::UNetVarsManager()
{
	Pad61[0] = 1; // +0x61 = 1 (byte next to bPendingDataChannelBind; role not identified)
	// NOTE: shipping also allocates a 0x190-byte helper (ctor 0x14464ab70) into +0x88 with a back pointer to this manager;
	// it is not modeled (Pad88), so nothing is allocated here.
}
