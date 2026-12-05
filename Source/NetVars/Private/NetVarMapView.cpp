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
	// TODO(ida 0x141fdcd00): the +0xA0 storage's elements (one allocation each at element +0x18) are freed here in shipping; the storage is
	// opaque (and never filled) in this reconstruction.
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
