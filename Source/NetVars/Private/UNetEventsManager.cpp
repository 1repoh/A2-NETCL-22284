// @reconstructed
// NOTE: Done: SendEvent 0x1453c9ee0 (inline in shipping), BroadcastEvent 0x14465d4d0 / 0x14465d5d0, OnWorldBeginPlay, TriggerEvent(EventID) 0x14466a070,
// NOTE:   TriggerEvent(EventID, Data) 0x14466a240, FindOrAddEvent 0x1446665d0, RemoveObjectListeners 0x14467c440.
// NOTE: (mc helper #38) Event model: FNetEvent (void events, vtable 0x148020C70: slot 0 RemoveListener, slot 1 dtor; listener arrays +0x08 server /
// NOTE:   +0x18) and TNetEvent<T> (vtable 0x148554638 for int32: + slots 2..4 HandleServerEvent / HandleEvent / HandlePromise, typed arrays
// NOTE:   +0x28 server / +0x38). Header templates (instantiated in the caller modules): typed SendEvent (0x145383720 int32; 0x1446bccc0 / 0x1446bd660 /
// NOTE:   0x1446bcff0 / 0x1446bd330 for UModuleStateLuaAPI), FindOrAddTypedEvent<int32> 0x1453803d0, AddServerListener 0x145382670, AddListener<int32>
// NOTE:   0x145381ec0, FNetEventArgs (0x1446b5690 / 0x1446b56f0 / 0x1446b55e0 / 0x1446b55f0 = inline FArchive operator<<).
// NOTE: Layout (mc helper #38): non-reflected members re-ordered to their shipping offsets (+0xA8 PendingSendContext, +0xB8 second promise map,
// NOTE:   +0x108 bHasAuthority, +0x128 Events, +0x178 ObjectListeners, +0x1C8 QueuedSends), asserted below (shipping config).
// NOTE: The ctor (0x144641c30) only default-initializes members (FRWLock +0x40, maps +0x48 / +0xB8 / +0x128 / +0x178, arrays +0xA8 / +0x1C8),
// NOTE:   so no explicit ctor is declared. The dtor 0x14464e780 is implicit (member dtors only).
// NOTE: Slots: only OnWorldBeginPlay (91) differs from UTickableWorldSubsystem besides the dtor; slots 88/89 are the shared empty
// NOTE:   Initialize/Deinitialize bodies (0x1414129a0 / 0x143f7bc00) of the parent.
#include "UNetEventsManager.h"
#include "UNetEventsBridge.h"
#include "Engine/World.h"
#include "Serialization/MemoryReader.h"

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(STRUCT_OFFSET(UNetEventsManager, PendingPromisesLock) == 0x40, "UNetEventsManager::PendingPromisesLock shipping +0x40");
static_assert(STRUCT_OFFSET(UNetEventsManager, PendingPromises) == 0x48, "UNetEventsManager::PendingPromises shipping +0x48");
static_assert(STRUCT_OFFSET(UNetEventsManager, PendingSendContext) == 0xA8, "UNetEventsManager::PendingSendContext shipping +0xA8");
static_assert(STRUCT_OFFSET(UNetEventsManager, PendingPromises0B8) == 0xB8, "UNetEventsManager::PendingPromises0B8 shipping +0xB8");
static_assert(STRUCT_OFFSET(UNetEventsManager, bHasAuthority) == 0x108, "UNetEventsManager::bHasAuthority shipping +0x108");
static_assert(STRUCT_OFFSET(UNetEventsManager, myBridge) == 0x110, "UNetEventsManager::myBridge shipping +0x110");
static_assert(STRUCT_OFFSET(UNetEventsManager, Events) == 0x128, "UNetEventsManager::Events shipping +0x128");
static_assert(STRUCT_OFFSET(UNetEventsManager, ObjectListeners) == 0x178, "UNetEventsManager::ObjectListeners shipping +0x178");
static_assert(STRUCT_OFFSET(UNetEventsManager, QueuedSends) == 0x1C8, "UNetEventsManager::QueuedSends shipping +0x1C8");
static_assert(sizeof(UNetEventsManager) == 0x1D8, "UNetEventsManager shipping size 0x1D8");
static_assert(sizeof(FNetEvent) == 0x28, "FNetEvent shipping size 0x28 (Malloc 0x28 in 0x1446665d0)");
static_assert(sizeof(TNetEvent<int32>) == 0x48, "TNetEvent<int32> shipping size 0x48 (Malloc 0x48 in 0x1453803d0)");
static_assert(sizeof(FQueuedNetEventSend) == 0x38, "FQueuedNetEventSend shipping stride 0x38");
#endif

// slot 91 0x144670540
void UNetEventsManager::OnWorldBeginPlay(UWorld& InWorld)
{
	if (InWorld.GetNetMode() != NM_Client)
	{
		bHasAuthority = true;
	}
}

// 0x14466a070
void UNetEventsManager::TriggerEvent(const FString& EventID)
{
	if (!Events.Contains(EventID))
	{
		return;
	}
	FNetEvent* Handler = Events[EventID];
	if (Handler)
	{
		if (bHasAuthority)
		{
			for (FSimpleDelegate* Listener : Handler->ServerListeners)
			{
				Listener->ExecuteIfBound();
			}
		}
		for (FSimpleDelegate* Listener : Handler->Listeners)
		{
			Listener->ExecuteIfBound();
		}
	}
}

// 0x14466a240
void UNetEventsManager::TriggerEvent(const FString& EventID, const TArray<uint8>& Data)
{
	// 0x144665eb0 (key by value); the handler is used through its payload slots without a type check, as in shipping.
	FNetEventWithPayload* Handler = static_cast<FNetEventWithPayload*>(Events.FindRef(EventID));
	if (Handler)
	{
		if (bHasAuthority)
		{
			FMemoryReader ServerReader(Data);
			Handler->HandleServerEvent(GetWorld(), ServerReader);
		}
		FMemoryReader Reader(Data);
		Handler->HandleEvent(GetWorld(), Reader);
	}
}

// 0x1453c9ee0 (inline in shipping)
void UNetEventsManager::SendEvent(const FString& EventID)
{
	if (bHasAuthority)
	{
		BroadcastEvent(EventID); // 0x14465d4d0 (tail call)
	}
	else if (myBridge)
	{
		if (PendingSendContext.Num() != 0)
		{
			FQueuedNetEventSend& Queued = QueuedSends.AddDefaulted_GetRef(); // grow 0x140fedf80
			Queued.Context = PendingSendContext;
			Queued.EventID = EventID;
			PendingSendContext.Empty(); // Num = 0, then shrink 0x140fb58d0(.., 0)
		}
		else
		{
			myBridge->TriggerEventOnServer(EventID); // UHT caller 0x14467a160 (tail call)
		}
	}
}

// 0x14465d4d0
void UNetEventsManager::BroadcastEvent(const FString& EventID)
{
	for (UNetEventsBridge* Bridge : otherBridges)
	{
		if (Bridge)
		{
			Bridge->InvokeEventOnClient(EventID); // FName "InvokeEventOnClient" 0x149c082e8, ProcessEvent
		}
	}
	TriggerEvent(EventID); // 0x14466a070 (tail call)
}

// 0x14465d5d0
void UNetEventsManager::BroadcastEvent(const FString& EventID, const TArray<uint8>& Data)
{
	for (UNetEventsBridge* Bridge : otherBridges)
	{
		if (Bridge)
		{
			Bridge->InvokeEventOnClient_Param(EventID, Data); // UHT caller inlined: param copies, FindFunctionChecked, ProcessEvent (vt +0x268)
		}
	}
	TriggerEvent(EventID, Data); // 0x14466a240 (tail call)
}

// 0x1446665d0
FNetEvent* UNetEventsManager::FindOrAddEvent(FString EventID)
{
	if (!Events.Contains(EventID))
	{
		FNetEvent* Event = new FNetEvent(); // Malloc 0x28, vtable 0x148020C70
		Events.Add(EventID, Event);         // 0x14117e7f0 (key copied)
		return Event;
	}
	return Events[EventID];
}

// 0x14467c440
void UNetEventsManager::RemoveObjectListeners(UObject* Object)
{
	if (ObjectListeners.Contains(Object))
	{
		for (TPair<FNetEvent*, FNetEventDelegateBase*>& Listener : ObjectListeners[Object])
		{
			Listener.Key->RemoveListener(Listener.Value); // slot 0
		}
		ObjectListeners.Remove(Object); // 0x144673f00
	}
}
