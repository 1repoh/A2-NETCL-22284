// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "Async/Future.h"
#include "Misc/Guid.h"
#include "NetVarsTypes.h"
#include "Serialization/MemoryWriter.h"
#include "Subsystems/WorldSubsystem.h"
#include "UNetEventsBridge.h"
#include "UNetEventsManager.generated.h"

class UActorReplicationBridge;
class UReplicationSystem;

// Common base of every heap delegate the events hold (TDelegate<void(...)> is a TDelegateBase; shipping sizeof 0x10, deleted with
// sized delete 0x10 after Unbind).
using FNetEventDelegateBase = FDefaultDelegateUserPolicy::FDelegateExtras;

// (mc helper #38) Payload (de)serialization used by the event templates. Shipping instantiations take a context object first and do not
// read it: the send side passes the manager (0x1453811d0 / 0x1446b5350.. called with rcx = UNetEventsManager*), the receive side passes
// the world (TNetEvent::HandleServerEvent 0x1453b1bc0 calls 0x1453810f0 with rcx = World). Each value goes through the stock inline
// FArchive operator<< (fast-path buffer first): 0x1446b5690 = int32/float (ICF-shared), 0x1446b56f0 = bool, 0x1446b55e0 = FName (vt +0x160),
// 0x1446b55f0 = FString (0x140fbec70).
struct FNetEventArgs
{
	template<typename T>
	static void SerializeArg(UObject* Context, FArchive& Ar, T& Value)
	{
		Ar << Value;
	}

	// Object pointers (A2 0x145381850, e.g. the goal event's disc). In a standalone world (GetNetMode() == NM_Standalone) shipping writes the
	// raw pointer bits. Networked worlds use the object's net GUID (and record the object in PendingSendContext until it replicates);
	// that path belongs to the replication layer and is approximated here by the raw pointer as well (valid for local dispatch only).
	template<typename T>
	static void SerializeArg(UObject* Context, FArchive& Ar, T*& Value)
	{
		static_assert(TIsDerivedFrom<T, UObject>::Value, "net event pointers must be UObjects");
		UPTRINT Bits = reinterpret_cast<UPTRINT>(Value);
		Ar << Bits;
		Value = reinterpret_cast<T*>(Bits);
	}

	// Last value: by value, then SerializeArg on the copy (0x1453811d0 int32, 0x1446b54a0 bool, 0x1446b52c0 float, 0x1446b5470 FString).
	template<typename T>
	static void SerializeArgs(UObject* Context, FArchive& Ar, T Value)
	{
		SerializeArg(Context, Ar, Value);
	}

	// Every value by value; the first is serialized, then the rest is passed on by value (0x1446b5420 FName+bool, 0x1446b5370 FName+float,
	// 0x1446b53c0 FName+FString: the FString copy is made after the FName write).
	template<typename T, typename TNext, typename... TRest>
	static void SerializeArgs(UObject* Context, FArchive& Ar, T Value, TNext Next, TRest... Rest)
	{
		SerializeArg(Context, Ar, Value);
		SerializeArgs(Context, Ar, Next, Rest...);
	}
};

// Handler of an event without payload, stored in UNetEventsManager::Events (shipping +0x128). Shipping sizeof 0x28, vtable 0x148020C70
// (2 slots), created by UNetEventsManager::FindOrAddEvent 0x1446665d0. The typed handlers (TNetEvent) derive from it and keep these arrays.
class FNetEvent
{
public:
	// slot 0, 0x14467bdd0: called with each (event, delegate) pair of an object by UNetEventsManager::RemoveObjectListeners 0x14467c440.
	virtual void RemoveListener(FNetEventDelegateBase* Delegate)
	{
		FSimpleDelegate* Listener = static_cast<FSimpleDelegate*>(Delegate);
		Listener->Unbind();
		ServerListeners.Remove(Listener); // 0x1411f7970
		Listeners.Remove(Listener);
		delete Listener;
	}
	// slot 1, 0x1426ba110 (scalar deleting dtor, sized delete 0x28; ICF-shared). Frees the arrays only: the listeners are not deleted here.
	virtual ~FNetEvent() = default;

	TArray<FSimpleDelegate*> ServerListeners; // +0x08: run only on authority (TriggerEvent 0x14466a070)
	TArray<FSimpleDelegate*> Listeners;       // +0x18
};

// Interface of the payload handlers, called by TriggerEvent(EventID, Data) 0x14466a240 and the TriggerServerPromise lambda 0x14464f9b0.
// No own members, no own vtable in shipping (only the TNetEvent vtables carry slots 2..4).
class FNetEventWithPayload : public FNetEvent
{
public:
	virtual void HandleServerEvent(UWorld* World, FArchive& Ar) = 0;         // slot 2 (+0x10)
	virtual void HandleEvent(UWorld* World, FArchive& Ar) = 0;               // slot 3 (+0x18)
	virtual TArray<uint8> HandlePromise(UWorld* World, FArchive& Ar) = 0;    // slot 4 (+0x20)
};

// Handler of an event with one payload value. Shipping instantiation TNetEvent<int32>: sizeof 0x48, vtable 0x148554638 (A2 module),
// created by UNetEventsManager::FindOrAddEvent<int32> 0x1453803d0.
template<typename T>
class TNetEvent : public FNetEventWithPayload
{
public:
	using FListener = TDelegate<void(T)>;

	// slot 0, 0x1446ff5a0 (ICF-shared): the typed arrays only.
	virtual void RemoveListener(FNetEventDelegateBase* Delegate) override
	{
		FListener* Listener = static_cast<FListener*>(Delegate);
		Listener->Unbind();
		TypedServerListeners.Remove(Listener); // 0x1411f7970
		TypedListeners.Remove(Listener);
		delete Listener;
	}

	// slot 1, 0x145390230 -> 0x14538cc20: deletes every typed listener, then the member dtors.
	virtual ~TNetEvent() override
	{
		for (FListener* Listener : TypedServerListeners)
		{
			delete Listener;
		}
		for (FListener* Listener : TypedListeners)
		{
			delete Listener;
		}
	}

	// slot 2, 0x1453b1bc0: read the value (0x1453810f0 -> 0x1446b5690, context = World), then every typed server listener (loop inlined).
	virtual void HandleServerEvent(UWorld* World, FArchive& Ar) override
	{
		T Value = T();
		FNetEventArgs::SerializeArg(World, Ar, Value);
		for (FListener* Listener : TypedServerListeners)
		{
			Listener->ExecuteIfBound(Value); // IsSafeToExecute (vt +0x30), then Execute (vt +0x60)
		}
	}

	// slot 3, 0x1453b1970: read the value, then BroadcastToListeners 0x145380b70 (shipping also passes a constant 0 in r8 that the callee
	// never reads).
	virtual void HandleEvent(UWorld* World, FArchive& Ar) override
	{
		T Value = T();
		FNetEventArgs::SerializeArg(World, Ar, Value);
		BroadcastToListeners(Value);
	}

	// slot 4, 0x140fe18b0 (ICF-shared): empty reply.
	virtual TArray<uint8> HandlePromise(UWorld* World, FArchive& Ar) override
	{
		return TArray<uint8>();
	}

	// 0x145380b70
	void BroadcastToListeners(const T& Value)
	{
		for (FListener* Listener : TypedListeners)
		{
			Listener->ExecuteIfBound(Value);
		}
	}

	TArray<FListener*> TypedServerListeners; // +0x28
	TArray<FListener*> TypedListeners;       // +0x38: AddListener<T> (0x145381ec0) adds here
};

// Handler of an event with two payload values (A2: <FGoalInfo, ADiscEntity*> created by 0x1453e0510 for UGoalComponent's
// "_GoalComponent_PostGoalWithDisc"). Same slot layout as TNetEvent<T>; the values are read in order.
template<typename T1, typename T2>
class TNetEvent2 : public FNetEventWithPayload
{
public:
	using FListener = TDelegate<void(T1, T2)>;

	virtual void RemoveListener(FNetEventDelegateBase* Delegate) override
	{
		FListener* Listener = static_cast<FListener*>(Delegate);
		Listener->Unbind();
		TypedServerListeners.Remove(Listener);
		TypedListeners.Remove(Listener);
		delete Listener;
	}

	virtual ~TNetEvent2() override
	{
		for (FListener* Listener : TypedServerListeners)
		{
			delete Listener;
		}
		for (FListener* Listener : TypedListeners)
		{
			delete Listener;
		}
	}

	virtual void HandleServerEvent(UWorld* World, FArchive& Ar) override
	{
		T1 First = T1();
		T2 Second = T2();
		FNetEventArgs::SerializeArg(World, Ar, First);
		FNetEventArgs::SerializeArg(World, Ar, Second);
		for (FListener* Listener : TypedServerListeners)
		{
			Listener->ExecuteIfBound(First, Second);
		}
	}

	virtual void HandleEvent(UWorld* World, FArchive& Ar) override
	{
		T1 First = T1();
		T2 Second = T2();
		FNetEventArgs::SerializeArg(World, Ar, First);
		FNetEventArgs::SerializeArg(World, Ar, Second);
		for (FListener* Listener : TypedListeners)
		{
			Listener->ExecuteIfBound(First, Second);
		}
	}

	virtual TArray<uint8> HandlePromise(UWorld* World, FArchive& Ar) override
	{
		return TArray<uint8>();
	}

	TArray<FListener*> TypedServerListeners; // +0x28
	TArray<FListener*> TypedListeners;       // +0x38: AddListener<T1, T2> (0x145382360) adds here
};

// 16-byte element of UNetEventsManager::PendingSendContext (shipping +0xA8). Trivially copied (memcpy). Meaning and writer not identified
// (the senders 0x1453c9ee0 / 0x145383720 / 0x1446bccc0.. only copy and empty it).
struct FNetEventSendContextEntry
{
	uint64 Value0 = 0; // +0x00
	uint64 Value1 = 0; // +0x08
};

// 0x38-byte element of UNetEventsManager::QueuedSends (shipping +0x1C8), built by SendEvent 0x1453c9ee0 and the typed SendEvent
// instantiations (0x145383720, 0x1446bccc0, ...). Consumer not identified.
struct FQueuedNetEventSend
{
	TArray<FNetEventSendContextEntry> Context; // +0x00: copy of PendingSendContext at send time
	FString EventID;                           // +0x10
	TArray<uint8> Data;                        // +0x20: serialized payload (empty for SendEvent(EventID))
	uint64 Unknown30 = 0;                      // +0x30: always 0 at the senders
};

// shipping size 0x1D8
UCLASS(Blueprintable, BlueprintType)
class NETVARS_API UNetEventsManager : public UTickableWorldSubsystem
{
	GENERATED_BODY()

public:
	virtual TStatId GetStatId() const override
	{
		RETURN_QUICK_DECLARE_CYCLE_STAT(UNetEventsManager, STATGROUP_Tickables);
	}

public:
	// slot 91 (0x144670540)
	virtual void OnWorldBeginPlay(UWorld& InWorld) override;

	// 0x14466a070: runs the listeners registered for EventID (server listeners only when bHasAuthority).
	void TriggerEvent(const FString& EventID);
	// 0x14466a240: same, with a serialized payload (read through FMemoryReader).
	void TriggerEvent(const FString& EventID, const TArray<uint8>& Data);

	// 0x1453c9ee0 (header-inline in shipping; instantiated in the A2 module, callers: GolfCup, Driftball, BallSpawner, button components).
	// Authority: BroadcastEvent(EventID). Client with a bridge: queue into QueuedSends if PendingSendContext is non-empty, else
	// myBridge->TriggerEventOnServer(EventID).
	void SendEvent(const FString& EventID);
	// 0x14465d4d0 (authority path): every registered bridge gets InvokeEventOnClient(EventID), then TriggerEvent(EventID) runs locally.
	void BroadcastEvent(const FString& EventID);
	// 0x14465d5d0 (authority path of the typed sends): every registered bridge gets InvokeEventOnClient_Param(EventID, Data), then
	// TriggerEvent(EventID, Data) runs locally.
	void BroadcastEvent(const FString& EventID, const TArray<uint8>& Data);

	// (mc helper #38) Typed send, header template. Shipping instantiations: <int32> 0x145383720 (A2: GameStateManager, EventComponent,
	// PhysicalComponent, TeamChange...), <FName> 0x1446bccc0, <FName, bool> 0x1446bd660, <FName, float> 0x1446bcff0, <FName, FString>
	// 0x1446bd330 (SandboxEngine: UModuleStateLuaAPI). Values by value. Unlike SendEvent(EventID), the queue check comes first.
	template<typename TFirst, typename... TRest>
	void SendEvent(const FString& EventID, TFirst First, TRest... Rest)
	{
		TArray<uint8> Data;
		FMemoryWriter Writer(Data);
		FNetEventArgs::SerializeArgs(this, Writer, First, Rest...);
		if (PendingSendContext.Num() != 0)
		{
			QueuedSends.Add({ PendingSendContext, EventID, Data, 0 }); // grow 0x140fedf80, copies moved in
			PendingSendContext.Empty();                               // Num = 0, then shrink 0x140fb58d0(.., 0)
		}
		else if (bHasAuthority)
		{
			BroadcastEvent(EventID, Data); // 0x14465d5d0
		}
		else if (myBridge)
		{
			myBridge->TriggerEventOnServer_Param_API(EventID, Data); // 0x14467a230
		}
	}

	// 0x1446665d0: the event without payload for EventID, created on first use (Malloc 0x28, null-checked new; Events.Emplace copies the key).
	FNetEvent* FindOrAddEvent(FString EventID);

	// (mc helper #38) Header template: the typed event for EventID, created on first use. Shipping <int32> 0x1453803d0 (Malloc 0x48).
	// The found handler is not type-checked (static cast, as in shipping).
	template<typename T>
	TNetEvent<T>* FindOrAddTypedEvent(FString EventID)
	{
		if (!Events.Contains(EventID))
		{
			TNetEvent<T>* Event = new TNetEvent<T>();
			Events.Add(EventID, Event); // 0x14117e7f0
			return Event;
		}
		return static_cast<TNetEvent<T>*>(Events[EventID]);
	}

	// (mc helper #38) Header template 0x145382670 (A2: UBasicButtonComponent slot 199): a UObject method listener that runs on authority
	// only. The heap delegate is recorded in ObjectListeners (removed by RemoveObjectListeners) and returned.
	template<typename UserClass>
	FSimpleDelegate* AddServerListener(UserClass* Object, void (UserClass::*Method)(), FString EventID)
	{
		FSimpleDelegate* Listener = new FSimpleDelegate(FSimpleDelegate::CreateUObject(Object, Method)); // vtable 0x147687520, move 0x140fd43f0
		FNetEvent* Event = FindOrAddEvent(EventID);                                                    // 0x1446665d0
		ObjectListeners.FindOrAdd(Object).Add(TPair<FNetEvent*, FNetEventDelegateBase*>(Event, Listener)); // 0x14198a6f0
		Event->ServerListeners.Add(Listener);
		return Listener;
	}

	// (mc helper #38) Header template 0x145381ec0 (A2: UGameStateManagerComponent slot 199, <int32>): a UObject method listener with a
	// payload that runs everywhere the event is triggered (TNetEvent::TypedListeners).
	template<typename T, typename UserClass>
	TDelegate<void(T)>* AddListener(UserClass* Object, void (UserClass::*Method)(T), FString EventID)
	{
		TDelegate<void(T)>* Listener = new TDelegate<void(T)>(TDelegate<void(T)>::CreateUObject(Object, Method)); // vtable 0x147AAEB88
		TNetEvent<T>* Event = FindOrAddTypedEvent<T>(EventID);                                              // 0x1453803d0
		ObjectListeners.FindOrAdd(Object).Add(TPair<FNetEvent*, FNetEventDelegateBase*>(Event, Listener));
		Event->TypedListeners.Add(Listener);
		return Listener;
	}

	// Typed server-only listener (A2 0x1453828c0, UPhysicalComponent slot 199, <int32>): same bookkeeping, TypedServerListeners (+0x28).
	template<typename T, typename UserClass>
	TDelegate<void(T)>* AddServerListener(UserClass* Object, void (UserClass::*Method)(T), FString EventID)
	{
		TDelegate<void(T)>* Listener = new TDelegate<void(T)>(TDelegate<void(T)>::CreateUObject(Object, Method));
		TNetEvent<T>* Event = FindOrAddTypedEvent<T>(EventID);
		ObjectListeners.FindOrAdd(Object).Add(TPair<FNetEvent*, FNetEventDelegateBase*>(Event, Listener));
		Event->TypedServerListeners.Add(Listener);
		return Listener;
	}

	// Two-value variant (A2 0x145382360, UGoalComponent slot 199): same bookkeeping as AddListener<T>, typed listeners (run everywhere).
	template<typename T1, typename T2, typename UserClass>
	TDelegate<void(T1, T2)>* AddListener(UserClass* Object, void (UserClass::*Method)(T1, T2), FString EventID)
	{
		using FEvent = TNetEvent2<T1, T2>;
		TDelegate<void(T1, T2)>* Listener = new TDelegate<void(T1, T2)>(TDelegate<void(T1, T2)>::CreateUObject(Object, Method));
		FEvent* Event = nullptr;
		if (!Events.Contains(EventID))
		{
			Event = new FEvent(); // 0x1453e0510
			Events.Add(EventID, Event);
		}
		else
		{
			Event = static_cast<FEvent*>(Events[EventID]);
		}
		ObjectListeners.FindOrAdd(Object).Add(TPair<FNetEvent*, FNetEventDelegateBase*>(Event, Listener));
		Event->TypedListeners.Add(Listener);
		return Listener;
	}

	// 0x14467c440: every listener Object registered is removed from its event (slot 0) and deleted, then the object's record is removed
	// (0x144673f00). Name INFERRED.
	void RemoveObjectListeners(UObject* Object);

	// shipping +0x40: guards PendingPromises (UNetEventsBridge::RecieveServerPromise takes it SHARED, see there).
	FRWLock PendingPromisesLock;
	// shipping +0x48 (0x30-byte set elements: FGuid key, 16-byte TPromise value). Filled elsewhere (not reconstructed yet).
	TMap<FGuid, TPromise<TArray<uint8>>> PendingPromises;

	UPROPERTY()
	TObjectPtr<UReplicationSystem> ReplicationSystem; // 0x0098
	UPROPERTY()
	TObjectPtr<UActorReplicationBridge> ReplicationBridge; // 0x00A0

	// shipping +0xA8 (non-reflected). See FNetEventSendContextEntry. The senders copy it into the queued entry and empty it.
	TArray<FNetEventSendContextEntry> PendingSendContext;
	// shipping +0xB8 (non-reflected): same map type as PendingPromises (the dtor 0x14464e780 destroys both with 0x14465fed0). Use not identified.
	TMap<FGuid, TPromise<TArray<uint8>>> PendingPromises0B8;

	// shipping +0x108: set in OnWorldBeginPlay when the world is not a client (NM_Client).
	bool bHasAuthority = false;

	UPROPERTY(Instanced)
	TObjectPtr<UNetEventsBridge> myBridge; // 0x0110
	UPROPERTY()
	TArray<TObjectPtr<UNetEventsBridge>> otherBridges; // 0x0118

	// shipping +0x128 (non-reflected): event handlers by event ID (0x20-byte set elements; FindRef helper 0x144665eb0).
	TMap<FString, FNetEvent*> Events;
	// shipping +0x178 (non-reflected): per registering object, its (event, heap delegate) pairs (0x20-byte set elements, pointer hash).
	TMap<UObject*, TArray<TPair<FNetEvent*, FNetEventDelegateBase*>>> ObjectListeners;
	// shipping +0x1C8 (non-reflected): client sends deferred while PendingSendContext was non-empty.
	TArray<FQueuedNetEventSend> QueuedSends;
};
