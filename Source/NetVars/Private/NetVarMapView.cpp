// @reconstructed
// NOTE: (mc helper #56) TNetVarMapView / TNetVarMapWatcher bodies (NetVarMapView.h). Decomp: scratchpad\mc49\d1.c (0x1446d8c20, 0x1446d8f40,
// NOTE:   0x1446d94b0, 0x14469c9f0, 0x14469cac0) and scratchpad\mc56\a1.c (0x1446df7d0, 0x14469b200).
#include "NetVarMapView.h"
#include "NetVarSubscriptionRegistry.h"
#include "U_Interface_NetVarSystem.h"
#include "UNetVarSystem.h"

// 0x1446df7d0
template<>
TMap<FName, float> TNetVarMapView<float>::GetValues()
{
	Node = (Ref.Id.Local.PoolSelect == 0 ? Ref.Id.StoreData->Records0 : Ref.Id.StoreData->Records1).GetData()[Ref.Id.Local.Index]->Node;
	RefreshValues(); // 0x1446d94b0
	FNetVarStoreData* Data = Ref.Id.StoreData;
	const uint16 Index = Ref.Id.Local.Index;
	if (!Data->HasPendingReplacement(Index)) // 0x144668320
	{
		FNetVarRecord* Record = Data->Records1.GetData()[Index]; // id {1, Index}: +0x198
		if (Record->IsObject())
		{
			Record->IsObject();                                        // result unused
			static_cast<FNetVarObjectRecord*>(Record)->UnknownSlot3(); // result unused
		}
	}
	TMap<FName, float> Result; // default map state, then copy-assign 0x142fb3590
	Result = Values;
	return Result;
}

// 0x1446d94b0
template<>
void TNetVarMapView<float>::RefreshValues()
{
	Values.Empty(); // inlined Empty(0)
	const FNetworkedObjectBase* Object = static_cast<const FNetworkedObjectBase*>(Node);
	for (const TPair<FName, int32>& Pair : Object->ChildIndices) // +0x38
	{
		Values.Add(Pair.Key, static_cast<const FNetworkedNumber*>(Object->Children.GetData()[Pair.Value].Get())->Value); // 0x1446af350, child +0x38
	}
}

// (mc helper #59) No out-of-line instance in shipping: inlined in ULoadedGameMode's callback 0x1446f01f0 with the float instance's body.
template<>
TMap<FName, FString> TNetVarMapView<FString>::GetValues()
{
	Node = (Ref.Id.Local.PoolSelect == 0 ? Ref.Id.StoreData->Records0 : Ref.Id.StoreData->Records1).GetData()[Ref.Id.Local.Index]->Node;
	RefreshValues(); // 0x1446d9750
	FNetVarStoreData* Data = Ref.Id.StoreData;
	const uint16 Index = Ref.Id.Local.Index;
	if (!Data->HasPendingReplacement(Index)) // 0x144668320
	{
		FNetVarRecord* Record = Data->Records1.GetData()[Index]; // id {1, Index}: +0x198
		if (Record->IsObject())
		{
			Record->IsObject();                                        // result unused
			static_cast<FNetVarObjectRecord*>(Record)->UnknownSlot3(); // result unused
		}
	}
	TMap<FName, FString> Result; // default map state, then copy-assign 0x140fd65e0
	Result = Values;
	return Result;
}

// (mc helper #59) 0x1446d9750
template<>
void TNetVarMapView<FString>::RefreshValues()
{
	Values.Empty(); // inlined Empty(0)
	const FNetworkedObjectBase* Object = static_cast<const FNetworkedObjectBase*>(Node);
	for (const TPair<FName, int32>& Pair : Object->ChildIndices) // +0x38
	{
		Values.Add(Pair.Key, static_cast<const FNetworkedString*>(Object->Children.GetData()[Pair.Value].Get())->Value); // 0x1410a67e0, child +0x38
	}
}

// 0x1446d8c20
template<>
FNetVarNodePtr TNetVarMapView<float>::MakeNode() const
{
	const FString& NodeName = Node->NameString; // +0x20
	FNetworkedObject* Object = new FNetworkedObject(FName(NodeName.Len(), NodeName.GetCharArray().GetData())); // 0x141139f60 (FNAME_Add), Malloc 0xA0
	NetVarTrackObjectAllocation(Object); // 0x144648020
	for (const TPair<FName, float>& Pair : Values)
	{
		FNetworkedNumber* Child = new FNetworkedNumber(Pair.Key, Pair.Value); // Malloc 0x48, ctor 0x14464c150 type 3, vtable 0x148021310
		NetVarTrackNumberAllocation(Child); // 0x144647db0
		const int32 ChildPosition = Object->Children.Add(FNetVarNodePtr(Child)); // +0x88
		Object->ChildIndices.Add(Child->Name, ChildPosition);                   // +0x38, 0x141031ca0
	}
	return FNetVarNodePtr(Object);
}

// 0x1446d8f40
template<>
FNetVarNodePtr TNetVarMapView<FString>::MakeNode() const
{
	const FString& NodeName = Node->NameString;
	FNetworkedObject* Object = new FNetworkedObject(FName(NodeName.Len(), NodeName.GetCharArray().GetData())); // 0x141139f60, Malloc 0xA0
	NetVarTrackObjectAllocation(Object); // 0x144648020
	for (const TPair<FName, FString>& Pair : Values)
	{
		const TPair<FName, FString> Entry = Pair; // the pair is copied first (FString copy), then freed after the add
		FNetworkedString* Child = new FNetworkedString(Entry.Key, Entry.Value); // Malloc 0x50, ctor 0x14464c150 type 4, +0x48 = 0x200
		NetVarTrackStringAllocation(Child); // 0x144647e40
		const int32 ChildPosition = Object->Children.Add(FNetVarNodePtr(Child));
		Object->ChildIndices.Add(Child->Name, ChildPosition); // 0x141031ca0
	}
	return FNetVarNodePtr(Object);
}

// Shared body of the deleters' inlined destructor (0x14469c9f0 / 0x14469cac0). The registry keys listeners by pointer only (PointerHash,
// never dereferenced), so the watcher's own address is passed as the listener, as shipping does.
template<typename T>
static void NetVarWatcherUnregister(TNetVarMapWatcher<T>* Watcher)
{
	if (U_Interface_NetVarSystem* Holder = Watcher->View.Ref.Holder) // +0x38
	{
		// Holder +0x30 (manager) -> +0x00 (system) -> +0x80 (registry), no null checks
		Holder->SubscriptionManager->Context->SubscriptionRegistry->UnregisterAll(reinterpret_cast<UObject*>(Watcher)); // 0x14467be90
	}
	// (mc helper #59) the +0xA0 map's elements (handle FString at element +0x18, 0x141fdcd00) are freed by the member dtor that follows.
}

// (mc helper #59) The node a ref points at (pool select inlined as in SetValues; 0x1446c65b0 / 0x1446c8290 / 0x1446b8780 all read it this way).
static FNetworkedVariable* NetVarRefNode(const FNetVarRef& Ref)
{
	return (Ref.Id.Local.PoolSelect == 0 ? Ref.Id.StoreData->Records0 : Ref.Id.StoreData->Records1).GetData()[Ref.Id.Local.Index]->Node;
}

// (mc helper #59) Child-removed functor body 0x1446c8290 (shared by both instances; captures {OnRemoved +0x00, Watcher +0x40}).
template<typename T>
static void NetVarWatcherOnChildRemoved(const typename TNetVarMapWatcher<T>::FOnEntryRemoved& OnRemoved, TNetVarMapWatcher<T>* Watcher,
	const FNetVarRef& Child)
{
	const FName Name = NetVarRefNode(Child)->Name; // node +0x30
	OnRemoved(Name);
	if (FNetVarSubscriptionHandle* Handle = Watcher->ValueSubscriptions.Find(Name)) // +0xA0, FName hash probe inlined
	{
		// 0x1446572a0 (this = &Handle, Listener): Registry->Unregister(Listener, copy of the handle) (0x14467c280), then Handle.Registry = null.
		Handle->Registry->Unregister(reinterpret_cast<UObject*>(Watcher), *Handle);
		Handle->Registry = nullptr;
		Watcher->ValueSubscriptions.Remove(Name); // 0x1446f4c90
	}
}

// (mc helper #59) Child-added functor bodies 0x1446c65b0 (float) / 0x1446c6740 (FString) (captures {OnAdded +0x00, OnChanged +0x40,
// Watcher +0x80}).
template<typename T, typename TNode>
static void NetVarWatcherOnChildAdded(const typename TNetVarMapWatcher<T>::FOnEntry& OnAdded,
	const typename TNetVarMapWatcher<T>::FOnEntry& OnChanged, TNetVarMapWatcher<T>* Watcher, const FNetVarRef& Child)
{
	FNetworkedVariable* Node = NetVarRefNode(Child);
	FName Name = Node->Name;                           // node +0x30
	OnAdded(Name, static_cast<TNode*>(Node)->Value);   // node +0x38
	// 0x1446b3020: then a value subscription on Child (Watcher->View.Ref.Holder->SubscriptionManager, Listener = Watcher) whose callback is
	// OnChanged(Name, value) (delegate instance vtable 0x14804F5D0, Execute 0x1446d2a40), registered (0x144652bb0) and stored by name
	// (Emplace 0x1446b0010). Shipping gives both instances the type byte GNetVarTypeId_Number, so the FString watcher's value callback never
	// passes the type check (kept as in shipping).
	const typename TNetVarMapWatcher<T>::FOnEntry OnChangedCopy = OnChanged;
	FNetVarSubscriptionHandle Handle = Watcher->View.Ref.Holder->SubscriptionManager->template SubscribeValue<TNode, T>(Child,
		reinterpret_cast<UObject*>(Watcher), GNetVarTypeId_Number, [OnChangedCopy, Name](const T& Value) { OnChangedCopy(Name, Value); });
	Watcher->ValueSubscriptions.Emplace(Name, MoveTemp(Handle));
}

// (mc helper #59) 0x1446fbd10 / 0x1446fc000: identical bodies apart from the child-added invoker and the SubscribeChildren instance.
template<typename T, typename TNode>
static void NetVarWatcherBind(TNetVarMapWatcher<T>* Watcher, typename TNetVarMapWatcher<T>::FOnEntry& OnAdded,
	typename TNetVarMapWatcher<T>::FOnEntryRemoved& OnRemoved, typename TNetVarMapWatcher<T>::FOnEntry& OnChanged)
{
	using FWatcher = TNetVarMapWatcher<T>;
	// Built first: [OnRemoved (copy, vslot 0 clone), this] (Malloc 0x60 align 16 via 0x1410212f0)
	typename FWatcher::FOnChild ChildRemoved = [OnRemoved, Watcher](const FNetVarRef& Child)
	{
		NetVarWatcherOnChildRemoved<T>(OnRemoved, Watcher, Child);
	};
	// Then: [OnAdded (copy), OnChanged (copy), this] (Malloc 0xA0)
	typename FWatcher::FOnChild ChildAdded = [OnAdded, OnChanged, Watcher](const FNetVarRef& Child)
	{
		NetVarWatcherOnChildAdded<T, TNode>(OnAdded, OnChanged, Watcher, Child);
	};
	FWatcher::SubscribeChildren(Watcher, FNetVarRef(Watcher->View.Ref), MoveTemp(ChildAdded), MoveTemp(ChildRemoved), false); // copy 0x1446488b0
	// the three by-value parameters are destroyed by the callee (shipping, at the end of 0x1446fbd10)
}

// 0x1446fbd10
template<>
void TNetVarMapWatcher<float>::Bind(FOnEntry OnAdded, FOnEntryRemoved OnRemoved, FOnEntry OnChanged)
{
	NetVarWatcherBind<float, FNetworkedNumber>(this, OnAdded, OnRemoved, OnChanged);
}

// 0x1446fc000
template<>
void TNetVarMapWatcher<FString>::Bind(FOnEntry OnAdded, FOnEntryRemoved OnRemoved, FOnEntry OnChanged)
{
	NetVarWatcherBind<FString, FNetworkedString>(this, OnAdded, OnRemoved, OnChanged);
}

// (mc helper #59) Shared body of 0x1446b8780 (float, type filter GNetVarTypeId_Number byte_14957CD61) / 0x1446b8a10 (FString, byte_14957CD62).
template<typename T>
static void NetVarWatcherSubscribeChildren(TNetVarMapWatcher<T>* Listener, FNetVarRef& Ref, typename TNetVarMapWatcher<T>::FOnChild& OnChildAdded,
	typename TNetVarMapWatcher<T>::FOnChild& OnChildRemoved, bool bSkipExisting, uint8 TypeId)
{
	// Shipping registers a child-added (0x1446b5a20) and a child-removed (0x1446b6fa0) subscription through Ref.Holder->SubscriptionManager with
	// the watcher as listener (the registry only hashes the pointer), filtered on TypeId, then visits the existing children of that type.
	if (Ref.Holder == nullptr || Ref.Holder->SubscriptionManager == nullptr)
	{
		return;
	}
	Ref.Holder->SubscriptionManager->SubscribeChildren(Ref, reinterpret_cast<UObject*>(Listener), OnChildAdded, OnChildRemoved, TypeId, bSkipExisting);
}

// 0x1446b8780
template<>
void TNetVarMapWatcher<float>::SubscribeChildren(TNetVarMapWatcher* Listener, FNetVarRef Ref, FOnChild OnChildAdded, FOnChild OnChildRemoved,
	bool bSkipExisting)
{
	NetVarWatcherSubscribeChildren<float>(Listener, Ref, OnChildAdded, OnChildRemoved, bSkipExisting, GNetVarTypeId_Number); // byte_14957CD61
}

// 0x1446b8a10
template<>
void TNetVarMapWatcher<FString>::SubscribeChildren(TNetVarMapWatcher* Listener, FNetVarRef Ref, FOnChild OnChildAdded, FOnChild OnChildRemoved,
	bool bSkipExisting)
{
	// child subscriptions through 0x1446b5bf0 / 0x1446b7170 (the FString counterparts of 0x1446b5a20 / 0x1446b6fa0)
	NetVarWatcherSubscribeChildren<FString>(Listener, Ref, OnChildAdded, OnChildRemoved, bSkipExisting, GNetVarTypeId_String); // byte_14957CD62
}

// 0x14469c9f0 (deleter; the view's members follow: map +0x50 (0x14103b800), ref release 0x144675a60)
template<>
TNetVarMapWatcher<float>::~TNetVarMapWatcher()
{
	NetVarWatcherUnregister(this);
}

// 0x14469cac0 (deleter; the view's members follow through 0x14469b200)
template<>
TNetVarMapWatcher<FString>::~TNetVarMapWatcher()
{
	NetVarWatcherUnregister(this);
}
