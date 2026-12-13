// NOTE(Theo): NOT COMPLETE - unmarked 14:2x; Do NOT regen. (mc helper #48, 16:5x) Still open: the ApplyAdds parent-factory branch (no known
// NOTE:   node type has the slot-2 factory), header layout unknowns (delegate signatures, +0x1D0 writer, PendingBatches enqueue site).
// NOTE: bin0 helper #8: explicit native layout of UNetVarSystem with static_asserts (Theo 09:18).
// NOTE: bin0 helper #10: the ctor 0x14464c430 is reconstructed: the "Default" store instance (+0x88, FNetVarStoreInstance 0x98) with its own
// NOTE:   store, the store set (+0x78) with the ref tracker and the tracker's store (Unknown00 = -1), RefTracker (+0x28), both stores in the set,
// NOTE:   the root ref (+0x150: {1,0} of the default store, Holder = this, registered), the instance registration (+0x90/+0xA0/+0xF0/+0x140),
// NOTE:   the subscription registry (+0x80, Owner = this) and the subscription manager (+0x30, Context = this).
// NOTE: This pass: BeginDestroy 0x144655fa0 (native teardown, +0x198 deleted there), LoadJsonFileIntoRoot 0x14466aa70, FlushValueUpdates
// NOTE:   0x144671fe0; delegate signatures settled as void() (parameterless Broadcast 0x140fda4b0). The dtor 0x144650fb0 is member teardown.
// NOTE: gm helper #1: CreateEndpoint 0x144668680 + endpoint pointers +0x198/+0x1A0/+0x1A8 (types in NetVarEndpoint.h). Left: the byte +0x38.
// NOTE: bin0 helper #14: ApplyMessages 0x144654780 (sort by store priority 0x14464f860, kind split, both validations with the shipping logs,
// NOTE:   removals / adds / value updates, FlushDirty), SetReady 0x144654500 (drains PendingBatches +0x1B0, now a TQueue<TUniquePtr<FNetVarBatch>>;
// NOTE:   +0x1C8 is a TUniquePtr<FNetVarBatch>), FNetVarStoreInstance::ApplyAdds 0x144652890. Left: the PendingBatches Enqueue site.
// NOTE: bin0 helper #14: LOCAL COMMIT found = Commit 0x1446716c0 (BeginBatch 0x1446566a0, per-store CollectChanges 0x144657620,
// NOTE:   server applies its own batch via ApplyMessages, then Endpoint->SendBatch). +0x1C0 bInBatch, +0x1C8 CurrentBatch, +0x1D0 asserted.
// NOTE: mc helper #29: applied bin0 #14's staged batch work (unchanged) and added LoadJsonFileIntoRef 0x14466a540 (JSON file -> pending children
// NOTE:   of a ref, then Commit).
// NOTE: mc helper #39: LoadJsonFileIntoRef now calls QueuePendingAdd 0x14467cca0; ApplyMessages' removals call RemoveNode 0x1446695a0 and
// NOTE:   PurgeRemovedLists 0x1446713d0 (bin0 #14's staged proposals, applied). CollectChanges 0x144657620 real (takes the Id, as shipping:
// NOTE:   &Root + 0x20): add/remove ops with cloned nodes (clone table 0x14957CD10, NetworkedVariable.cpp) for instance stores, direct link /
// NOTE:   RemoveNode for the tracker's store. ApplyAdds 0x144652890 node build real except the parent-factory branch (NOTE in place: unreachable
// NOTE:   with every known node type, see there).
// NOTE: mc helper #48: CollectValueUpdates 0x1446719e0 real (pending replacements -> one kind-0 op: per replacement the node is taken out of
// NOTE:   the pending pool, its value written (0x144662cc0) and its name sent; commits itself when no batch is open). The parent-factory branch
// NOTE:   stays open: no node vtable of the 10 known types (8 base + prefab 0x14804fc30 + its metadata 0x14804fc10) has a slot 2.
#include "UNetVarSystem.h"
#include "NetVarStore.h"
#include "NetVarSubscriptionRegistry.h"
#include "NetVarEndpoint.h"
#include "Algo/Sort.h"
#include "NetVarJsonEncoder.h"
#include "Serialization/MemoryWriter.h"
#include "Serialization/MemoryReader.h" // (mc helper #52) ApplySnapshot

#if !WITH_CASE_PRESERVING_NAME
static_assert(STRUCT_OFFSET(UNetVarSystem, Unknown40) == 0x40, "shipping +0x40 (ctor 0x14464c430)");
static_assert(STRUCT_OFFSET(UNetVarSystem, bIsReady) == 0x41, "shipping +0x41 (0x14466a430)");
static_assert(STRUCT_OFFSET(UNetVarSystem, Unknown48) == 0x48, "shipping delegate +0x48 (ctor 0x14464c430, dtor 0x144650fb0)");
#endif
// Non-shipping builds enable the delegate race detector (UE_DETECT_DELEGATES_RACE_CONDITIONS = ENABLE_MT_DETECTOR), which makes every
// TMulticastDelegate larger than shipping's 0x18; everything after the first delegate is therefore checked only with the shipping delegate size.
#if !WITH_CASE_PRESERVING_NAME && !UE_DETECT_DELEGATES_RACE_CONDITIONS
static_assert(STRUCT_OFFSET(UNetVarSystem, Unknown60) == 0x60, "shipping delegate +0x60 (ctor 0x14464c430, dtor 0x144650fb0)");
static_assert(STRUCT_OFFSET(UNetVarSystem, StoreSet) == 0x78, "shipping +0x78 (0x1446b2bd0, 0x14463ba30)");
static_assert(STRUCT_OFFSET(UNetVarSystem, SubscriptionRegistry) == 0x80, "shipping +0x80 (0x14464c430, Subscribe 0x145358dd0)");
static_assert(STRUCT_OFFSET(UNetVarSystem, DefaultInstance) == 0x88, "shipping +0x88 (0x14464c430, BeginDestroy 0x144655fa0)");
static_assert(STRUCT_OFFSET(UNetVarSystem, Instances) == 0x90 && STRUCT_OFFSET(UNetVarSystem, InstancesByName) == 0xA0
	&& STRUCT_OFFSET(UNetVarSystem, InstancesById) == 0xF0 && STRUCT_OFFSET(UNetVarSystem, InstanceStores) == 0x140,
	"shipping instance tables (0x14464c430, dtor 0x144650fb0)");
static_assert(STRUCT_OFFSET(UNetVarSystem, RootRef) == 0x150, "shipping +0x150 (0x1411918e0)");
static_assert(STRUCT_OFFSET(UNetVarSystem, Endpoint) == 0x198 && STRUCT_OFFSET(UNetVarSystem, ServerEndpoint) == 0x1A0
	&& STRUCT_OFFSET(UNetVarSystem, ClientEndpoint) == 0x1A8 && STRUCT_OFFSET(UNetVarSystem, PendingBatches) == 0x1B0
	&& STRUCT_OFFSET(UNetVarSystem, bInBatch) == 0x1C0 && STRUCT_OFFSET(UNetVarSystem, CurrentBatch) == 0x1C8
	&& STRUCT_OFFSET(UNetVarSystem, Unknown1D0) == 0x1D0, "shipping +0x198 / +0x1B0 / +0x1C0 / +0x1C8 / +0x1D0");
static_assert(sizeof(UNetVarSystem) == 0x1E0, "shipping size 0x1E0 (reflection.json)");
#endif
static_assert(STRUCT_OFFSET(FNetVarStoreInstance, Name) == 0x08 && STRUCT_OFFSET(FNetVarStoreInstance, Id) == 0x18
	&& STRUCT_OFFSET(FNetVarStoreInstance, Store) == 0x20 && STRUCT_OFFSET(FNetVarStoreInstance, bRegistered) == 0x28
	&& STRUCT_OFFSET(FNetVarStoreInstance, Unknown2C) == 0x2C && STRUCT_OFFSET(FNetVarStoreInstance, Unknown30) == 0x30
	&& STRUCT_OFFSET(FNetVarStoreInstance, Unknown34) == 0x34 && STRUCT_OFFSET(FNetVarStoreInstance, Unknown38) == 0x38
	&& STRUCT_OFFSET(FNetVarStoreInstance, System) == 0x40 && STRUCT_OFFSET(FNetVarStoreInstance, OnReady) == 0x50,
	"shipping instance layout up to the delegate (0x14464c430, 0x144655fa0)");
#if !UE_DETECT_DELEGATES_RACE_CONDITIONS
static_assert(sizeof(TMulticastDelegate<void()>) == 0x18, "shipping: delegate {TArray, threshold, lock count}");
static_assert(sizeof(FNetVarStoreInstance) == 0x98, "shipping: Malloc 0x98 in 0x14464c430, Free 0x98 in 0x144655fa0");
static_assert(STRUCT_OFFSET(FNetVarStoreInstance, Unknown68) == 0x68 && STRUCT_OFFSET(FNetVarStoreInstance, Unknown78) == 0x78
	&& STRUCT_OFFSET(FNetVarStoreInstance, Unknown88) == 0x88, "shipping instance layout after the delegate (0x14464c430, 0x144655fa0)");
#endif

// Inlined in 0x14464c430 (0x14464c5f0..0x14464c6b0).
FNetVarStoreInstance::FNetVarStoreInstance()
	: Name("") // FString from the empty ANSI literal 0x14733bb60
{
	Store = new FNetVarStore(); // Malloc 0x670 + 0x14464aa00
	Store->Data.Instance = this; // store +0x5A0; stored even when the allocation failed (no null check)
}

// 0x14464c430
UNetVarSystem::UNetVarSystem()
{
	DefaultInstance = new FNetVarStoreInstance();
	DefaultInstance->Store->Data.bUnknown5C2 = 1; // store +0x5CA (0x14464aa00 already set it)
	DefaultInstance->Unknown38 = 1;
	DefaultInstance->Name = FString("Default"); // ANSI literal 0x147380128, move-assigned
	DefaultInstance->System = this;

	// Malloc 0x60: the set, its ref tracker and the tracker's store (FNetVarStoreSet ctor, NetVarStore.cpp).
	StoreSet = new FNetVarStoreSet(this);
	RefTracker = StoreSet->Tracker; // U_Interface_NetVarSystem +0x28
	StoreSet->Stores.Add(StoreSet->Tracker->Store);   // 0x140fd0f60
	StoreSet->Stores.Add(DefaultInstance->Store);     // 0x140fd0f60

	// Root ref = node {1, 0} of the default instance's store. The temp is built with the inlined 4-arg ctor (registered through
	// RefTracker 0x144651880), then move-assigned into RootRef (inlined, 0x14464c99e..0x14464cb8e) and released by its dtor (0x144675870).
	{
		const FNetVarId RootId(DefaultInstance->Store, FNetVarLocalId(1, 0));
		FNetVarRef Root(RootId.GetParentId(false), RootId, this, true); // 0x1446666e0
		Root.Unknown41 = 1; // shipping temp holds word 0x0100 at +0x40 (Unknown40 = 0, Unknown41 = 1)
		RootRef = MoveTemp(Root);
	}

	// Instance registration (inlined; no out-of-line copy located): skipped when the instance's store is already registered.
	FNetVarStoreInstance* Instance = DefaultInstance;
	Instance->System = this;
	if (!InstanceStores.Contains(Instance->Store)) // linear search over +0x140
	{
		Instances.Add(Instance);
		if (!Instance->Name.IsEmpty()) // Num > 1
		{
			InstancesByName.Add(Instance->Name, Instance); // 0x14117e7f0
		}
		InstancesById.Add(Instance->Id, Instance); // inlined (duplicate probe 0x1437aebc0)
		InstanceStores.Add(Instance->Store);
		Instance->bRegistered = 1;
	}

	// Malloc 0x178 + memset 0x178 + the TSet inits = value-initialization of the registry.
	SubscriptionRegistry = new FNetVarSubscriptionRegistry();
	SubscriptionRegistry->Owner = this; // registry +0xA8 (no null check)
	// Malloc 8: {Context = this}. U_Interface_NetVarSystem +0x30.
	SubscriptionManager = new FNetVarSubscriptionManager{ this };
}

// 0x144668680 (gm helper #1)
void UNetVarSystem::CreateEndpoint(bool bServer)
{
	if (bServer)
	{
		ServerEndpoint = new FNetVarServerEndpoint(); // Malloc 0xE0 + memset 0xE0 (value-initialization), vtable 0x148023930
		Endpoint = ServerEndpoint;
		Endpoint->System = this;
		Unknown40 = 1;               // 0x14466876f
		bIsServer = bServer;         // 0x144668773 (byte store, after +0x40)
	}
	else
	{
		ClientEndpoint = new FNetVarClientEndpoint(); // Malloc 0x78, zeroed field by field, vtable 0x1480238B8
		Endpoint = ClientEndpoint;
		Endpoint->System = this;
		bIsServer = bServer;         // 0x144668801 (byte store, before +0x40 in this branch)
		Unknown40 = 1;               // 0x14466880a
	}
}

// (bin0 helper #14) 0x144648610 (StoreData, Index, &Context {System, &Set}): a recursive local of ApplyMessages. Adds Index and, for an object
// record, every child index (recursively) to the removal set. The record is dereferenced without a null check (as shipping).
static void NetVarCollectRemovedIndices(FNetVarStoreData& Data, uint16 Index, TSet<uint16>& Removed)
{
	Removed.Add(Index); // 0x14463d670
	FNetVarRecord* Record = Data.Records1.GetData()[Index]; // StoreData +0x198
	if (Record->IsObject())
	{
		Record->IsObject(); // called again, result unused (0x14464865e)
		for (uint16 Child : static_cast<FNetVarObjectRecord*>(Record)->ChildIds)
		{
			NetVarCollectRemovedIndices(Data, Child, Removed);
		}
	}
}

// 0x144654780 (bin0 helper #14; decomp scratchpad\bin0h14\j1.c:1, log records 0x148023AE8 / C68 / DE8 / E28 / FB8)
void UNetVarSystem::ApplyMessages(TUniquePtr<FNetVarBatch>& Batch)
{
	if (!bIsReady || Batch->Ops.Num() == 0)
	{
		return;
	}

	// 0x144642300 = Algo::Sort internals; predicate 0x14464f860: ascending store priority (FNetVarStore::Unknown00, int32 `<`) of the op's instance.
	Algo::Sort(Batch->Ops, [this](const TUniquePtr<FNetVarOp>& A, const TUniquePtr<FNetVarOp>& B)
	{
		return (*InstancesById.Find(A->InstanceId))->Store->Unknown00 < (*InstancesById.Find(B->InstanceId))->Store->Unknown00;
	});

	// The ops are split by kind into three local owning arrays that alias Batch->Ops; every element is released (nulled, not deleted) once
	// handled, so the arrays' own teardown (which deletes non-null elements) frees nothing and the batch keeps ownership.
	TArray<TUniquePtr<FNetVarRemoveOp>> RemoveOps;    // kind 2 (rsp+0x38 in shipping, v100)
	TArray<TUniquePtr<FNetVarAddOp>> AddOps;          // kind 1 (v98)
	TArray<TUniquePtr<FNetVarValueUpdateOp>> ValueOps; // kind 0 (v104)
	for (const TUniquePtr<FNetVarOp>& Op : Batch->Ops)
	{
		switch (Op->Kind)
		{
		case 0: ValueOps.Emplace(static_cast<FNetVarValueUpdateOp*>(Op.Get())); break;
		case 1: AddOps.Emplace(static_cast<FNetVarAddOp*>(Op.Get())); break;
		case 2: RemoveOps.Emplace(static_cast<FNetVarRemoveOp*>(Op.Get())); break;
		default: break;
		}
	}

	bool bValid = true;
	TSet<uint16> Removed;
	// Validation 1: every removed node exists; collect it and its subtree.
	for (const TUniquePtr<FNetVarRemoveOp>& Op : RemoveOps)
	{
		FNetVarStoreInstance* Instance = *InstancesById.Find(Op->InstanceId);
		for (uint16 Index : Op->Indices)
		{
			FNetVarStoreData& Data = Instance->Store->Data;
			FNetVarRecord* Record = Data.Records1.GetData()[Index];
			Removed.Add(Index); // 0x14463d670
			FNetVarRecord* Same = Data.Records1.GetData()[Index]; // re-read (StoreData +0x198 == Store +0x1A0); no null check before the vcall
			if (Same->IsObject())
			{
				Same->IsObject(); // result unused
				for (uint16 Child : static_cast<FNetVarObjectRecord*>(Same)->ChildIds)
				{
					NetVarCollectRemovedIndices(Data, Child, Removed); // 0x144648610
				}
			}
			if (!Record)
			{
				UE_LOG(LogTemp, Error, TEXT("Something massive has gone wrong, The parent property thats being removed does not exist. Skipping processing this transaction, Things are likely to catastrophicly fail"));
				bValid = false;
			}
		}
	}
	// Validation 2: every added node's parent exists and is not being removed.
	for (const TUniquePtr<FNetVarAddOp>& Op : AddOps)
	{
		FNetVarStoreInstance* Instance = *InstancesById.Find(Op->InstanceId);
		for (const FNetVarAddEntry& Entry : Op->Entries)
		{
			FNetVarStoreInstance* ParentInstance = *Instance->System->InstancesByName.Find(Entry.InstanceName); // 0x140fbcf20 + 0x1410023d0
			if (!ParentInstance->Store->Data.Records1.GetData()[Entry.ParentIndex])
			{
				UE_LOG(LogTemp, Error, TEXT("Something massive has gone wrong, The parent property thats being added too does not exist. Skipping processing this transaction, Things are likely to catastrophicly fail"));
				UE_LOG(LogTemp, Error, TEXT("ParentPath: %s"), *Entry.ParentPath);
				bValid = false;
			}
			if (Removed.Num() != 0 && Removed.Contains(Entry.ParentIndex))
			{
				UE_LOG(LogTemp, Error, TEXT("Something massive has gone wrong, The parent property thats being added too is about to be deleted. Skipping processing this transaction, Things are likely to catastrophicly fail"));
				UE_LOG(LogTemp, Error, TEXT("ParentPath: %s"), *Entry.ParentPath);
				bValid = false;
			}
		}
	}

	if (bValid)
	{
		// Removals (0x144654d50..0x144654e2f).
		for (TUniquePtr<FNetVarRemoveOp>& Op : RemoveOps)
		{
			FNetVarStoreInstance* Instance = *InstancesById.Find(Op->InstanceId);
			for (uint16 Index : Op->Indices)
			{
				FNetVarStoreSet* Set = Instance->System->StoreSet;                    // instance +0x40 -> system +0x78
				const FNetVarId Id(Instance->Store, FNetVarLocalId(1, Index));
				const FNetVarId ParentId = Id.GetParentId(false);                    // 0x1446666e0
				Set->RemoveNode(ParentId, Id, true);                     // 0x1446695a0
				Set->System->SubscriptionRegistry->PurgeRemovedLists(); // 0x1446713d0 (set +0x00 -> system +0x80)
			}
			(void)Op.Release(); // nulled, not deleted (the batch still owns the op)
		}
		// Adds.
		for (TUniquePtr<FNetVarAddOp>& Op : AddOps)
		{
			(*InstancesById.Find(Op->InstanceId))->ApplyAdds(*Op); // 0x144652890
			(void)Op.Release(); // nulled, not deleted (the batch still owns the op)
		}
		// Value updates.
		for (TUniquePtr<FNetVarValueUpdateOp>& Op : ValueOps)
		{
			NetVarApplyValueUpdates(*InstancesById.Find(Op->InstanceId), Op->Updates); // 0x14467c580
			(void)Op.Release(); // nulled, not deleted (the batch still owns the op)
		}
	}
	else
	{
		for (TUniquePtr<FNetVarRemoveOp>& Op : RemoveOps)
		{
			(void)Op.Release(); // nulled, not deleted (the batch still owns the op)
		}
		for (TUniquePtr<FNetVarAddOp>& Op : AddOps)
		{
			(void)Op.Release(); // nulled, not deleted (the batch still owns the op)
		}
		for (TUniquePtr<FNetVarValueUpdateOp>& Op : ValueOps)
		{
			(void)Op.Release(); // nulled, not deleted (the batch still owns the op)
		}
	}
	SubscriptionRegistry->FlushDirty(); // 0x144662fa0 (+0x80)
}

// 0x144654500 (bin0 helper #14; decomp ida_results\091813_8492_01de5e.c:1043)
void UNetVarSystem::SetReady()
{
	SubscriptionRegistry->FlushDirty(); // 0x144662fa0
	if (!bIsReady)
	{
		bIsReady = true;
		while (!PendingBatches.IsEmpty()) // Tail->NextNode
		{
			TUniquePtr<FNetVarBatch> Batch;
			PendingBatches.Dequeue(Batch); // inlined (move out, Tail = Popped, Item = {}, delete the old tail)
			ApplyMessages(Batch);
		}
		bIsReady = true;
		Unknown48.Broadcast(); // 0x140fda4b0 (+0x48)
		Unknown60.Broadcast(); // 0x140fda4b0 (+0x60)
	}
}

// 0x144648490 (mc helper #52; decomp scratchpad\mc52\e1.c:408): depth-first walk of the linked records from Index (children in ChildIds order).
// Each index that is not the expected next one closes a run {NextIndex, Index - NextIndex} of unused indices. Shipping passes the two
// references as one capture block (rdx = &{&NextIndex, &Out}). Name INFERRED.
static void NetVarCollectIndexGaps(FNetVarStoreData& Data, uint16 Index, uint16& NextIndex, TArray<FNetVarMessage3Entry>& Out)
{
	if (Index == NextIndex)
	{
		NextIndex = Index + 1;
	}
	else
	{
		FNetVarMessage3Entry Gap;
		Gap.Unknown00 = NextIndex;
		Gap.Unknown04 = Index - NextIndex;
		Out.Add(Gap); // 0x140fcc800 growth
		NextIndex = Index + 1;
	}
	FNetVarRecord* Record = Data.Records1.GetData()[Index]; // +0x198
	if (Record->IsObject()) // vslot 2
	{
		Record->IsObject(); // vslot 2 again, result unused
		for (uint16 ChildIndex : static_cast<FNetVarObjectRecord*>(Record)->ChildIds) // +0x10
		{
			NetVarCollectIndexGaps(Data, ChildIndex, NextIndex, Out);
		}
	}
}

// 0x144666b70 (mc helper #52; decomp scratchpad\mc52\c1.c:858)
TUniquePtr<FNetVarMessage> FNetVarStoreInstance::MakeSnapshotMessage()
{
	FNetVarMessage3* Msg = new FNetVarMessage3(); // Malloc 0x40, vtable 0x1480238A8
	FMemoryWriter Writer(Msg->Unknown30);         // +0x30
	TArray<FNetVarSnapshotOverride> Overrides;
	for (const TPair<uint16, FNetVarId>& Pair : Store->Data.ParentOverrides) // store +0x550
	{
		FNetVarSnapshotOverride Entry;
		Entry.ChildIndex = Pair.Key;
		Entry.InstanceName = FStringView(Pair.Value.Store->Data.Instance->Name); // range assign 0x140fc1250 (store +0x5A0 -> instance +0x08)
		Entry.TargetIndex = Pair.Value.Local.Index;
		Overrides.Add(Entry); // copy (0x140fcc760 growth); the temp is freed
	}
	Writer << Overrides;                  // 0x144643be0
	Msg->Unknown10 = Id;                  // +0x18
	Msg->Unknown18 = (int64)Unknown2C;    // +0x2C, sign-extended
	uint16 NextIndex = 0;
	NetVarCollectIndexGaps(Store->Data, 0, NextIndex, Msg->Unknown20); // 0x144648490 from the root
	NetVarSerializeNode(Writer, Store->Data.Records1.GetData()[0]->Node); // 0x1446628d0, the root record's node
	return TUniquePtr<FNetVarMessage>(Msg);
}

// 0x144672820 (mc helper #52; decomp scratchpad\mc52\c1.c:1110)
void FNetVarStoreInstance::ApplySnapshot(const TUniquePtr<FNetVarMessage>& Msg)
{
	if (!bRegistered) // +0x28
	{
		return;
	}
	FNetVarMessage3* Snapshot = static_cast<FNetVarMessage3*>(Msg.Get());
	FMemoryReader Reader(Snapshot->Unknown30); // +0x30
	TArray<FNetVarSnapshotOverride> Overrides;
	Reader << Overrides;                                  // 0x144643be0
	FNetVarNodePtr Root = NetVarDeserializeNode(Reader);  // 0x14465b360
	Store->Data.LoadSnapshot(Snapshot->Unknown20, Root);  // 0x144655cf0 (the run array is passed by value: copied first)
	const FNetVarId RootId(Store, FNetVarLocalId(1, 0));  // built inline
	for (const FNetVarId& ChildId : RootId.GetChildIds()) // 0x144667ad0
	{
		System->StoreSet->AttachChild(RootId, ChildId);   // +0x40 -> +0x78, 0x14466e5a0
	}
	for (FNetVarSnapshotOverride Entry : Overrides) // by-value copy
	{
		const FString InstanceName = Entry.InstanceName; // copied again for the lookups
		if (System->InstancesByName.Contains(InstanceName)) // +0xA0
		{
			FNetVarStoreInstance* Other = System->InstancesByName.FindChecked(InstanceName);
			System->StoreSet->OnChildAdded(FNetVarId(Other->Store, FNetVarLocalId(1, Entry.TargetIndex)),
				FNetVarId(Store, FNetVarLocalId(1, Entry.ChildIndex))); // 0x144651640 (ids built inline)
		}
	}
	if (bRegistered)
	{
		bRegistered = 0;
		OnReady.Broadcast(); // +0x50, 0x140fda4b0
	}
} // Root (empty after the load) is released through the destroy table

// 0x144652890 (bin0 helper #14; decomp scratchpad\bin0h14\j1.c:616)
void FNetVarStoreInstance::ApplyAdds(const FNetVarAddOp& Op)
{
	for (const FNetVarAddEntry& Entry : Op.Entries)
	{
		if (Entry.Unknown10.Num() != 0)
		{
			return;
		}
		if (!System->InstancesByName.Find(Entry.InstanceName)) // 0x140fbcf20 + 0x1410023d0 (FindId == INDEX_NONE)
		{
			return;
		}
		// (mc helper #39) The rest of the entry, decomp scratchpad\bin0h14\j1.c:616.
		FNetVarStoreInstance* ParentInstance = *System->InstancesByName.Find(Entry.InstanceName); // second lookup (0x144652901), unchecked
		FNetVarStore* ParentStore = ParentInstance->Store;
		uint16 NewIndex = 0;
		if (!Entry.bUseParentFactory)
		{
			const FNetworkedVariable* Source = Entry.Node.Get();
			FNetVarNodePtr Clone = NetVarCloneNode(Source); // clone table 0x14957CD10 (no null check on the result)
			Clone->bFlag1A = Source->bFlag1A;               // +0x1A
			NewIndex = Store->Data.AddPendingNode(Clone).Value; // 0x144672d60 (takes the node; the emptied pointer is released after)
		}
		else
		{
			FNetworkedVariable* ParentNode = ParentStore->Data.Records1.GetData()[Entry.ParentIndex]->Node; // store +0x1A0
			if (ParentNode->Pad1B[0] != 0) // byte +0x1B (zeroed by the node ctor 0x14464c150 for every modelled node type)
			{
				// NOTE (0x144652977, not reconstructable): shipping clones Entry.Node (table 0x14957CD10, bFlag1A copied), calls the PARENT node's vtable slot 2
				// (+0x10)(ParentNode, &Out, &Clone), releases the clone leftover, then NewIndex = Store->Data.AddPendingNode(Out). (mc helper #48)
				// No known node class has that slot: every node vtable is one slot (value nodes) or two (dtor + 0x140f9a560: object/array
				// 0x1480208F8/0x148020918, the two extra registrars' types = prefab 0x14804fc30 (0x14470e940) and its "__metadata" node
				// 0x14804fc10 (0x14470e4f0)); the next qword is another vtable or data. The byte +0x1B writer is not identified either, so the
				// node type that takes this branch is unknown. NewIndex stays 0 here.
			}
		}
		const FNetVarIndex Linked = Store->Data.LinkPendingNode(Entry.ParentIndex, NewIndex); // 0x14466d450 on THIS instance's store
		System->StoreSet->AttachChild(FNetVarId(ParentStore, FNetVarLocalId(1, Entry.ParentIndex)), FNetVarId(Store, FNetVarLocalId(1, Linked.Value))); // 0x14466e5a0
	}
}

// 0x144655fa0 (decomp of this pass). Everything happens only when the ref tracker exists (+0x28).
void UNetVarSystem::BeginDestroy()
{
	if (RefTracker)
	{
		RefTracker->bUnknown50 = 1; // from here on Unregister does nothing
		if (DefaultInstance) // +0x88: its store (deleting dtor 0x1446507c0), +0x88 / +0x78 arrays, OnReady (+0x50), Name, Free 0x98
		{
			delete DefaultInstance->Store;
			delete DefaultInstance;
		}
		delete StoreSet;             // +0x78: its store set +0x10, Free 0x60
		delete SubscriptionRegistry; // +0x80: member teardown (0x1446bf950 / 0x1446bf780 / 0x14464d550 ...), Free 0x178
		delete SubscriptionManager;  // +0x30 (Free)
		delete Endpoint;             // +0x198 through vtable slot 0 (flag 1)
		delete RefTracker;           // 0x14464e0c0 + Free
		// NOTE: shipping leaves every one of these pointers dangling. They are cleared here so that the refs and handles that outlive the
		// system (RootRef's own dtor runs later, in 0x144650fb0) find a null tracker instead of freed memory: RegisterRef / ReleaseRef
		// (U_Interface_NetVarSystem.cpp) skip a null tracker, which is what the bUnknown50 flag set above achieves in shipping.
		DefaultInstance = nullptr;
		StoreSet = nullptr;
		SubscriptionRegistry = nullptr;
		SubscriptionManager = nullptr;
		Endpoint = nullptr;
		ServerEndpoint = nullptr;
		ClientEndpoint = nullptr;
		RefTracker = nullptr;
	}
	Super::BeginDestroy(); // 0x14138a8e0
}

// 0x1446566a0 (bin0 helper #14, pedis)
void UNetVarSystem::BeginBatch()
{
	bInBatch = true;
	const FGuid Guid = FGuid::NewGuid(); // 0x1410eb050
	const uint64 BatchId = (uint64(Guid.A) << 32) | uint64(Guid.B);
	CurrentBatch = MakeUnique<FNetVarBatch>(Unknown1D0, BatchId); // Malloc 0x40 (0x145361530); the previous batch is destroyed (0x1446500a0)
}

// 0x1446716c0 (bin0 helper #14, pedis 0x1446716c0..0x14467184a)
FNetVarBatchKey UNetVarSystem::Commit()
{
	if (!bIsReady)
	{
		return FNetVarBatchKey();
	}
	BeginBatch(); // 0x1446566a0
	for (FNetVarStore* Store : InstanceStores)
	{
		// Same temp root ref as the ctor's: node {1, 0} of the store, registered through RefTracker 0x144651880, released by 0x144675870.
		const FNetVarId RootId(Store, FNetVarLocalId(1, 0));
		FNetVarRef Root(RootId.GetParentId(false), RootId, this, true); // 0x1446666e0
		Root.Unknown41 = 1; // word 0x0100 at ref +0x40
		CollectChanges(Root.Id); // 0x144657620 (rdx = &Root + 0x20, 0x1446717a0)
	}
	TUniquePtr<FNetVarBatch> Batch = MoveTemp(CurrentBatch);
	bInBatch = false;
	const FNetVarBatchKey Key{ Batch->Unknown00, Batch->BatchId }; // 16-byte copy (no null check)
	if (bIsServer) // U_Interface_NetVarSystem +0x38
	{
		ApplyMessages(Batch); // 0x144654780
	}
	Endpoint->SendBatch(MoveTemp(Batch)); // vslot 14 (+0x70)
	return Key;
}

// 0x144657620 (mc helper #39; decomp scratchpad\bin0h14\j3.c:460)
void UNetVarSystem::CollectChanges(const FNetVarId& Id)
{
	FNetVarStore* Store = Id.Store;          // id +0x10
	FNetVarStoreData* Data = Id.StoreData;   // id +0x08
	FNetVarRecord* Record = (Id.Local.PoolSelect == 0 ? Data->Records0 : Data->Records1).GetData()[Id.Local.Index];
	Record->IsObject(); // vslot 2, result unused
	if (!static_cast<FNetVarObjectRecord*>(Record)->UnknownSlot3()) // vslot 3: true only for a State record
	{
		return;
	}
	FNetVarStoreInstance* Instance = Store->Data.Instance; // store +0x5A0
	TArray<FNetVarPendingAdd> Adds;
	TArray<uint16> Removes;
	Record->IsObject();                                        // vslot 2, result unused
	static_cast<FNetVarObjectRecord*>(Record)->UnknownSlot3(); // vslot 3, result unused
	Data->CollectPendingChanges(Id.Local.Index, Record, Adds, Removes); // 0x144664330
	if (Instance)
	{
		// Malloc 0x20 each (null-checked): {vtable 0x148021038, Kind 1} / {vtable 0x148021040, Kind 2}, InstanceId = Instance->Id (+0x18).
		FNetVarAddOp* AddOp = new FNetVarAddOp();
		AddOp->Kind = 1;
		AddOp->InstanceId = Instance->Id;
		FNetVarRemoveOp* RemoveOp = new FNetVarRemoveOp();
		RemoveOp->Kind = 2;
		RemoveOp->InstanceId = Instance->Id;
		for (const FNetVarPendingAdd& Add : Adds)
		{
			if (Add.ParentIndex == 0 && Store->Data.Unknown4F8.Contains(Add.PendingIndex)) // inlined probe (store +0x500)
			{
				continue;
			}
			FNetworkedVariable* Node = Store->Data.Records0.GetData()[Add.PendingIndex]->Node; // store +0x1B8
			FNetVarNodePtr Clone = NetVarCloneNode(Node); // clone table 0x14957CD10 (no null check on the result)
			Clone->bFlag1A = Node->bFlag1A;                // +0x1A
			FNetVarAddEntry Entry;
			Entry.InstanceName = Instance->Name;           // copy of instance +0x08
			Entry.ParentIndex = Add.ParentIndex;
			Entry.Node = MoveTemp(Clone);
			Entry.bUseParentFactory = Node->bFlag1A == 0;
			Entry.ParentPath = FString::Join(Store->Data.GetLocalPath(FNetVarLocalId(1, Add.ParentIndex)), TEXT("/")); // 0x144666210, AppendChars 0x140fc0f30
			AddOp->Entries.Add(MoveTemp(Entry));           // 72-byte move (0x141065aa0 growth)
		}
		for (uint16 Index : Removes)
		{
			RemoveOp->Indices.Add(Index); // 0x140fccb00 growth
		}
		CurrentBatch->Ops.Emplace(AddOp);    // +0x1C8 -> Ops +0x10 (TArray8_ResizeGrow)
		CurrentBatch->Ops.Emplace(RemoveOp);
		for (const FNetVarPendingAdd& Add : Adds)
		{
			FNetVarNodePtr Taken = Data->TakePendingNode(Add.PendingIndex); // 0x14466e370, released through GNetVarDestroyFns
		}
	}
	else
	{
		for (const FNetVarPendingAdd& Add : Adds)
		{
			const FNetVarIndex Linked = Data->LinkPendingNode(Add.ParentIndex, Add.PendingIndex); // 0x14466d450
			StoreSet->AttachChild(FNetVarId(Store, FNetVarLocalId(1, Add.ParentIndex)), FNetVarId(Store, FNetVarLocalId(1, Linked.Value))); // +0x78, 0x14466e5a0
		}
		for (uint16 Index : Removes)
		{
			const FNetVarId RemovedId(Store, FNetVarLocalId(1, Index));
			const FNetVarId ParentId = RemovedId.GetParentId(false); // 0x1446666e0
			StoreSet->RemoveNode(ParentId, RemovedId, true);         // 0x1446695a0
			StoreSet->System->SubscriptionRegistry->PurgeRemovedLists(); // 0x1446713d0 (set +0x00 -> system +0x80)
		}
	}
}

// 0x1446720f0 (bin0 helper #14, pedis 0x1446720f0..0x144672278)
FNetVarBatchKey UNetVarSystem::CommitRef(const FNetVarRef& Ref)
{
	if (!bIsReady)
	{
		return FNetVarBatchKey();
	}
	BeginBatch(); // 0x1446566a0
	for (FNetVarStore* Store : InstanceStores)
	{
		const FNetVarId RootId(Store, FNetVarLocalId(1, 0));
		FNetVarRef Root(RootId.GetParentId(false), RootId, this, true); // 0x1446666e0, register 0x144651880; released by 0x144675870
		Root.Unknown41 = 1;
		CollectChanges(Root.Id); // 0x144657620 (rdx = &Root + 0x20, 0x1446717a0)
	}
	CollectValueUpdates(Ref.Id); // 0x1446719e0 (Ref +0x20)
	TUniquePtr<FNetVarBatch> Batch = MoveTemp(CurrentBatch);
	bInBatch = false;
	const FNetVarBatchKey Key{ Batch->Unknown00, Batch->BatchId };
	if (bIsServer)
	{
		ApplyMessages(Batch); // 0x144654780
	}
	Endpoint->SendBatch(MoveTemp(Batch)); // vslot 14 (+0x70)
	return Key;
}

// 0x1446719e0 (mc helper #48; decomp scratchpad\mc48\k1.c:879). Shipping emits the body twice, once per value of bIsServer (+0x38, read on
// entry), with byte-identical arms; bIsServer is read again before the ApplyMessages below. Written once here.
void UNetVarSystem::CollectValueUpdates(const FNetVarId& Id)
{
	FNetVarStore* Store = Id.Store;          // id +0x10
	FNetVarStoreData* Data = Id.StoreData;   // id +0x08
	FNetVarRecord* Record = (Id.Local.PoolSelect == 0 ? Data->Records0 : Data->Records1).GetData()[Id.Local.Index];
	Record->IsObject(); // vslot 2, result unused
	if (!static_cast<FNetVarObjectRecord*>(Record)->UnknownSlot3()) // vslot 3: only a State record has queued replacements
	{
		return;
	}
	Record->IsObject();                                        // vslot 2, result unused
	static_cast<FNetVarObjectRecord*>(Record)->UnknownSlot3(); // vslot 3, result unused
	const bool bWasInBatch = bInBatch; // +0x1C0
	if (!bWasInBatch)
	{
		BeginBatch(); // 0x1446566a0
	}
	TArray<FNetVarPendingReplacement> Replacements;
	Record->IsObject();                                        // vslot 2, result unused
	static_cast<FNetVarObjectRecord*>(Record)->UnknownSlot3(); // vslot 3, result unused
	Store->Data.CollectPendingReplacements(Record, Replacements, true); // 0x144664570 (rcx = Store + 8)
	if (Replacements.Num() != 0)
	{
		FNetVarValueUpdateOp* Op = new FNetVarValueUpdateOp(); // Malloc 0x28 (null-checked), vtable 0x148021048, Kind 0
		Op->InstanceId = Store->Data.Instance->Id;              // store +0x5A0 -> instance +0x18 (no null check)
		Op->StoreNextFreeIndex = Store->Data.NextFreeIndex1;    // store +0x198
		for (const FNetVarPendingReplacement& Replacement : Replacements)
		{
			FNetVarValueUpdate& Update = Op->Updates.AddDefaulted_GetRef(); // 0x140feded0 growth, element zeroed
			FMemoryWriter Writer(Update.Data);                             // vtable 0x147357EA8, SetIsSaving(true), SetIsPersistent(false)
			Update.Index = Replacement.Index;
			FNetVarNodePtr Node = Store->Data.TakePendingNode(Replacement.PendingIndex); // 0x14466e370
			NetVarWriteValue(Writer, Node.Get());   // 0x144662cc0
			Update.Name = Node->Name.ToString();     // FName::ToString, move-assigned into +0x00
		} // Node released through GNetVarDestroyFns (null-checked), then the writer dtor 0x141121ef0
		CurrentBatch->Ops.Emplace(Op); // +0x1C8 -> Ops (TArray8_ResizeGrow)
	}
	if (!bWasInBatch)
	{
		bInBatch = false;
		TUniquePtr<FNetVarBatch> Batch = MoveTemp(CurrentBatch);
		if (bIsServer) // U_Interface_NetVarSystem +0x38
		{
			ApplyMessages(Batch); // 0x144654780
		}
		Endpoint->SendBatch(MoveTemp(Batch)); // vslot 14 (+0x70)
	}
}

// 0x14466a540 (mc helper #29; decomp ida_results\133359_26156_748f93.c:1, log record 0x148023AC8 = NetVarSystem.cpp:469)
void UNetVarSystem::LoadJsonFileIntoRef(FString JsonFilePath, bool& bOutSuccess, FString& OutInfoMessage, const FNetVarRef& Ref)
{
	// Shipping holds one extra reference on the parsed object's controller for the whole body (taken right after the call, released with the
	// result at the end); it has no other effect and no source form for it is known, so the result is kept in a single local.
	TSharedPtr<FJsonObject> JsonObject = NetVarReadJsonFile(JsonFilePath, bOutSuccess, OutInfoMessage); // 0x144665c90 (path copied by value)
	if (!bOutSuccess)
	{
		UE_LOG(LogTemp, Error, TEXT("There was an error loading the json at the path, %s, %s"), *JsonFilePath, *OutInfoMessage);
	}
	if (JsonObject.IsValid())
	{
		// The file is read and parsed a second time here (shipping does so too).
		FNetVarNodePtr Root = NetVarLoadJsonRootObject(JsonFilePath, bOutSuccess, OutInfoMessage, FString("root")); // 0x14466a830
		FNetworkedObjectBase* RootObject = static_cast<FNetworkedObjectBase*>(Root.Get()); // Children +0x88 read without a null check
		for (FNetVarNodePtr& Child : RootObject->Children)
		{
			const FNetVarIndex PendingIndex = Ref.Id.StoreData->AddPendingNode(Child); // 0x144672d60 (Ref +0x28; takes ownership of Child)
			Ref.Id.StoreData->QueuePendingAdd(Ref.Id.Local.Index, PendingIndex.Value); // 0x14467cca0 (Ref +0x22)
		}
		RootObject->Children.Empty();     // inlined: per-element release through GNetVarDestroyFns (all moved out), then ResizeAllocation 0
		RootObject->ChildIndices.Empty(); // inlined TSet::Empty (HashSize > 1 check, Rehash 0x1410617f0)
		Commit(); // 0x1446716c0, key discarded
	} // Root released through the destroy table (FNetVarNodeDeleter)
}

// 0x14466aa70 (decomp of this pass; log record 0x148023A60 = NetVarSystem.cpp:443, same text as LoadJsonFileIntoRef's)
void UNetVarSystem::LoadJsonFileIntoRoot(FString JsonFilePath, bool& bOutSuccess, FString& OutInfoMessage)
{
	TSharedPtr<FJsonObject> JsonObject = NetVarReadJsonFile(JsonFilePath, bOutSuccess, OutInfoMessage); // 0x144665c90 (path copied by value)
	if (!bOutSuccess)
	{
		UE_LOG(LogTemp, Error, TEXT("There was an error loading the json at the path, %s, %s"), *JsonFilePath, *OutInfoMessage);
	}
	if (JsonObject.IsValid())
	{
		// The root ref's fields (+0x158..+0x192) copied into a temp ref, registered with the ref tracker (0x144651880) and released at the
		// end (0x144675870): the copy ctor.
		FNetVarRef Ref(RootRef);
		FNetVarNodePtr Root = NetVarLoadJsonRootObject(JsonFilePath, bOutSuccess, OutInfoMessage, FString("root")); // 0x14466a830
		FNetworkedObjectBase* RootObject = static_cast<FNetworkedObjectBase*>(Root.Get()); // Children +0x88 read without a null check
		for (FNetVarNodePtr& Child : RootObject->Children)
		{
			const FNetVarIndex PendingIndex = Ref.Id.StoreData->AddPendingNode(Child); // 0x144672d60
			Ref.Id.StoreData->QueuePendingAdd(Ref.Id.Local.Index, PendingIndex.Value); // 0x14467cca0
		}
		RootObject->Children.Empty();     // inlined: per-element release through GNetVarDestroyFns, then ResizeAllocation 0
		RootObject->ChildIndices.Empty(); // inlined TSet::Empty (HashSize > 1 check, Rehash)
		Commit(); // 0x1446716c0, key discarded
	} // Root released through the destroy table, then the temp ref
}

// 0x144671fe0 (decomp of this pass)
void UNetVarSystem::FlushValueUpdates()
{
	for (FNetVarStore* Store : InstanceStores) // +0x140
	{
		const FNetVarId RootId(Store, FNetVarLocalId(1, 0));
		FNetVarRef Root(RootId.GetParentId(false), RootId, this, true); // 0x1446666e0, register 0x144651880; released by 0x144675870
		Root.Unknown41 = 1;           // word 0x0100 at ref +0x40
		CollectValueUpdates(Root.Id); // 0x1446719e0
	}
}


// 0x144663d40
void FNetVarStoreInstance::MarkReady()
{
	if (bRegistered)
	{
		bRegistered = 0;
		OnReady.Broadcast(); // +0x50
	}
}

// 0x1446537d0
void UNetVarSystem::AddStoreInstance(FNetVarStoreInstance* Instance)
{
	Instance->System = this; // +0x40
	if (InstanceStores.Contains(Instance->Store)) // linear search over +0x140
	{
		return;
	}
	Instances.Add(Instance);
	if (!Instance->Name.IsEmpty()) // Num > 1
	{
		InstancesByName.Add(Instance->Name, Instance);
	}
	InstancesById.Add(Instance->Id, Instance);
	InstanceStores.Add(Instance->Store);
	Instance->bRegistered = 1;
}

// 0x144667030
FNetVarRef UNetVarSystem::MakeStoreRootRef(FNetVarStore* Store)
{
	const FNetVarId RootId(Store, FNetVarLocalId(1, 0));
	FNetVarRef Root(RootId.GetParentId(false), RootId, this, true); // registered with the ref tracker (0x144651880)
	Root.Unknown41 = 1; // word 0x0100 at +0x40, as the system's own root ref
	return Root;
}
