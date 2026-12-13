// @reconstructed
// NOTE: NetVars live refs, section C phase 1 (bin0 helper #6). Done: FNetVarId ctors 0x14464c330/0x14464c310, FNetVarRef default ctor (inlined in
// NOTE:   UNetVarSystem ctor 0x14464c430), move ctor 0x1446be270 (= the move inside TOptional 0x144649450), dtor (inlined release), holder forwards
// NOTE:   RegisterRef 0x144651ef0 / ReleaseRef 0x144675a60, FNetVarSubscription ctor 0x14464b870 + its 4 virtuals, Subscribe template (header, 0x145358dd0).
// NOTE: Phase 2 done: FindChild 0x1446401d0 (cache probe + store lookup), FNetVarId::FindChildId 0x144664a00 / GetParentId 0x1446666e0, store data model.
// NOTE: Ref tracker done (bin0 helper #7): FNetVarId hash/== (probe 0x14463fda0), tracker layout 0x60, Register 0x144651880, Unregister 0x144675870,
// NOTE:   AddEntry 0x14466b1a0, ReleaseEntryIfUnused 0x14467aaa0, VisitEntries 0x14467c900 (empty loop in shipping), FNetVarRef move-assign (0x14464c430).
// NOTE: bin0 helper #8: FindOrAddObject 0x1446b2bd0 miss path and AddChild 0x14463ba30 are real (store insert/link and the store set live in
// NOTE:   NetVarStore.cpp), FNetVarId::FindChildIdCached 0x144664bd0, record classes (FindChildId now casts to FNetVarObjectRecord).
// NOTE: bin0 helper #11: FNetVarId::ToString 0x144665f80, Invoke(Node) (slot 3 takes the node), 2-key FindOrAddObject template 0x145358380 (header).
// NOTE: Tracker 0x144670570 is real (bin0 helper #12); InvalidateRefs 0x14465bef0 added. Registry 0x144652bb0 is real (NetVarSubscriptionRegistry.cpp).
// NOTE: The holder is the U_Interface_NetVarSystem/UNetVarSystem object itself (0x14464c430 sets RootRef.Holder = this). RegisterRef/ReleaseRef live in
// NOTE:   U_Interface_NetVarSystem.cpp (Theo decision 2026-12-05).
#include "NetVarRef.h"
#include "NetVarStore.h"
#include "NetVarSubscriptionRegistry.h"
#include "U_Interface_NetVarSystem.h"
#include "UNetVarSystem.h"

// 0x14464c330
FNetVarId::FNetVarId()
	: Local()
	, StoreData(nullptr)
	, Store(nullptr)
{
}

// 0x14464c310
FNetVarId::FNetVarId(FNetVarStore* InStore, const FNetVarLocalId& InLocal)
	: Local(InLocal)
	, StoreData(&InStore->Data) // also done with a null store in shipping (root/default ids hold StoreData = 8: 0x14464c430, 0x1446666e0)
	, Store(InStore)
{
}

// 0x144664a00
TOptional<FNetVarId> FNetVarId::FindChildId(FName Key) const
{
	// Shipping reads the pool's data pointer (StoreData +0x1B0 / +0x198) and indexes it without a range check.
	FNetVarRecord* Record = (Local.PoolSelect == 0 ? StoreData->Records0 : StoreData->Records1).GetData()[Local.Index];
	Record->IsObject(); // vslot 2, result unused in shipping
	// No cast check in shipping: +0x20 is read directly.
	FNetVarObjectRecord* ObjectRecord = static_cast<FNetVarObjectRecord*>(Record);
	if (!ObjectRecord->ChildIndices.Contains(Key))
	{
		return TOptional<FNetVarId>();
	}
	// Shipping duplicates the Find in two branches on PoolSelect; the child keeps the parent's pool (1 if PoolSelect != 0, else 0).
	return FNetVarId(Store, FNetVarLocalId(Local.PoolSelect != 0 ? 1 : 0, *ObjectRecord->ChildIndices.Find(Key)));
}

// 0x144664bd0
TOptional<FNetVarId> FNetVarId::FindChildIdCached(FName Key) const
{
	if (Store->Data.ChildCache.Contains(Local.Index))
	{
		// Shipping copies the cached child map (0x14464eed0) before searching it, as in FindChild 0x1446401d0.
		const TMap<FName, FNetVarChildCacheEntry> CachedChildren = Store->Data.ChildCache[Local.Index];
		if (CachedChildren.Contains(Key))
		{
			return CachedChildren.FindChecked(Key).Id; // no null check in shipping
		}
	}
	return FindChildId(Key); // 0x144664a00
}

// 0x1446666e0
FNetVarId FNetVarId::GetParentId(bool bSkipOverrides) const
{
	if (!bSkipOverrides && Store->Data.ParentOverrides.Contains(Local.Index))
	{
		return Store->Data.ParentOverrides[Local.Index];
	}
	if (Local.Index != 0)
	{
		// No null check in shipping (dereferences the Find result).
		return FNetVarId(Store, FNetVarLocalId(1, Store->Data.ParentIndices.FindChecked(Local.Index)));
	}
	return FNetVarId(nullptr, FNetVarLocalId());
}

// 0x144665f80 (moved here from NetVarSubscriptionRegistry.cpp's file-local NetVarIdToString, bin0 helper #11)
FString FNetVarId::ToString() const
{
	FString Result("");
	const FNetVarId ParentId = GetParentId(true); // inlined (0x144665fb0..0x144666051)
	if (ParentId.Local.PoolSelect == 1 && ParentId.Local.Index == 0)
	{
		const FNetVarRecord* Record = (Local.PoolSelect == 0 ? StoreData->Records0 : StoreData->Records1).GetData()[Local.Index];
		return FString("|") + Record->Node->Name.ToString();
	}
	Result += ParentId.ToString();
	const FNetVarRecord* Record = (Local.PoolSelect == 0 ? StoreData->Records0 : StoreData->Records1).GetData()[Local.Index];
	Result += FString(".") + Record->Node->Name.ToString();
	return Result;
}

// Inlined in UNetVarSystem::UNetVarSystem 0x14464c430 (RootRef at +0x150..+0x192).
FNetVarRef::FNetVarRef()
	: bValid(1)
	, ParentId(nullptr, FNetVarLocalId())
	, Id(nullptr, FNetVarLocalId())
	, Holder(nullptr)
	, Unknown40(0)
	, Unknown41(0)
	, bSkipCache(0)
{
}

// 0x1446be270
FNetVarRef::FNetVarRef(FNetVarRef&& Other)
	: bValid(1)
	, ParentId(Other.ParentId)
	, Id(Other.Id)
	, Holder(Other.Holder)
	, Unknown40(Other.Unknown40)
	, Unknown41(Other.Unknown41)
	, bSkipCache(Other.bSkipCache)
{
	if (Holder) // shipping never moves an empty ref; empty refs (no holder) stay unregistered here
	{
		Holder->RegisterRef(ParentId, *this); // 0x144651ef0
	}
	if (Other.Holder)
	{
		Other.Holder->ReleaseRef(Other.ParentId, Other); // 0x144675a60
	}
	Other.Holder = nullptr;
	Other.Id = FNetVarId(); // 0x14464c330
}

// (mc helper #59) 0x1446488b0
FNetVarRef::FNetVarRef(const FNetVarRef& Other)
	: bValid(1)
	, ParentId(Other.ParentId)
	, Id(Other.Id)
	, Holder(Other.Holder)
	, Unknown40(Other.Unknown40)
	, Unknown41(Other.Unknown41)
	, bSkipCache(Other.bSkipCache)
{
	if (Holder) // an empty ref (no holder) is copied as empty
	{
		Holder->RefTracker->Register(ParentId, *this); // 0x144651880 (Holder +0x28)
	}
}

FNetVarRef::~FNetVarRef()
{
	if (Holder)
	{
		Holder->ReleaseRef(ParentId, *this); // 0x144675a60
	}
}

// Inlined in UNetVarSystem::UNetVarSystem 0x14464c430 (0x14464c99e..0x14464cb8e).
FNetVarRef& FNetVarRef::operator=(FNetVarRef&& Other)
{
	if (this != &Other)
	{
		if (Holder)
		{
			Holder->ReleaseRef(ParentId, *this); // inlined Unregister 0x144675870 (its Id/Holder reset is overwritten below)
		}
		// bValid is not assigned.
		Id = Other.Id;
		bSkipCache = Other.bSkipCache;
		Unknown40 = Other.Unknown40;
		ParentId = Other.ParentId;
		Holder = Other.Holder;
		Unknown41 = Other.Unknown41;
		if (Holder)
		{
			Holder->RegisterRef(ParentId, *this); // inlined RefTracker->Register 0x144651880
		}
		// Other is left as is (still registered); its own dtor releases it.
	}
	return *this;
}

// 0x1446401d0
TOptional<FNetVarRef> FNetVarRef::FindChild(FName Key, bool bInSkipCache) const
{
	if (!bInSkipCache && Id.Store->Data.ChildCache.Contains(Id.Local.Index))
	{
		// Shipping copies the cached child map (TSet copy 0x14464eed0) before searching it.
		const TMap<FName, FNetVarChildCacheEntry> CachedChildren = Id.Store->Data.ChildCache[Id.Local.Index];
		if (CachedChildren.Contains(Key))
		{
			FNetVarRef Child(Id, CachedChildren.FindChecked(Key).Id, Holder, false);
			return TOptional<FNetVarRef>(MoveTemp(Child)); // 0x144649450
		}
	}
	TOptional<FNetVarId> Found = Id.FindChildId(Key); // 0x144664a00
	if (Found.IsSet())
	{
		FNetVarRef Child(Found.GetValue().GetParentId(false), Found.GetValue(), Holder, bInSkipCache); // 0x1446666e0
		return TOptional<FNetVarRef>(MoveTemp(Child)); // 0x144649450
	}
	return TOptional<FNetVarRef>();
}

// 0x14463FE20 (mc helper #1; pedis diff vs 0x1446401d0: only the optional construction differs)
TOptional<FNetVarRef> FNetVarRef::FindLeaf(FName Key, bool bInSkipCache) const
{
	TOptional<FNetVarRef> Result;
	if (!bInSkipCache && Id.Store->Data.ChildCache.Contains(Id.Local.Index))
	{
		// Shipping copies the cached child map (TSet copy 0x14464eed0) before searching it.
		const TMap<FName, FNetVarChildCacheEntry> CachedChildren = Id.Store->Data.ChildCache[Id.Local.Index];
		if (CachedChildren.Contains(Key))
		{
			FNetVarRef Child(Id, CachedChildren.FindChecked(Key).Id, Holder, false);
			Result.Emplace(MoveTemp(Child)); // 0x1446487e0 + bIsSet = 1
			return Result;
		}
	}
	TOptional<FNetVarId> Found = Id.FindChildId(Key); // 0x144664a00
	if (Found.IsSet())
	{
		FNetVarRef Child(Found.GetValue().GetParentId(false), Found.GetValue(), Holder, bInSkipCache); // 0x1446666e0
		Result.Emplace(MoveTemp(Child)); // 0x1446487e0 + bIsSet = 1
	}
	return Result;
}

// Inlined in 0x1446401d0
FNetVarRef::FNetVarRef(const FNetVarId& InParentId, const FNetVarId& InId, U_Interface_NetVarSystem* InHolder, bool bInSkipCache)
	: bValid(1)
	, ParentId(InParentId)
	, Id(InId)
	, Holder(InHolder)
	, Unknown40(0)
	, Unknown41(0)
	, bSkipCache(bInSkipCache)
{
	Holder->RegisterRef(ParentId, *this); // inlined RefTracker->Register 0x144651880, no null check
}

// 0x1446b2bd0
FNetVarRef FNetVarRef::FindOrAddObject(const FNetVarRef& Parent, const FName& Key)
{
	TOptional<FNetVarRef> Found = Parent.FindChild(Key, false);
	if (Found.IsSet())
	{
		return MoveTemp(Found.GetValue()); // 0x1446be270
	}
	// Miss: a new object node under Parent.
	FNetVarNodePtr Node(new FNetworkedObject(Key)); // Malloc 0xA0 + ctor 0x14464b970 (null-checked new result)
	NetVarTrackObjectAllocation(Node.Get());        // 0x144648020
	U_Interface_NetVarSystem* Holder = Parent.Holder;
	FNetVarStoreSet* StoreSet = static_cast<UNetVarSystem*>(Holder)->StoreSet; // Holder +0x78
	FNetVarStore* Store = StoreSet->Tracker->Store;                            // ->+0x08 ->+0x58
	uint16 ParentIndex = 0;
	if (Parent.Id.Store == Store)
	{
		ParentIndex = Parent.Id.Local.Index;
	}
	const FNetVarIndex NewIndex = Store->Data.LinkPendingNode(ParentIndex, Store->Data.AddPendingNode(Node).Value); // 0x144672d60, 0x14466d450
	Node.Reset(); // shipping: if (Node) NetVarReleaseNode(Node) (0x14465c730); null here, the node moved into the store
	if (Parent.Id.Store != Store)
	{
		StoreSet->OnChildAdded(Parent.Id, FNetVarId(Store, FNetVarLocalId(1, NewIndex.Value))); // 0x14464c310, 0x144651640
	}
	// {1, ParentId = Parent.Id, Id = FNetVarId(Store, {1, NewIndex}) (0x14464c310), Holder, 0, 0, 0}, then Holder->RegisterRef (0x144651ef0).
	return FNetVarRef(Parent.Id, FNetVarId(Store, FNetVarLocalId(1, NewIndex.Value)), Holder, false);
}

// 0x14463ba30
FNetVarRef FNetVarRef::AddChild(const FNetVarRef& Parent, FNetVarNodePtr Node)
{
	U_Interface_NetVarSystem* Holder = Parent.Holder;
	FNetVarStoreSet* StoreSet = static_cast<UNetVarSystem*>(Holder)->StoreSet; // Holder +0x78
	FNetVarStore* Store = StoreSet->Tracker->Store;                            // ->+0x08 ->+0x58
	uint16 ParentIndex = 0;
	if (Parent.Id.Store == Store)
	{
		ParentIndex = Parent.Id.Local.Index;
	}
	FNetVarNodePtr Local = MoveTemp(Node);
	const FNetVarIndex NewIndex = Store->Data.LinkPendingNode(ParentIndex, Store->Data.AddPendingNode(Local).Value); // 0x144672d60, 0x14466d450
	Local.Reset(); // shipping: inlined `if (Local && Local->Type < GNetVarDestroyFns.Num()) GNetVarDestroyFns[Type](Local)` (null here)
	if (Parent.Id.Store != Store)
	{
		StoreSet->OnChildAdded(Parent.Id, FNetVarId(Store, FNetVarLocalId(1, NewIndex.Value))); // id built inline, 0x144651640
	}
	// Shipping builds the result in place and calls Holder->RefTracker->Register (0x144651880) directly (= RegisterRef 0x144651ef0 inlined);
	// the by-value Node (null after the move) is released on return.
	return FNetVarRef(Parent.Id, FNetVarId(Store, FNetVarLocalId(1, NewIndex.Value)), Holder, false);
}

// 0x144651880 (no bUnknown50 check here)
void FNetVarRefTracker::Register(const FNetVarId& ParentId, FNetVarRef& Ref)
{
	if (Ref.Id.Local.PoolSelect == 0)
	{
		return;
	}
	if (!Entries.Contains(Ref.Id)) // 0x14463fda0
	{
		if (!Entries.Contains(ParentId)) // 0x14463fda0
		{
			AddEntry(ParentId); // 0x14466b1a0
		}
		Entries.FindChecked(ParentId).NumChildren++; // no null check in shipping
		Entries.Add(Ref.Id, FNetVarRefTrackerEntry(ParentId)); // Emplace 0x14463f190
	}
	Entries.FindChecked(Ref.Id).Refs.Add(&Ref); // 0x140fd0f60
}

// 0x144675870 (ParentId is not read)
void FNetVarRefTracker::Unregister(const FNetVarId& ParentId, FNetVarRef& Ref)
{
	(void)ParentId;
	if (Ref.Id.Local.PoolSelect != 0 && !bUnknown50)
	{
		Entries.FindChecked(Ref.Id).Refs.Remove(&Ref); // 0x1411c8300; no null check in shipping
		ReleaseEntryIfUnused(Ref.Id); // 0x14467aaa0
		Ref.Holder = nullptr;
		Ref.Id = FNetVarId(); // 0x14464c330 (inlined)
	}
}

// 0x14466b1a0
void FNetVarRefTracker::AddEntry(const FNetVarId& Id)
{
	const FNetVarId ParentId = Id.GetParentId(false); // 0x1446666e0
	if (!Entries.Contains(ParentId))
	{
		AddEntry(ParentId);
	}
	Entries.Add(Id, FNetVarRefTrackerEntry(ParentId)); // Emplace 0x14463f190
	Entries.FindChecked(ParentId).NumChildren++; // no null check in shipping
}

// 0x14467aaa0
void FNetVarRefTracker::ReleaseEntryIfUnused(const FNetVarId& Id)
{
	// Shipping copies the whole entry (TSet copy 0x1412c80b0) and keeps using the copy's ParentId after the Remove.
	const FNetVarRefTrackerEntry Entry = Entries.FindChecked(Id);
	if (Entry.NumChildren == 0 && Entry.Refs.Num() == 0 && !(Id.Local.PoolSelect == 1 && Id.Local.Index == 0))
	{
		VisitEntries(Id); // 0x14467c900
		Entries.FindChecked(Entry.ParentId).NumChildren--; // no null check in shipping
		Entries.Remove(Id); // 0x144674230
		ReleaseEntryIfUnused(Entry.ParentId);
	}
}

// 0x14467c900: walks every entry of the map (begin/end set-bit iterators over Entries' allocation flags, 0x140fc4f50) with an empty body;
// Id is not read. Probably a check/log loop compiled out of Shipping; kept as the shipping call.
void FNetVarRefTracker::VisitEntries(const FNetVarId& Id)
{
	(void)Id;
	for (TMap<FNetVarId, FNetVarRefTrackerEntry>::TConstIterator It(Entries); It; ++It)
	{
	}
}

// 0x14465bef0 (decomp of this pass)
void FNetVarRefTracker::InvalidateRefs(const FNetVarId& ParentId, const FNetVarId& Id)
{
	(void)ParentId;
	FNetVarRefTrackerEntry* Entry = Entries.Find(Id); // probe 0x14463fda0 (miss -> return), then the same probe again for the entry
	if (!Entry)
	{
		return;
	}
	FNetVarRecord* Record = (Id.Local.PoolSelect == 0 ? Id.StoreData->Records0 : Id.StoreData->Records1).GetData()[Id.Local.Index];
	if (Record->IsObject()) // vslot 2, then again with the result unused
	{
		Record->IsObject();
	}
	for (FNetVarRef* Ref : Entry->Refs) // set-bit iteration
	{
		// Shipping first builds the ref's debug path here ("<parent path>.<node name>" through 0x144665f80, or the prefix 0x1480209B0 + name
		// for a child of the store root) and frees it unused.
		Ref->Id = FNetVarId(); // +0x20..+0x37: {0, ?, 0}, StoreData null, Store null
		Ref->Holder = nullptr; // +0x38: the ref no longer releases itself
	}
	Entry->Refs.Empty(); // inlined: elements freed, hash reset (HashSize back to 128 when larger)
	ReleaseEntryIfUnused(Id); // 0x14467aaa0 (tail call)
}

// 0x144670570
void FNetVarRefTracker::Unknown144670570(const FNetVarId& ParentId, const FNetVarId& ChildId)
{
	// (bin0 helper #12) Re-parents ChildId's tracker entry under ParentId (decomp scratchpad\bin0h8\j2.c, probes 0x14463fda0).
	if (!Entries.Contains(ChildId))
	{
		return;
	}
	if (!Entries.Contains(ParentId))
	{
		AddEntry(ParentId); // 0x14466b1a0
	}
	FNetVarRefTrackerEntry* NewParentEntry = Entries.Find(ParentId);
	FNetVarRefTrackerEntry* ChildEntry = Entries.Find(ChildId); // no null checks in shipping (both found above)
	for (FNetVarRef* Ref : ChildEntry->Refs) // set-bit iteration 0x140fc4f50
	{
		Ref->ParentId = ParentId;
	}
	FNetVarRefTrackerEntry* OldParentEntry = Entries.Find(ChildEntry->ParentId);
	++NewParentEntry->NumChildren;
	--OldParentEntry->NumChildren; // unchecked in shipping
	ChildEntry->ParentId = ParentId;
}

// 0x14466c150
void FNetVarRefTracker::Unknown14466C150(const FNetVarId& ParentA, const FNetVarId& ParentB, const FNetVarId& OldId, const FNetVarId& NewId)
{
	// (bin0 helper #13; decomp scratchpad\bin0h12\j2.c:563, pedis scratchpad\bin0h13\c150.asm: copy ctor 0x1412c80b0 on the entry's Refs at
	// pair +0x18, MoveRef args rdx = NewId, r8 = OldId, r9 = Ref at 0x14466c6ae..0x14466c6b7). ParentA / ParentB are not read.
	(void)ParentA;
	(void)ParentB;
	if (!Entries.Contains(OldId)) // probe 0x14463fda0
	{
		return;
	}
	if (!Entries.Contains(NewId))
	{
		AddEntry(NewId); // 0x14466b1a0
	}
	const TSet<FNetVarRef*> Refs = Entries.Find(OldId)->Refs; // copy (the loop body edits the original); unchecked lookup
	for (FNetVarRef* Ref : Refs)
	{
		if (!Ref->bSkipCache) // byte +0x42
		{
			MoveRef(NewId, OldId, Ref); // 0x144669270
		}
	}
	FNetVarRecord* Record = (OldId.Local.PoolSelect == 0 ? OldId.StoreData->Records0 : OldId.StoreData->Records1).GetData()[OldId.Local.Index];
	if (Record->IsObject()) // vslot 2
	{
		// vslots 2 and 3 with the results unused (0x14466c72e / 0x14466c737)
		Record->IsObject();
		static_cast<FNetVarObjectRecord*>(Record)->UnknownSlot3();
	}
}

// 0x144669270 (bin0 helper #13, pedis scratchpad\bin0h13\9270.asm)
void FNetVarRefTracker::MoveRef(const FNetVarId& NewId, const FNetVarId& OldId, FNetVarRef* Ref)
{
	Ref->Id = NewId;                          // +0x20
	Ref->ParentId = NewId.GetParentId(false); // 0x1446666e0 -> +0x08
	Entries.Find(OldId)->Refs.Remove(Ref);    // probe 0x14463fda0, Remove 0x1411c8300 (unchecked)
	Entries.Find(NewId)->Refs.Add(Ref);       // probe 0x14463fda0, Add 0x140fd0f60 (unchecked)
	ReleaseEntryIfUnused(OldId);              // tail jump 0x14467aaa0
}

// 0x144656970 (bin0 helper #13; decomp scratchpad\bin0h12\j2.c:1991). Like 0x144670570, but only refs without bSkipCache follow, and the old
// parent's entry is released when unused.
void FNetVarRefTracker::Unknown144656970(const FNetVarId& NewParentId, const FNetVarId& Id)
{
	if (!Entries.Contains(Id)) // probe 0x14463fda0
	{
		return;
	}
	if (!Entries.Contains(NewParentId))
	{
		AddEntry(NewParentId); // 0x14466b1a0
	}
	FNetVarRefTrackerEntry* NewParentEntry = Entries.Find(NewParentId); // no null checks in shipping
	FNetVarRefTrackerEntry* Entry = Entries.Find(Id);
	for (FNetVarRef* Ref : Entry->Refs) // set-bit iteration 0x140fc4f50
	{
		if (!Ref->bSkipCache) // byte +0x42
		{
			Ref->ParentId = NewParentId;
		}
	}
	const FNetVarId OldParentId = Entry->ParentId; // stack copy (value +0x50)
	++NewParentEntry->NumChildren;
	--Entries.Find(OldParentId)->NumChildren; // unchecked in shipping
	Entry->ParentId = NewParentId;
	ReleaseEntryIfUnused(OldParentId); // 0x14467aaa0
}

// 0x144667ad0 (bin0 helper #13; decomp scratchpad\bin0h13\j1.c:922): one id per ChildIds entry of this node's record, in the same pool
// (PoolSelect 1 when this id's is non-zero, else 0), same store. Byte +0x01 is left unset in shipping.
TArray<FNetVarId> FNetVarId::GetChildIds() const
{
	const uint8 ChildPool = Local.PoolSelect != 0 ? 1 : 0;
	FNetVarRecord* Record = (Local.PoolSelect == 0 ? StoreData->Records0 : StoreData->Records1).GetData()[Local.Index];
	Record->IsObject(); // vslot 2, result unused
	TArray<FNetVarId> Result;
	for (const uint16 ChildIndex : static_cast<FNetVarObjectRecord*>(Record)->ChildIds) // record +0x10
	{
		Result.Add(FNetVarId(Store, FNetVarLocalId(ChildPool, ChildIndex))); // StoreData = Store + 8
	}
	return Result;
}

// 0x14464b870
FNetVarSubscription::FNetVarSubscription(TUniquePtr<TDelegate<void()>> InDelegate, bool bInUnknown18, bool bInUnknown19)
	: bUnknown18(bInUnknown18)
	, bUnknown19(bInUnknown19)
{
	Delegate = MoveTemp(InDelegate); // move-assign (shipping compares &Delegate with &InDelegate first)
}

// 0x1446501b0 (scalar deleting dtor; the body is the TUniquePtr<TDelegate> member dtor)
FNetVarSubscription::~FNetVarSubscription()
{
}

// 0x1446539f0
void FNetVarSubscription::AddToList(FNetVarSubscriberList* InList)
{
	InList->Subscriptions.Add(this);
}

// 0x144675790
void FNetVarSubscription::RemoveFromList(FNetVarSubscriberList* InList)
{
	InList->Subscriptions.Remove(this);
}

// 0x14466a050 (Node is not read)
void FNetVarSubscription::Invoke(FNetworkedVariable* Node)
{
	Delegate->Execute();
}

// FNetVarSubscriptionRegistry::Register 0x144652bb0: NetVarSubscriptionRegistry.cpp (bin0 helper #9).

// 0x1446486a0 (base part 0x1446ab7b0: no void() delegate, flags clear)
FNetVarValueSubscription::FNetVarValueSubscription(TFunction<void(FNetworkedVariable*)> InCallback, uint8 InValueType)
	: FNetVarSubscription(nullptr, false, false)
	, Callback(MoveTemp(InCallback))
	, ValueType(InValueType)
{
}

// 0x144653900
void FNetVarValueSubscription::AddToList(FNetVarSubscriberList* InList)
{
	InList->ValueSubscriptions.Add(this);
}

// 0x144675670
void FNetVarValueSubscription::RemoveFromList(FNetVarSubscriberList* InList)
{
	InList->ValueSubscriptions.Remove(this);
}

// 0x14466a020
void FNetVarValueSubscription::Invoke(FNetworkedVariable* Node)
{
	if (Node->Type == ValueType) // node +0x18 vs +0x18
	{
		Callback(Node);
	}
}
