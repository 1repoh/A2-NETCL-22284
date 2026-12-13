// @reconstructed
// NetVars live-reference layer (section C, phase 1; bin0 helper #6, design by bin0 helper #4, approved by Theo 07:05/07:47).
// Plain native C++ (no reflection). Offsets are shipping offsets. None of these types contains an FName, so the size asserts are unconditional.
// All type names are INFERRED (no RTTI in the binary). FNetVarSubscriptionManager follows the shipping profiler string
// L"NetVars.SubscriptionManager::Internal_PropertyUpdate<%hs> (Calling User Code)" (0x148050840).
// Ref tracker (FNetVarRefTracker, 0x144651880 / 0x144675870) is reconstructed (bin0 helper #7). The store model (records, pools, pending maps,
// insert 0x144672d60 / link 0x14466d450, store set 0x144651640) lives in NetVarStore.h (bin0 helper #8). The subscription registry
// 0x144652bb0 is FNetVarSubscriptionRegistry::Register (NetVarSubscriptionRegistry.cpp).
#pragma once

#include "CoreMinimal.h"
#include "Templates/UniquePtr.h"
#include "Misc/Optional.h"
#include "NetworkedVariable.h"

class U_Interface_NetVarSystem;
class FNetVarStore;     // reached as Holder +0x78 -> +0x08 -> +0x58 (0x14463ba30 / 0x1446b2bd0); ctor 0x14464aa00 (Malloc 0x670)
class FNetVarStoreData; // the store sub-object at FNetVarStore +0x08 (FNetVarId::StoreData; this of 0x144672d60 / 0x14466d450)
class FNetVarStoreSet;  // UNetVarSystem +0x78 (NetVarStore.h)
class FNetVarRefTracker;
class FNetVarSubscription;
class FNetVarSubscriptionRegistry;
struct FNetVarRef;

// 4-byte local id. Copied as one dword by 0x14464c310.
struct FNetVarLocalId
{
	// Inlined everywhere (0x14464c330, UNetVarSystem ctor 0x14464c430): byte +0x00 and word +0x02 are zeroed, byte +0x01 is left uninitialized.
	FNetVarLocalId() : PoolSelect(0), Index(0) {}
	// Inlined in 0x144664a00 / 0x1446666e0: byte +0x00 and word +0x02 are written, byte +0x01 is left uninitialized.
	FNetVarLocalId(uint8 InPoolSelect, uint16 InIndex) : PoolSelect(InPoolSelect), Index(InIndex) {}

	uint8 PoolSelect;  // +0x00 0x144664a00: 0 -> record table StoreData+0x1B0, else +0x198 (AddChild/FindOrAddObject build ids with 1)
	uint8 Unknown01;   // +0x01 never written by the default construction; meaning unknown
	uint16 Index;      // +0x02 record index (FindChild 0x1446401d0 hashes it for the cache probe)
};

// Node id inside a store. Shipping sizeof 0x18.
struct NETVARS_API FNetVarId
{
	// 0x14464c330: Local = {0, ?, 0}, StoreData = nullptr, Store = nullptr.
	FNetVarId();
	// 0x14464c310 (this, Store, &Local): Local = *InLocal (dword), StoreData = &Store->Data (Store + 8), Store = InStore.
	FNetVarId(FNetVarStore* InStore, const FNetVarLocalId& InLocal);

	// 0x144664a00 (this, ret, Key by value): looks Key up in this node's record; unset if absent (+0x18 = 0).
	TOptional<FNetVarId> FindChildId(FName Key) const;
	// 0x144664bd0 (this, ret, Key by value): the store's child cache first (map copied, as in FindChild), then FindChildId.
	TOptional<FNetVarId> FindChildIdCached(FName Key) const;
	// 0x1446666e0 (this, ret, bool): the parent's id (override map first unless bSkipOverrides, then the parent-index map; root -> no store).
	FNetVarId GetParentId(bool bSkipOverrides) const;
	// 0x144665f80 (this, ret): the node path. Root children give "|Name", deeper nodes "<parent path>.Name" (inlined twice in 0x144652bb0).
	FString ToString() const;
	// (bin0 helper #12) 0x144667ad0 (this, ret): the ids of this node's children (called by 0x14466e4a0 on object records). Name INFERRED.
	// (bin0 helper #13) Real: ChildIds of the record, same pool kind and store.
	TArray<FNetVarId> GetChildIds() const;

	FNetVarLocalId Local;       // +0x00
	FNetVarStoreData* StoreData;  // +0x08 = &Store->Data (Store + 0x08)
	FNetVarStore* Store;          // +0x10 (AddChild compares Parent.Id.Store against the holder's store)
};

// Ref tracker map key equality. Comparator from the probe 0x14463fda0 (also inlined in 0x14466b1a0 / 0x1446743b0):
// byte +0x00 (PoolSelect), then word +0x02 (Index), then qword +0x10 (Store). Unknown01 and StoreData are NOT compared.
FORCEINLINE bool operator==(const FNetVarId& A, const FNetVarId& B)
{
	return A.Local.PoolSelect == B.Local.PoolSelect && A.Local.Index == B.Local.Index && A.Store == B.Store;
}

// Ref tracker map key hash (inlined in 0x144651880 / 0x144675870 / 0x14467aaa0 / 0x144674230 before the probe 0x14463fda0):
// inner = HashCombine(PoolSelect, Index) (A = byte +0x00, C = word +0x02); outer = HashCombine(PointerHash(Store) (+0x10 >> 4, Murmur finalizer), inner).
FORCEINLINE uint32 GetTypeHash(const FNetVarId& Id)
{
	return HashCombine(GetTypeHash(Id.Store), HashCombine(GetTypeHash(Id.Local.PoolSelect), GetTypeHash(Id.Local.Index)));
}

// FNetVarRecord / FNetVarObjectRecord / FNetVarChildCacheEntry / FNetVarStoreData / FNetVarStore / FNetVarStoreSet: see NetVarStore.h.

// (value-subscription helpers) Default leaf factories (0x1446a34e0 per type): the type's default value (NetworkedVariable.h globals), tracked.
template<typename TNode> FNetVarNodePtr NetVarMakeDefaultLeaf(const FName& Key);
template<> inline FNetVarNodePtr NetVarMakeDefaultLeaf<FNetworkedBool>(const FName& Key)
{
	FNetworkedBool* Node = new FNetworkedBool(Key, GNetVarDefaultBool);
	NetVarTrackBoolAllocation(Node); // 0x144647ed0
	return FNetVarNodePtr(Node);
}
template<> inline FNetVarNodePtr NetVarMakeDefaultLeaf<FNetworkedNumber>(const FName& Key)
{
	FNetworkedNumber* Node = new FNetworkedNumber(Key, GNetVarDefaultNumber);
	NetVarTrackNumberAllocation(Node); // 0x144647db0
	return FNetVarNodePtr(Node);
}
template<> inline FNetVarNodePtr NetVarMakeDefaultLeaf<FNetworkedString>(const FName& Key)
{
	FNetworkedString* Node = new FNetworkedString(Key, GNetVarDefaultString);
	NetVarTrackStringAllocation(Node); // 0x144647e40
	return FNetVarNodePtr(Node);
}

// Live reference to a node. Shipping sizeof 0x48; TOptional<FNetVarRef> is 0x50 (bIsSet +0x48: 0x144649450, 0x1446401d0).
// Every live ref is registered with its holder's ref tracker (Holder +0x28) and unregistered when it dies or is moved from.
struct NETVARS_API FNetVarRef
{
	// Inlined in UNetVarSystem's ctor 0x14464c430 (RootRef +0x150): bValid = 1, both ids = FNetVarId(nullptr store, {}) (StoreData = 8), rest 0.
	FNetVarRef();
	// 0x1446be270 (also inlined in TOptional<FNetVarRef>(FNetVarRef&&) 0x144649450)
	FNetVarRef(FNetVarRef&& Other);
	// Inlined in FindChild 0x1446401d0 (both paths): {1, ParentId, Id, Holder, 0, 0, bSkipCache}, then Holder->RegisterRef (no null check).
	FNetVarRef(const FNetVarId& InParentId, const FNetVarId& InId, U_Interface_NetVarSystem* InHolder, bool bInSkipCache);
	// Inlined everywhere (e.g. 0x145358380): if (Holder) Holder->ReleaseRef(ParentId, *this) (0x144675a60).
	~FNetVarRef();

	// (mc helper #59) 0x1446488b0 (7 callers, e.g. UModuleState 0x1446e89b0 for the watcher refs, TNetVarMapWatcher::Bind 0x1446fbd10):
	// bValid = 1, every field copied, then Holder->RefTracker->Register(ParentId, *this) (0x144651880 called directly, no null check).
	FNetVarRef(const FNetVarRef& Other);
	// Copy-assign: not observed in shipping.
	FNetVarRef& operator=(const FNetVarRef&) = delete;
	// Inlined in UNetVarSystem's ctor 0x14464c430 (0x14464c99e..0x14464cb8e, RootRef = temp). Unlike the move ctor it leaves Other registered
	// (Other's dtor releases it afterwards) and does not assign bValid. A copy-assign would compile identically; declared as move per the design.
	FNetVarRef& operator=(FNetVarRef&& Other);

	// 0x1446401d0. Callers pass Key by value (r8 = FName qword) and bSkipCache = false (r9 = 0).
	TOptional<FNetVarRef> FindChild(FName Key, bool bSkipCache = false) const;

	// 0x14463FE20. Same lookup as FindChild (cache probe, then FindChildId); the hit is emplaced into the optional (move ctor 0x1446487e0,
	// then bIsSet = 1) instead of being constructed through TOptional(FNetVarRef&&). Name INFERRED. Callers pass bSkipCache = false.
	TOptional<FNetVarRef> FindLeaf(FName Key, bool bSkipCache = false) const;

	// 0x1446b2bd0. MSVC ABI: rcx = return slot, rdx = Parent, r8 = &Key, so this is not a non-static member (it could equally be a ctor).
	static FNetVarRef FindOrAddObject(const FNetVarRef& Parent, const FName& Key);

	// 0x14463ba30. rcx = return slot, rdx = Parent, r8 = &Node (by-value unique pointer: the callee releases it at the end).
	static FNetVarRef AddChild(const FNetVarRef& Parent, FNetVarNodePtr Node);

	// (value-subscription helpers, 2026-12-06) Inlined leaf builder of the A2 config bindings (0x14542fda0 / 0x1446a0a80): FindLeaf(Key) hit ->
	// that ref; miss -> a fresh value node Key with the type's default value (0x1446a34e0) linked under Parent. Shipping links the new node
	// through the store's pending-insert path (0x1446d2d60 / 0x1446cd450 / 0x1446b1640 / 0x1446b1880); AddChild 0x14463ba30 is used here.
	template<typename TNode>
	static FNetVarRef FindOrAddLeaf(const FNetVarRef& Parent, const FName& Key)
	{
		TOptional<FNetVarRef> Leaf = Parent.FindLeaf(Key, false);
		if (Leaf.IsSet())
		{
			return FNetVarRef(MoveTemp(Leaf.GetValue()));
		}
		return AddChild(Parent, NetVarMakeDefaultLeaf<TNode>(Key));
	}

	// Header template; shipping instantiation for two keys: 0x145358380 (A2 module: UA2FeatureFlagSubsystem::BindToWorld 0x145379f90, AVRPawn).
	// 0x145358380: FindChild(Key) hit -> the next level inlined (FindChild(NextKey) hit -> move 0x1446be270, miss -> AddChild 0x14463ba30 with a
	// new object node); miss -> AddChild(Parent, new object node Key) (0x14464b970 / 0x144648020 / 0x14463ba30), then the out-of-line
	// FindOrAddObject 0x1446b2bd0 on it. The last level is the 2-arg overload above.
	template<typename... TKeys>
	static FNetVarRef FindOrAddObject(const FNetVarRef& Parent, const FName& Key, const FName& NextKey, const TKeys&... Rest)
	{
		TOptional<FNetVarRef> Child = Parent.FindChild(Key, false);
		if (Child.IsSet())
		{
			return FindOrAddObject(Child.GetValue(), NextKey, Rest...);
		}
		FNetVarNodePtr Node(new FNetworkedObject(Key)); // Malloc 0xA0 align 0x10 + ctor 0x14464b970 (null-checked new result)
		NetVarTrackObjectAllocation(Node.Get());        // 0x144648020
		FNetVarRef NewChild = AddChild(Parent, MoveTemp(Node)); // 0x14463ba30
		return FindOrAddObject(NewChild, NextKey, Rest...);
	}

	uint8 bValid;            // +0x00 always 1 in every ctor
	FNetVarId ParentId;      // +0x08 (passed to the tracker as the registration key)
	FNetVarId Id;            // +0x20 (subscriptions key on it: 0x145358dd0 passes &Ref+0x20)
	// +0x38 = the owning net var system. EVIDENCE: UNetVarSystem's ctor 0x14464c430 sets RootRef.Holder = this and registers through
	// *(this + 0x28). Refs call RegisterRef/ReleaseRef on it (U_Interface_NetVarSystem.h; Theo 2026-12-05: no separate holder type).
	U_Interface_NetVarSystem* Holder;
	uint8 Unknown40;         // +0x40 copied by the moves; 0 in AddChild/FindChild
	uint8 Unknown41;         // +0x41 copied by the moves; 1 for UNetVarSystem's root ref (0x14464c430)
	uint8 bSkipCache;        // +0x42 FindChild stores its 4th argument here; 1 for the root ref
};

// Value of FNetVarRefTracker::Entries. Shipping sizeof 0x70 (pair stride 0x90 = key 0x18 + value 0x70 + HashNextId/HashIndex).
// Built on the stack in 0x144651880 / 0x14466b1a0 as {empty set, ParentId, 0}.
struct FNetVarRefTrackerEntry
{
	explicit FNetVarRefTrackerEntry(const FNetVarId& InParentId)
		: ParentId(InParentId)
		, NumChildren(0)
	{
	}

	TSet<FNetVarRef*> Refs;   // +0x00 live refs on this node (element stride 16, PointerHash; Remove 0x1411c8300, Add 0x140fd0f60)
	FNetVarId ParentId;       // +0x50 the tracked parent node (pair +0x68)
	int32 NumChildren;        // +0x68 tracked children (pair +0x80): ++ in 0x144651880 / 0x14466b1a0, -- in 0x14467aaa0
};

// Tracks the live refs of one net var system (U_Interface_NetVarSystem +0x28). Shipping sizeof 0x60 (Malloc 0x60 in UNetVarSystem's ctor
// 0x14464c430; the map is built there by 0x144649060, +0x50 = 0, +0x58 = new FNetVarStore (0x14464aa00)).
class NETVARS_API FNetVarRefTracker
{
public:
	// 0x144651880
	void Register(const FNetVarId& ParentId, FNetVarRef& Ref);
	// 0x144675870 (ParentId is not read)
	void Unregister(const FNetVarId& ParentId, FNetVarRef& Ref);

	// 0x14466b1a0: adds an entry for Id (and, recursively, for its untracked ancestors).
	void AddEntry(const FNetVarId& Id);
	// 0x14467aaa0: removes Id's entry when it has no refs and no children (never the root {1, 0}), then recurses on its parent.
	void ReleaseEntryIfUnused(const FNetVarId& Id);
	// 0x14467c900: shipping body is an empty iteration over Entries; Id is not read.
	void VisitEntries(const FNetVarId& Id);
	// 0x144670570 (this, &ParentId, &ChildId), called by FNetVarStoreSet::OnChildAdded 0x144651640. (bin0 helper #12) Re-parents ChildId's
	// entry (if tracked) under ParentId: AddEntry(ParentId) if missing, every ref's ParentId = ParentId, NumChildren moved, entry ParentId set.
	// Name kept (INFERRED role: ReparentEntry) so the public API stays stable.
	void Unknown144670570(const FNetVarId& ParentId, const FNetVarId& ChildId);
	// (bin0 helper #12) 0x14466c150 (this, &ParentA, &ParentB, &OldId, &NewId), called by FNetVarStoreSet::SwitchActiveChild 0x14466e740.
	// (bin0 helper #13) Real: when OldId is tracked, every ref on it without bSkipCache moves to NewId (MoveRef 0x144669270). ParentA/B unused.
	void Unknown14466C150(const FNetVarId& ParentA, const FNetVarId& ParentB, const FNetVarId& OldId, const FNetVarId& NewId);
	// (bin0 helper #13) 0x144669270 (this, &NewId, &OldId, Ref): Ref->Id = NewId, Ref->ParentId = NewId's parent, Ref moves from OldId's entry
	// to NewId's (both unchecked), then ReleaseEntryIfUnused(OldId) (tail jump 0x14467aaa0). Name INFERRED.
	void MoveRef(const FNetVarId& NewId, const FNetVarId& OldId, FNetVarRef* Ref);
	// (bin0 helper #12) 0x144656970 (this, &NewParentId, &Id), called by SwitchActiveChild 0x14466e740 and 0x144669890.
	// (bin0 helper #13) Real: re-parents Id's entry (refs without bSkipCache follow), then ReleaseEntryIfUnused(old parent).
	void Unknown144656970(const FNetVarId& NewParentId, const FNetVarId& Id);
	// 0x14465bef0 (this, &ParentId (not read), &Id), called by FNetVarStoreSet::DetachChild 0x14466f659: when Id is tracked, every ref on it is
	// cut loose (Id reset to the empty id, Holder cleared, so its dtor releases nothing), the ref set is emptied, then ReleaseEntryIfUnused(Id).
	// Name INFERRED.
	void InvalidateRefs(const FNetVarId& ParentId, const FNetVarId& Id);

	TMap<FNetVarId, FNetVarRefTrackerEntry> Entries;   // +0x00
	uint8 bUnknown50;                                   // +0x50 Unregister (and the inlined release in 0x14464c430) does nothing while set; Register ignores it
	uint8 Unknown51[0x07];                              // +0x51
	FNetVarStore* Store;                                // +0x58
};

// Subscriber list, registry, context and manager: NetVarSubscriptionRegistry.h (bin0 helper #9).
struct FNetVarSubscriberList;
class FNetVarSubscriptionManager;
struct FNetVarSubscriptionContext;

// Heap subscription node. Shipping sizeof 0x20 (deleting dtor 0x1446501b0 frees 0x20). vtable 0x148020FD8, 4 slots.
class NETVARS_API FNetVarSubscription
{
public:
	// 0x14464b870 (InDelegate by value: the callee destroys the moved-from parameter)
	FNetVarSubscription(TUniquePtr<TDelegate<void()>> InDelegate, bool bInUnknown18, bool bInUnknown19);
	// slot 0, 0x1446501b0: destroys the owned delegate (TDelegate dtor + 16-byte free)
	virtual ~FNetVarSubscription();
	// slot 1, 0x1446539f0: List->Subscriptions.Add(this)
	virtual void AddToList(FNetVarSubscriberList* InList);
	// slot 2, 0x144675790: List->Subscriptions.Remove(this)
	virtual void RemoveFromList(FNetVarSubscriberList* InList);
	// slot 3, 0x14466a050: Delegate->Execute() (no bound check in shipping; Node is not read). Callers 0x1446704f0 / 0x14470dd00 pass rdx = node.
	virtual void Invoke(FNetworkedVariable* Node);

	FNetVarSubscriberList* List = nullptr;           // +0x08 zeroed by the ctor, set by the registry 0x144652bb0 (the list it was added to)
	TUniquePtr<TDelegate<void()>> Delegate;          // +0x10 heap TDelegate<void()> (16 bytes)
	bool bUnknown18;                                 // +0x18 (Subscribe passes true)
	bool bUnknown19;                                 // +0x19 (Subscribe passes true)
};

// Returned by the registry 0x144652bb0. Shipping sizeof 0x20 = UA2FeatureFlagSubsystem +0xF8..+0x117 (BindToWorld 0x145379f90 copies
// the qword and int32 and moves the FString). Member types from 0x144652bb0's epilogue: {registry this, int32, FString}.
struct FNetVarSubscriptionHandle
{
	FNetVarSubscriptionRegistry* Registry;  // +0x00 = the registry that issued it
	int32 SubscriptionId;                   // +0x08
	// +0x10 the node path (FNetVarId::ToString 0x144665f80; INFERRED role). Default FString("") (ANSI): UA2FeatureFlagSubsystem's ctor
	// 0x1452e1b30 builds +0x108 from the empty ANSI literal 0x14733bb60 and leaves +0xF8/+0x100 unwritten; Register 0x144652bb0 also starts from "".
	FString DebugName = "";
};

static_assert(sizeof(FNetVarLocalId) == 0x4, "shipping: copied as one dword (0x14464c310)");
static_assert(sizeof(FNetVarId) == 0x18, "shipping sizeof 0x18");
static_assert(sizeof(FNetVarRef) == 0x48, "shipping sizeof 0x48");
static_assert(sizeof(TOptional<FNetVarId>) == 0x20, "shipping: bIsSet at +0x18 (0x144664a00)");
static_assert(STRUCT_OFFSET(FNetVarRef, Holder) == 0x38, "shipping +0x38");
static_assert(STRUCT_OFFSET(FNetVarRef, bSkipCache) == 0x42, "shipping +0x42");
static_assert(sizeof(TOptional<FNetVarRef>) == 0x50, "shipping: bIsSet at +0x48");
static_assert(sizeof(FNetVarRefTrackerEntry) == 0x70 && STRUCT_OFFSET(FNetVarRefTrackerEntry, ParentId) == 0x50
	&& STRUCT_OFFSET(FNetVarRefTrackerEntry, NumChildren) == 0x68, "shipping entry layout (0x144651880 / 0x14467aaa0)");
static_assert(sizeof(TPair<FNetVarId, FNetVarRefTrackerEntry>) == 0x88, "shipping: value at pair +0x18, pair stride 0x90 with the hash links");
static_assert(sizeof(FNetVarRefTracker) == 0x60 && STRUCT_OFFSET(FNetVarRefTracker, bUnknown50) == 0x50
	&& STRUCT_OFFSET(FNetVarRefTracker, Store) == 0x58, "shipping tracker layout (Malloc 0x60 in 0x14464c430)");
static_assert(sizeof(FNetVarSubscription) == 0x20, "shipping sizeof 0x20");
static_assert(sizeof(FNetVarSubscriptionHandle) == 0x20, "shipping sizeof 0x20 (UA2FeatureFlagSubsystem +0xF8..+0x117)");
