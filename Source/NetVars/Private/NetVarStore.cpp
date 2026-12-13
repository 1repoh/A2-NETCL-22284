// @reconstructed
// NOTE: NetVars node store (bin0 helper #8). Done: store insert 0x144672d60 (+ child part 0x144672f20), link 0x14466d450 (+ child part 0x14466da80),
// NOTE:   pool allocators 0x1446520a0 / 0x144651360, 0x14467cab0 (empty iteration), record allocators 0x144642c30 / 0x144642bb0 (minus stats),
// NOTE:   FNetVarStoreSet::OnChildAdded 0x144651640 and ResolveId 0x144663ed0.
// NOTE: (bin0 helper #12) Done: UpdateChildCache 0x144668820, SwitchActiveChild 0x14466e740 (value nodes -> NotifyPropertyChanged), NotifyChildAttached
// NOTE:   0x14466e4a0, cache-entry AddCandidate 0x144652150 (store priority = FNetVarStore::Unknown00), tracker 0x144670570 (NetVarRef.cpp). Left (stubs):
// NOTE:   0x144665290, 0x144669890 (+ registry 0x14466b850 / 0x14465ca70, tracker 0x14466c150 / 0x144656970, FNetVarId 0x144667ad0).
// NOTE: (older list, all real since) 0x144668820, 0x14466e740, tracker 0x144670570; the record allocation stats (0x144645b90 / 0x1446461f0 /
// NOTE:   0x144646650 and the untracks) are implemented on NetVarMemoryStatsTrack / Untrack (NetworkedVariable.h). (GNetVarTypeHasChildren is filled by the registrars since bin0 helper #10.)
// NOTE: Finding: pool 0 (PoolSelect 0, data +0x1B0) holds PENDING records, pool 1 (+0x198) the linked tree; insert parks the node in PendingNodes,
// NOTE:   link moves it into the parent node's Children and the record into pool 1. Shipping stats names: "DataNode" (record), "DataTree" (object record).
// NOTE: (bin0 helper #10) Done: store ctor 0x14464aa00, store data ctor 0x14464aeb0 ("root" node + "State" record 0x144642ec0 in pool 1 / NodeRecords /
// NOTE:   Unknown1D0), FNetVarStoreSet ctor (inlined in 0x14464c430: tracker with its 1-entry map and its own store). GNetVarTypeHasChildren moved to
// NOTE:   NetworkedVariable.cpp (same TU as the registrars). Left: the ten unknown store TSets and the State record's extra members (zeroed bytes).
// NOTE: (bin0 helper #13) Done: CollectChildCandidates 0x144665290, candidate removal 0x144669890, RestoreActiveChild 0x14466f740, DetachChild 0x14466eff0
// NOTE:   (callees: registry 0x14465ccd0, tracker InvalidateRefs 0x14465bef0, UnlinkNode 0x14466de50 -> 0x144657d20 / 0x144675a70, all real),
// NOTE:   pending replacements (Data +0x2C0/+0x310/+0x360, 0x144668320, 0x144651410, completed by mc helper #52),
// NOTE:   the bool setter NetVarSetBool 0x1446443b0, NetVarApplyValueUpdates 0x14467c580. Finding: a local set only QUEUES a replacement; the commit that
// NOTE:   consumes +0x310/+0x360 (and would notify) is not found yet.
// NOTE: (mc helper #39) Applied mc #29's proposal: IsStateRecord 0x14466a3b0, MakeStateRecord 0x14466b640, State-record promotion ctor 0x144649630,
// NOTE:   QueuePendingAdd 0x14467cca0 (+ file-local 0x1446483e0), typed State-record arrays (+0x70/+0x90/+0xA0, map +0xB0), PendingAddIndices +0x220;
// NOTE:   QueueReplacement's parent promotion and +0xA0 Add. Applied bin0 #14's RemoveNode 0x1446695a0.
// NOTE: (mc helper #48) The commit that consumes the pending replacements is UNetVarSystem::CollectValueUpdates 0x1446719e0: done here are its
// NOTE:   store parts CollectPendingReplacements 0x144664570 and UnqueueReplacement 0x144675190 (observer call 0x144674e60 left, as the others).
// NOTE: (mc helper #52) The +0x3B0 observer (FNetVarStoreObserver, NetVarStore.h) and all six report sites are real now: QueueReplacement,
// NOTE:   the three setters (0x144651f00), UnqueueReplacement (0x144674e60), QueuePendingAdd (+0x58 AddUnique), UnqueuePendingAdd (0x144675d10).
// NOTE: (mc helper #56) Done: ReplaceNode 0x14467d010, ReplacePendingNode 0x14467dd90, pending removals (QueuePendingRemove 0x14467ce40,
// NOTE:   UnqueuePendingRemove 0x14467bc10, IsPendingRemove 0x14466a4c0, PendingRemoveIndices +0x270), UnqueueSubtreeAdds 0x144674740,
// NOTE:   GetPendingReplacement 0x144665c00, FNetVarStateRecord::FindPendingAdd 0x144663fc0, the vector setter NetVarSetVector 0x1446445a0
// NOTE:   (its observer call 0x144644659 -> 0x144651f00 wired).
#include "NetVarStore.h"
#include "UNetVarSystem.h"
#include "NetVarSubscriptionRegistry.h"
#include "Algo/Sort.h"
#include "Algo/Reverse.h"
#include "Serialization/MemoryReader.h"
#include "NetVarEndpoint.h" // (mc helper #52) FNetVarMessage3Entry
#include "Serialization/MemoryWriter.h" // (mc helper #52) FNetVarStoreObserver

// The record of an id (inlined everywhere in shipping: StoreData +0x1B0 for PoolSelect 0, else +0x198).
static FNetVarRecord* NetVarRecordOf(const FNetVarId& Id)
{
	return (Id.Local.PoolSelect == 0 ? Id.StoreData->Records0 : Id.StoreData->Records1).GetData()[Id.Local.Index];
}

// 0x144642ec0 (operator new 0x145361530, size 0x100)
static FNetVarStateRecord* NetVarNewStateRecord()
{
	FNetVarStateRecord* Record = new FNetVarStateRecord();
	// Allocation stats: 0x144646650 {"State", "DataNode", "DataTree", "DirtyDataTree"}, 0x100 bytes (guards 0x149C08500 / 0x149C08501).
	if (NetVarMemoryStatsEnabled())
	{
		NetVarMemoryStatsTrack(Record, 0x100, { FName(TEXT("State")), FName(TEXT("DataNode")), FName(TEXT("DataTree")), FName(TEXT("DirtyDataTree")) });
	}
	return Record;
}

// 0x14464aeb0
FNetVarStoreData::FNetVarStoreData()
	: Records1({ nullptr }) // Num = 1, then ResizeForCopy 0x1411c9c50 + the null element (= TArray(initializer_list))
	, Records0({ nullptr })
{
	RootNode = new FNetworkedObject(FName("root")); // FName_Ansi 0x14113a1b0 (FNAME_Add), Malloc 0xA0
	NetVarTrackObjectAllocation(RootNode);          // 0x144648020
	RootRecord = NetVarNewStateRecord();            // 0x144642ec0
	RootRecord->Node = RootNode;
	const FNetVarIndex RootIndex = AddRecord(RootRecord); // 0x144651360 (pool 1 slot 0)
	NodeRecords.Add(RootNode, RootRecord);          // inlined Emplace (PointerHash, duplicate probe 0x14102c180)
	Unknown1D0.Add(RootIndex.Value);                // 0x14463d670
}

// 0x14464aa00
FNetVarStore::FNetVarStore()
	: Unknown00(0)
{
}

// Inlined in UNetVarSystem's ctor 0x14464c430 (0x14464c6c0..0x14464c840).
FNetVarStoreSet::FNetVarStoreSet(UNetVarSystem* InSystem)
	: System(InSystem)
{
	FNetVarRefTrackerEntry InitialEntry{ FNetVarId() };
	InitialEntry.NumChildren = 1;
	Tracker = new FNetVarRefTracker{ { { FNetVarId(), InitialEntry } } }; // Malloc 0x60, TMap init-list ctor 0x144649060
	Tracker->bUnknown50 = 0;
	Tracker->Store = new FNetVarStore(); // Malloc 0x670 + 0x14464aa00 (no null check on the result)
	Tracker->Store->Data.bUnknown5C2 = 1;
	Tracker->Store->Unknown00 = -1;
}

// 0x144642c30 (operator new 0x145361530, size 0x70)
static FNetVarObjectRecord* NetVarNewObjectRecord()
{
	FNetVarObjectRecord* Record = new FNetVarObjectRecord();
	// Allocation stats: 0x1446461f0 {"State", "DataNode", "DataTree"}, 0x70 bytes (guards 0x149C08500 / 0x149C08501).
	if (NetVarMemoryStatsEnabled())
	{
		NetVarMemoryStatsTrack(Record, 0x70, { FName(TEXT("State")), FName(TEXT("DataNode")), FName(TEXT("DataTree")) });
	}
	return Record;
}

// 0x144642bb0 (operator new 0x145361530, size 0x10)
static FNetVarRecord* NetVarNewValueRecord()
{
	FNetVarRecord* Record = new FNetVarRecord();
	// Allocation stats: 0x144645b90 {"State", "DataNode"}, 0x10 bytes (guards 0x149C08500 / 0x149C08501).
	if (NetVarMemoryStatsEnabled())
	{
		NetVarMemoryStatsTrack(Record, 0x10, { FName(TEXT("State")), FName(TEXT("DataNode")) });
	}
	return Record;
}

// 0x144672d60
FNetVarIndex FNetVarStoreData::AddPendingNode(FNetVarNodePtr& Node)
{
	FNetworkedVariable* RawNode = Node.Get();
	if (GNetVarTypeHasChildren.GetData()[RawNode->Type - 1]) // no range check in shipping
	{
		FNetVarObjectRecord* Record = NetVarNewObjectRecord();
		Record->Node = RawNode;
		NodeRecords.Add(RawNode, Record);                       // 0x143fa7f20
		const FNetVarIndex Index = AddPendingRecord(Record);    // 0x1446520a0
		PendingNodes.Emplace(Index.Value, MoveTemp(Node));      // 0x14463ea40
		for (const FNetVarNodePtr& Child : static_cast<FNetworkedObjectBase*>(RawNode)->Children) // +0x88 read directly
		{
			const FNetVarIndex ChildIndex = AddPendingChild(Child.Get()); // 0x144672f20
			PendingParents.Add(ChildIndex.Value, Index.Value);           // 0x14463d780
			Record->ChildIds.Add(ChildIndex.Value);
			Record->ChildIndices.Add(Child->Name, ChildIndex.Value);     // 0x14463ef40
		}
		return Index;
	}
	FNetVarRecord* Record = NetVarNewValueRecord();
	Record->Node = RawNode;
	NodeRecords.Add(RawNode, Record);                       // 0x143fa7f20
	const FNetVarIndex Index = AddPendingRecord(Record);    // 0x1446520a0
	PendingNodes.Emplace(Index.Value, MoveTemp(Node));      // 0x14463ea40
	return Index;
}

// 0x144672f20
FNetVarIndex FNetVarStoreData::AddPendingChild(FNetworkedVariable* Node)
{
	if (GNetVarTypeHasChildren.GetData()[Node->Type - 1])
	{
		FNetVarObjectRecord* Record = NetVarNewObjectRecord();
		Record->Node = Node;
		NodeRecords.Add(Node, Record);
		const FNetVarIndex Index = AddPendingRecord(Record);
		for (const FNetVarNodePtr& Child : static_cast<FNetworkedObjectBase*>(Node)->Children)
		{
			const FNetVarIndex ChildIndex = AddPendingChild(Child.Get());
			PendingParents.Add(ChildIndex.Value, Index.Value);
			Record->ChildIds.Add(ChildIndex.Value);
			Record->ChildIndices.Add(Child->Name, ChildIndex.Value);
		}
		return Index;
	}
	FNetVarRecord* Record = NetVarNewValueRecord();
	Record->Node = Node;
	NodeRecords.Add(Node, Record);
	return AddPendingRecord(Record);
}

// 0x14466d450
FNetVarIndex FNetVarStoreData::LinkPendingNode(uint16 ParentIndex, uint16 PendingIndex)
{
	// 0x14466d478: shipping probes PendingNodes once with the result unused before the lookup below (a discarded Contains, kept as is).
	PendingNodes.Contains(PendingIndex);
	FNetworkedVariable* Node = PendingNodes.FindChecked(PendingIndex).Release(); // no null check in shipping
	PendingNodes.Remove(PendingIndex); // 0x144674c50 (runs the deleter on the now-null value)

	if (PendingParentLinks.Contains(PendingIndex) && PendingParentLinks[PendingIndex] == ParentIndex)
	{
		PendingParentLinks.Remove(PendingIndex); // 0x1411c8b00
	}

	FNetVarRecord* Record = Records0.GetData()[PendingIndex];
	Records0.GetData()[PendingIndex] = nullptr;
	if (PendingIndex < NextFreeIndex0)
	{
		NextFreeIndex0 = PendingIndex;
	}
	const FNetVarIndex NewIndex = AddRecord(Record); // 0x144651360

	FNetVarRecord* ParentRecord = Records1.GetData()[ParentIndex];
	ParentRecord->IsObject(); // vslot 2, result unused in shipping
	FNetVarObjectRecord* ParentObjectRecord = static_cast<FNetVarObjectRecord*>(ParentRecord);
	VisitParentIndices(NewIndex.Value);               // 0x14467cab0
	ParentIndices.Add(NewIndex.Value, ParentIndex);   // 0x141e2a900
	ParentObjectRecord->ChildIds.Add(NewIndex.Value);
	ParentObjectRecord->ChildIndices.Add(Record->Node->Name, NewIndex.Value); // 0x14463ef40

	// The node moves into the parent node's children (+0x88) and name map (+0x38).
	FNetworkedObjectBase* ParentNode = static_cast<FNetworkedObjectBase*>(ParentRecord->Node);
	const int32 ChildPosition = ParentNode->Children.Emplace(Node);
	ParentNode->ChildIndices.Add(Node->Name, ChildPosition); // 0x141031ca0

	if (Record->IsObject())
	{
		// vslots 2, 3, 2 with the results unused in shipping.
		Record->IsObject();
		FNetVarObjectRecord* ObjectRecord = static_cast<FNetVarObjectRecord*>(Record);
		ObjectRecord->UnknownSlot3();
		Record->IsObject();
		const TArray<uint16> OldChildIds = ObjectRecord->ChildIds;
		Record->IsObject();
		ObjectRecord->ChildIds.Empty();
		Record->IsObject();
		ObjectRecord->ChildIndices.Empty();
		for (const uint16 ChildIndex : OldChildIds)
		{
			PendingParents.Contains(ChildIndex); // probe with the result unused in shipping (both outcomes reach the Remove)
			PendingParents.Remove(ChildIndex);   // 0x1411c8b00
			LinkPendingChild(NewIndex.Value, ChildIndex); // 0x14466da80
		}
	}
	return NewIndex;
}

// 0x14466da80
FNetVarIndex FNetVarStoreData::LinkPendingChild(uint16 ParentIndex, uint16 PendingIndex)
{
	if (PendingParentLinks.Contains(PendingIndex) && PendingParentLinks[PendingIndex] == ParentIndex)
	{
		PendingParentLinks.Remove(PendingIndex); // 0x1411c8b00
	}

	FNetVarRecord* Record = Records0.GetData()[PendingIndex];
	Records0.GetData()[PendingIndex] = nullptr;
	if (PendingIndex < NextFreeIndex0)
	{
		NextFreeIndex0 = PendingIndex;
	}
	const FNetVarIndex NewIndex = AddRecord(Record); // 0x144651360

	FNetVarRecord* ParentRecord = Records1.GetData()[ParentIndex];
	ParentRecord->IsObject(); // vslot 2, result unused in shipping
	FNetVarObjectRecord* ParentObjectRecord = static_cast<FNetVarObjectRecord*>(ParentRecord);
	ParentIndices.Add(NewIndex.Value, ParentIndex);   // 0x141e2a900
	ParentObjectRecord->ChildIds.Add(NewIndex.Value);
	ParentObjectRecord->ChildIndices.Add(Record->Node->Name, NewIndex.Value); // 0x14463ef40

	if (Record->IsObject())
	{
		Record->IsObject();
		FNetVarObjectRecord* ObjectRecord = static_cast<FNetVarObjectRecord*>(Record);
		ObjectRecord->UnknownSlot3();
		Record->IsObject();
		const TArray<uint16> OldChildIds = ObjectRecord->ChildIds;
		Record->IsObject();
		ObjectRecord->ChildIds.Empty();
		Record->IsObject();
		ObjectRecord->ChildIndices.Empty();
		for (const uint16 ChildIndex : OldChildIds)
		{
			PendingParents.Contains(ChildIndex);
			PendingParents.Remove(ChildIndex);
			LinkPendingChild(NewIndex.Value, ChildIndex);
		}
	}
	return NewIndex;
}

// 0x1446520a0
FNetVarIndex FNetVarStoreData::AddPendingRecord(FNetVarRecord* Record)
{
	Records0.GetData()[NextFreeIndex0] = Record;
	const FNetVarIndex Index(NextFreeIndex0);
	++NextFreeIndex0;
	const int32 NumRecords = Records0.Num(); // read once in shipping
	while (NextFreeIndex0 < NumRecords)
	{
		if (Records0.GetData()[NextFreeIndex0] == nullptr)
		{
			return Index;
		}
		++NextFreeIndex0;
	}
	Records0.Add(nullptr);
	return Index;
}

// 0x144651360
FNetVarIndex FNetVarStoreData::AddRecord(FNetVarRecord* Record)
{
	Records1.GetData()[NextFreeIndex1] = Record;
	const FNetVarIndex Index(NextFreeIndex1);
	++NextFreeIndex1;
	const int32 NumRecords = Records1.Num();
	while (NextFreeIndex1 < NumRecords)
	{
		if (Records1.GetData()[NextFreeIndex1] == nullptr)
		{
			return Index;
		}
		++NextFreeIndex1;
	}
	Records1.Add(nullptr);
	return Index;
}

// 0x14467cab0: walks ParentIndices (set-bit iteration 0x140fc4f50) with an empty body; Index is not read. Kept as the shipping call.
void FNetVarStoreData::VisitParentIndices(uint16 Index)
{
	(void)Index;
	for (TMap<uint16, uint16>::TConstIterator It(ParentIndices); It; ++It)
	{
	}
}

// 0x144668320 (bin0 helper #13, pedis)
bool FNetVarStoreData::HasPendingReplacement(uint16 Index) const
{
	return PendingReplacements.Contains(Index); // +0x310, element stride 12
}

// 0x144651410 (bin0 helper #13, pedis 0x144651410..0x144651632)
void FNetVarStoreData::QueueReplacement(uint16 Index, uint16 PendingIndex)
{
	Records1.GetData()[Index]->IsObject(); // vslot 2, result unused
	const uint16 ParentIndex = ParentIndices.FindChecked(Index); // probe, unchecked in shipping
	if (!IsStateRecord(ParentIndex)) // 0x14466a3b0 (mc helper #39, decomp scratchpad\mc29\j1.c:234)
	{
		MakeStateRecord(ParentIndex); // 0x14466b640
	}
	FNetVarRecord* PendingRecord = Records0.GetData()[PendingIndex];
	FNetVarRecord* ParentRecord = Records1.GetData()[ParentIndex];
	ParentRecord->IsObject();                                        // vslot 2, result unused
	static_cast<FNetVarObjectRecord*>(ParentRecord)->UnknownSlot3(); // vslot 3, result unused
	PendingRecord->IsObject();                                       // vslot 2, result unused
	PendingReplacementIndices.Add(PendingIndex);         // 0x14463d670 on +0x2C0
	PendingReplacements.Add(Index, PendingIndex);        // 0x141e2a900 on +0x310
	PendingReplacementTargets.Add(PendingIndex, Index);  // 0x141e2a900 on +0x360
	static_cast<FNetVarStateRecord*>(ParentRecord)->PendingReplacementIds.Add(PendingIndex); // +0xA0 (mc helper #39, j1.c:248)
	// (mc helper #52; decomp scratchpad\mc52\a1.c:1375) the observer entry for Index is (re)set: Emplace 0x14463e310 replaces an existing one.
	if (Observer) // +0x3B0
	{
		FNetVarObservedValue Value;
		Value.Original = FNetVarLocalId(1, Index);
		Value.Current = FNetVarLocalId(0, PendingIndex);
		Observer->Values.Add(Index, MoveTemp(Value));
	}
}

// 0x14466a3b0 (mc helper #29)
bool FNetVarStoreData::IsStateRecord(uint16 Index) const
{
	return Unknown1D0.Contains(Index); // inlined probe of +0x1D0
}

// 0x14466b640 (mc helper #29, decomp scratchpad\mc29\j1.c:38)
void FNetVarStoreData::MakeStateRecord(uint16 Index)
{
	FNetVarRecord* Record = Records1.GetData()[Index]; // +0x198
	Record->IsObject(); // vslot 2, result unused
	if (IsStateRecord(Index)) // 0x14466a3b0
	{
		return;
	}
	if (ParentIndices.Contains(Index)) // inlined probe, then a second inlined find for the value
	{
		const uint16 ParentIndex = ParentIndices[Index];
		if (!IsStateRecord(ParentIndex))
		{
			MakeStateRecord(ParentIndex);
		}
		FNetVarRecord* ParentRecord = Records1.GetData()[ParentIndex];
		ParentRecord->IsObject();                                        // vslot 2, result unused
		static_cast<FNetVarObjectRecord*>(ParentRecord)->UnknownSlot3(); // vslot 3, result unused
		static_cast<FNetVarStateRecord*>(ParentRecord)->StateChildIds.Add(Index); // +0x70
	}
	Unknown1D0.Add(Index); // 0x14463d670
	FNetVarStateRecord* NewRecord = new FNetVarStateRecord(static_cast<FNetVarObjectRecord*>(Record)); // Malloc 0x100 (null-checked) + 0x144649630
	// Allocation stats (0x14466b7ca): 0x144646650 {"State", "DataNode", "DataTree", "DirtyDataTree"}, 0x100 bytes.
	if (NetVarMemoryStatsEnabled())
	{
		NetVarMemoryStatsTrack(NewRecord, 0x100, { FName(TEXT("State")), FName(TEXT("DataNode")), FName(TEXT("DataTree")), FName(TEXT("DirtyDataTree")) });
	}
	Records1.GetData()[Index] = NewRecord;
}

// 0x144649630 (mc helper #29, decomp scratchpad\mc29\j2.c:1): takes over Source's node and children, then deletes Source (vslot 0, flag 1).
FNetVarStateRecord::FNetVarStateRecord(FNetVarObjectRecord* Source)
{
	Node = Source->Node;                           // +0x08
	ChildIds = MoveTemp(Source->ChildIds);         // +0x10 (inlined move, self-check)
	ChildIndices = MoveTemp(Source->ChildIndices); // +0x20 (0x14103cac0 + hash move)
	// Allocation stats (0x14464976e): untrack Source through 0x1446475f0 {"State", "DataNode", "DataTree"}, 0x70 bytes.
	if (NetVarMemoryStatsEnabled())
	{
		NetVarMemoryStatsUntrack(Source, 0x70, { FName(TEXT("State")), FName(TEXT("DataNode")), FName(TEXT("DataTree")) });
	}
	delete Source;                                 // vslot 0 (scalar deleting dtor, flag 1)
}

// 0x1446483e0 (mc helper #29, j1.c:138): adds PendingIndex and its pending subtree to Data.PendingAddIndices (+0x220).
// Shipping's 0x1446483e0 is (Data, Index, &Ctx) with Ctx = {Data*}; the set is reached through Ctx, the records through `this`; both are the same
// data block at the only call sites, so one reference is passed here.
static void NetVarMarkPendingAdd(FNetVarStoreData& Data, uint16 PendingIndex)
{
	if (!Data.IsPendingAdd(PendingIndex)) // 0x14466a440
	{
		Data.PendingAddIndices.Add(PendingIndex); // 0x14463d670
	}
	FNetVarRecord* Record = Data.Records0.GetData()[PendingIndex]; // +0x1B0
	if (Record->IsObject())
	{
		Record->IsObject(); // result unused
		for (uint16 Child : static_cast<FNetVarObjectRecord*>(Record)->ChildIds)
		{
			NetVarMarkPendingAdd(Data, Child);
		}
	}
}

// 0x14467cca0 (mc helper #29, decomp ida_results\133359_26156_748f93.c:831, pedis 0x14467cca0..0x14467ce36)
void FNetVarStoreData::QueuePendingAdd(uint16 ParentIndex, uint16 PendingIndex)
{
	if (!IsStateRecord(ParentIndex)) // 0x14466a3b0
	{
		MakeStateRecord(ParentIndex); // 0x14466b640
	}
	NetVarMarkPendingAdd(*this, PendingIndex); // 0x1446483e0
	PendingParentLinks.Add(PendingIndex, ParentIndex); // 0x141e2a900 on +0x140
	if (Observer) // +0x3B0 (0x14467cd1c; mc helper #52)
	{
		FNetVarObservedAdd Add;
		Add.ParentIndex = ParentIndex;
		Add.PendingIndex = PendingIndex;
		Observer->AddedChildren.AddUnique(Add); // linear compare, Add 0x1419aedf0
	}
	FNetVarRecord* ParentRecord = Records1.GetData()[ParentIndex];
	ParentRecord->IsObject();                                        // vslot 2, result unused
	static_cast<FNetVarObjectRecord*>(ParentRecord)->UnknownSlot3(); // vslot 3, result unused
	FNetVarStateRecord* State = static_cast<FNetVarStateRecord*>(ParentRecord);
	State->PendingAddIds.Add(PendingIndex);                                                   // +0x90
	State->PendingAddsByName.Add(Records0.GetData()[PendingIndex]->Node->Name, PendingIndex); // +0xB0, 0x14463ef40 (node +0x30)
}

// 0x14466a440 (mc helper #39)
bool FNetVarStoreData::IsPendingAdd(uint16 Index) const
{
	return PendingAddIndices.Contains(Index); // inlined probe of +0x220
}

// 0x1446482f0 (mc helper #39, decomp scratchpad\mc39\j5.c:55): the inverse of NetVarMarkPendingAdd 0x1446483e0 (same (Data, Index, &Ctx) shape;
// one reference passed here, as there).
static void NetVarUnmarkPendingAdd(FNetVarStoreData& Data, uint16 PendingIndex)
{
	if (Data.PendingAddIndices.Contains(PendingIndex)) // inlined probe, then Remove 0x1411c8b00
	{
		Data.PendingAddIndices.Remove(PendingIndex);
	}
	FNetVarRecord* Record = Data.Records0.GetData()[PendingIndex]; // +0x1B0
	if (Record->IsObject())
	{
		Record->IsObject(); // result unused
		for (uint16 Child : static_cast<FNetVarObjectRecord*>(Record)->ChildIds)
		{
			NetVarUnmarkPendingAdd(Data, Child);
		}
	}
}

// 0x1446744b0 (mc helper #39, decomp scratchpad\mc39\j2.c:96)
void FNetVarStoreData::UnqueuePendingAdd(uint16 ParentIndex, uint16 PendingIndex)
{
	FNetVarRecord* ParentRecord = Records1.GetData()[ParentIndex];
	ParentRecord->IsObject();                                        // vslot 2, result unused
	static_cast<FNetVarObjectRecord*>(ParentRecord)->UnknownSlot3(); // vslot 3, result unused
	if (!IsPendingAdd(PendingIndex)) // 0x14466a440
	{
		return;
	}
	if (PendingParentLinks.Contains(PendingIndex)) // two inlined probes with the result unused, then the found probe + Remove 0x1411c8b00
	{
		PendingParentLinks.Remove(PendingIndex);
	}
	if (Observer) // +0x3B0 (mc helper #52)
	{
		Observer->OnPendingAddUnqueued(ParentIndex, PendingIndex); // 0x144675d10
	}
	FNetVarStateRecord* State = static_cast<FNetVarStateRecord*>(ParentRecord);
	State->PendingAddIds.Remove(PendingIndex);                                    // +0x90, 0x14209ed00 (all matches, no shrink)
	State->PendingAddsByName.Remove(Records0.GetData()[PendingIndex]->Node->Name); // +0xB0, 0x141d93b50
	NetVarUnmarkPendingAdd(*this, PendingIndex);                                  // 0x1446482f0
	ReleaseIdleState(ParentIndex);                                                // 0x144672280
}

// 0x144672280 (mc helper #39, decomp scratchpad\mc39\j5.c:104)
void FNetVarStoreData::ReleaseIdleState(uint16 Index)
{
	if (Index == 0)
	{
		return;
	}
	FNetVarRecord* Record = Records1.GetData()[Index];
	Record->IsObject();                                        // vslot 2, result unused
	static_cast<FNetVarObjectRecord*>(Record)->UnknownSlot3(); // vslot 3, result unused
	const FNetVarStateRecord* State = static_cast<FNetVarStateRecord*>(Record);
	if (IsStateRecord(Index) && State->PendingAddIds.Num() == 0 && State->PendingRemoveIds.Num() == 0
		&& State->PendingReplacementIds.Num() == 0 && State->StateChildIds.Num() == 0) // +0x98, +0x88, +0xA8, +0x78
	{
		DemoteStateRecord(Index); // 0x14467ba30
	}
}

// 0x144642cf0 (mc helper #39, decomp scratchpad\mc39\j7.c:1) (&Record): the inverse of the State-record ctor 0x144649630: a new object record
// (Malloc 0x70, null-checked; vtable 0x148020970) takes over the State record's node, child list and child map, the State record is deleted
// (vslot 0, flag 1), and the new record is returned.
static FNetVarObjectRecord* NetVarDemoteRecord(FNetVarRecord*& Record)
{
	FNetVarStateRecord* State = static_cast<FNetVarStateRecord*>(Record);
	FNetVarObjectRecord* NewRecord = new FNetVarObjectRecord();
	NewRecord->Node = State->Node;                           // +0x08
	NewRecord->ChildIds = MoveTemp(State->ChildIds);         // +0x10 (inlined move, self-check)
	NewRecord->ChildIndices = MoveTemp(State->ChildIndices); // +0x20 (0x14103cac0 + hash move)
	// Allocation stats: untrack the State record (0x1446479d0 {"State", "DataNode", "DataTree", "DirtyDataTree"}, 0x100 bytes) before the delete,
	// then track the new record (0x1446461f0 {"State", "DataNode", "DataTree"}, 0x70 bytes).
	if (NetVarMemoryStatsEnabled())
	{
		NetVarMemoryStatsUntrack(State, 0x100, { FName(TEXT("State")), FName(TEXT("DataNode")), FName(TEXT("DataTree")), FName(TEXT("DirtyDataTree")) });
	}
	delete State;
	if (NetVarMemoryStatsEnabled())
	{
		NetVarMemoryStatsTrack(NewRecord, 0x70, { FName(TEXT("State")), FName(TEXT("DataNode")), FName(TEXT("DataTree")) });
	}
	return NewRecord;
}

// 0x14467ba30 (mc helper #39, decomp scratchpad\mc39\j6.c:1): the inverse of MakeStateRecord.
void FNetVarStoreData::DemoteStateRecord(uint16 Index)
{
	if (Unknown1D0.Contains(Index)) // probe with the result unused, then the found probe + Remove 0x1411c8b00
	{
		Unknown1D0.Remove(Index);
	}
	if (ParentIndices.Contains(Index)) // inlined probe, then a second inlined find for the value
	{
		FNetVarRecord* ParentRecord = Records1.GetData()[ParentIndices[Index]];
		ParentRecord->IsObject();                                        // vslot 2, result unused
		static_cast<FNetVarObjectRecord*>(ParentRecord)->UnknownSlot3(); // vslot 3, result unused
		static_cast<FNetVarStateRecord*>(ParentRecord)->StateChildIds.Remove(Index); // +0x70, 0x14209ed00
	}
	FNetVarRecord* Record = Records1.GetData()[Index];
	Record->IsObject();                                        // vslot 2, result unused
	static_cast<FNetVarObjectRecord*>(Record)->UnknownSlot3(); // vslot 3, result unused
	Records1.GetData()[Index] = NetVarDemoteRecord(Record); // 0x144642cf0(&Record)
}

// 0x144664330 (mc helper #39, decomp scratchpad\mc39\j1.c:1). The three lists are copied first (+0x90, +0x80, +0x70), then walked.
void FNetVarStoreData::CollectPendingChanges(uint16 Index, FNetVarRecord* Record, TArray<FNetVarPendingAdd>& OutAdds, TArray<uint16>& OutRemoves)
{
	FNetVarStateRecord* State = static_cast<FNetVarStateRecord*>(Record);
	const TArray<uint16> Adds = State->PendingAddIds;       // +0x90
	const TArray<uint16> Removes = State->PendingRemoveIds; // +0x80
	const TArray<uint16> Children = State->StateChildIds;   // +0x70
	for (uint16 PendingIndex : Adds)
	{
		OutAdds.Add(FNetVarPendingAdd{ Index, PendingIndex }); // 0x1419aedf0 growth
		UnqueuePendingAdd(Index, PendingIndex);                // 0x1446744b0
	}
	for (uint16 RemovedIndex : Removes)
	{
		OutRemoves.Add(RemovedIndex); // 0x1419aecb0 growth
	}
	for (uint16 ChildIndex : Children)
	{
		FNetVarRecord* ChildRecord = Records1.GetData()[ChildIndex]; // +0x198
		ChildRecord->IsObject();                                        // vslot 2, result unused
		static_cast<FNetVarObjectRecord*>(ChildRecord)->UnknownSlot3(); // vslot 3, result unused
		CollectPendingChanges(ChildIndex, ChildRecord, OutAdds, OutRemoves);
	}
}

// ---------------------------------------------------------------------------------------------------------------------
// (mc helper #52) FNetVarStoreObserver (FNetVarStoreData +0x3B0; decomp scratchpad\mc52\a1.c:769 / 975 / 1131)
// ---------------------------------------------------------------------------------------------------------------------

// 0x144651f00
void FNetVarStoreObserver::OnPendingValueSet(uint16 Index, FNetworkedVariable* Node, uint16 PendingIndex)
{
	if (Values.Contains(Index)) // inlined probe of +0x08
	{
		return;
	}
	FNetVarObservedValue Value;           // Original unset
	Value.OriginalValue.Emplace();        // set, empty: the writer below fills it in place
	Value.Current = FNetVarLocalId(0, PendingIndex);
	FMemoryWriter Writer(Value.OriginalValue.GetValue()); // vtable 0x147357EA8, SetIsSaving(true), SetIsPersistent(false)
	NetVarWriteValue(Writer, Node);       // 0x144662cc0
	Values.Add(Index, MoveTemp(Value));   // Emplace 0x14463e310
}

// 0x144674e60
void FNetVarStoreObserver::OnReplacementUnqueued(uint16 Key, uint16 PendingIndex)
{
	if (!Values.Contains(Key))
	{
		FNetVarObservedValue Value;       // Original unset
		Value.OriginalValue.Emplace();
		Value.Current = FNetVarLocalId(1, Key);
		FMemoryWriter Writer(Value.OriginalValue.GetValue());
		NetVarWriteValue(Writer, Data->Records1.GetData()[Key]->Node); // Data +0x198, record +0x08
		Values.Add(Key, MoveTemp(Value)); // Emplace 0x14463e310
		return;
	}
	// Found: the lookups below are the unchecked re-probes of shipping (FindChecked).
	if (Values.FindChecked(Key).OriginalValue.IsSet()) // +0x18 of the value
	{
		Values.FindChecked(Key).Current = FNetVarLocalId(1, Key);
	}
	else
	{
		Values.FindChecked(Key).Current = FNetVarLocalId(0, PendingIndex);
	}
	const FNetVarObservedValue& Entry = Values.FindChecked(Key);
	// Shipping compares Original's bytes without testing its is-set flag.
	if (!Entry.OriginalValue.IsSet() && Entry.Original.GetValue().PoolSelect == Entry.Current.PoolSelect
		&& Entry.Original.GetValue().Index == Entry.Current.Index)
	{
		Values.Remove(Key); // probe + 0x144674b00
	}
}

// 0x144675d10
void FNetVarStoreObserver::OnPendingAddUnqueued(uint16 ParentIndex, uint16 PendingIndex)
{
	FNetVarObservedAdd Add;
	Add.ParentIndex = ParentIndex;
	Add.PendingIndex = PendingIndex;
	if (AddedChildren.Contains(Add)) // linear search of +0x58
	{
		AddedChildren.Remove(Add); // RemoveAll run compaction (memmove), no shrink
		return;
	}
	FNetworkedVariable* Node = Data->Records0.GetData()[PendingIndex]->Node; // Data +0x1B0, record +0x08
	FNetVarObservedChildKey Key;
	Key.ParentIndex = ParentIndex;
	Key.Name = Node->Name; // +0x30
	if (RemovedChildren.Contains(Key)) // +0x68
	{
		return;
	}
	TArray<uint8> Bytes;
	FMemoryWriter Writer(Bytes);
	NetVarWriteValue(Writer, Node);           // 0x144662cc0
	RemovedChildren.Add(Key, MoveTemp(Bytes)); // Emplace 0x14463e110
}

// 0x144675190 (mc helper #48, pedis 0x144675190..0x144675534): the inverse of QueueReplacement 0x144651410.
void FNetVarStoreData::UnqueueReplacement(uint16 PendingIndex)
{
	const uint16* Found = PendingReplacementTargets.Find(PendingIndex); // +0x360
	if (!Found)
	{
		return;
	}
	const uint16 Index = *Found;
	const uint16 ParentIndex = ParentIndices.FindChecked(Index); // +0xA0, dereferenced unchecked
	FNetVarRecord* PendingRecord = Records0.GetData()[PendingIndex]; // +0x1B0
	FNetVarRecord* ParentRecord = Records1.GetData()[ParentIndex];   // +0x198
	ParentRecord->IsObject();                                        // vslot 2, result unused
	static_cast<FNetVarObjectRecord*>(ParentRecord)->UnknownSlot3(); // vslot 3, result unused
	PendingRecord->IsObject();                                       // vslot 2, result unused
	PendingReplacementIndices.Remove(PendingIndex);   // +0x2C0 (probe + 0x1411c8b00)
	PendingReplacements.Remove(Index);                // +0x310
	PendingReplacementTargets.Remove(PendingIndex);   // +0x360
	static_cast<FNetVarStateRecord*>(ParentRecord)->PendingReplacementIds.Remove(PendingIndex); // +0xA0, 0x14209ed00
	if (Observer) // +0x3B0 (mc helper #52)
	{
		Observer->OnReplacementUnqueued(ParentIndex, PendingIndex); // 0x144674e60 (the parent index, as shipping passes it)
	}
	ReleaseIdleState(ParentIndex); // 0x144672280
}

// 0x144664570 (mc helper #48; decomp scratchpad\mc48\k1.c:1204)
void FNetVarStoreData::CollectPendingReplacements(FNetVarRecord* Record, TArray<FNetVarPendingReplacement>& Out, bool bUnqueue)
{
	FNetVarStateRecord* State = static_cast<FNetVarStateRecord*>(Record);
	const TArray<uint16> Replacements = State->PendingReplacementIds; // +0xA0 copy
	for (uint16 PendingIndex : Replacements)
	{
		// Three inlined probes of PendingReplacementTargets (+0x360); the first two results are unused and the third is dereferenced unchecked.
		Out.Add(FNetVarPendingReplacement{ PendingReplacementTargets.FindChecked(PendingIndex), PendingIndex }); // 0x1419aedf0 growth
	}
	const TArray<uint16> Children = State->StateChildIds; // +0x70 copy
	for (uint16 ChildIndex : Children)
	{
		FNetVarRecord* ChildRecord = Records1.GetData()[ChildIndex]; // +0x198
		ChildRecord->IsObject();                                        // vslot 2, result unused
		static_cast<FNetVarObjectRecord*>(ChildRecord)->UnknownSlot3(); // vslot 3, result unused
		CollectPendingReplacements(ChildRecord, Out, bUnqueue);
	}
	if (bUnqueue)
	{
		for (uint16 PendingIndex : Replacements)
		{
			UnqueueReplacement(PendingIndex); // 0x144675190
		}
	}
}

// 0x144666210 (mc helper #39, decomp scratchpad\mc39\j1.c:140). The parent lookups are unchecked in shipping.
TArray<FString> FNetVarStoreData::GetLocalPath(const FNetVarLocalId& LocalId)
{
	TArray<FString> Path;
	uint8 PoolSelect = LocalId.PoolSelect;
	for (uint16 Index = LocalId.Index; Index != 0;)
	{
		if (PoolSelect != 0)
		{
			Path.Add(Records1.GetData()[Index]->Node->Name.ToString()); // node +0x30
			Index = ParentIndices.FindChecked(Index);
		}
		else
		{
			Path.Add(Records0.GetData()[Index]->Node->Name.ToString());
			if (PendingParents.Contains(Index))
			{
				Index = PendingParents.FindChecked(Index);
				PoolSelect = 0;
			}
			else
			{
				Index = PendingParentLinks.FindChecked(Index);
				PoolSelect = 1;
			}
		}
	}
	Algo::Reverse(Path); // inlined swap loop (Num / 2 swaps of 16-byte elements)
	return Path;
}

// 0x14463d3e0 (mc helper #39, decomp scratchpad\mc39\j5.c:1): the record kind (vslot 1: 0 value, 1 object, 2 State) selects the stats
// untrack, then the deleting dtor (vslot 0, flag 1).
static void NetVarDeleteRecord(FNetVarRecord* Record)
{
	const int32 Kind = Record->UnknownSlot1();
	// Allocation stats untrack per kind: 0 = value record 0x144648170 {"State", "DataNode"} 0x10; 1 = object record 0x1446475f0
	// {"State", "DataNode", "DataTree"} 0x70; 2 = State record 0x1446479d0 {"State", "DataNode", "DataTree", "DirtyDataTree"} 0x100.
	// Other kinds are not untracked.
	if (Kind == 0)
	{
		if (NetVarMemoryStatsEnabled())
		{
			NetVarMemoryStatsUntrack(Record, 0x10, { FName(TEXT("State")), FName(TEXT("DataNode")) });
		}
	}
	else if (Kind == 1)
	{
		if (NetVarMemoryStatsEnabled())
		{
			NetVarMemoryStatsUntrack(Record, 0x70, { FName(TEXT("State")), FName(TEXT("DataNode")), FName(TEXT("DataTree")) });
		}
	}
	else if (Kind == 2)
	{
		if (NetVarMemoryStatsEnabled())
		{
			NetVarMemoryStatsUntrack(Record, 0x100, { FName(TEXT("State")), FName(TEXT("DataNode")), FName(TEXT("DataTree")), FName(TEXT("DirtyDataTree")) });
		}
	}
	delete Record;
}

// 0x14466e1a0 (mc helper #39, decomp scratchpad\mc39\j2.c:1)
void FNetVarStoreData::FreePendingRecord(uint16 PendingIndex)
{
	FNetVarRecord* Record = Records0.GetData()[PendingIndex]; // +0x1B0
	if (Record->IsObject())
	{
		Record->IsObject(); // result unused
		for (uint16 Child : static_cast<FNetVarObjectRecord*>(Record)->ChildIds)
		{
			if (PendingParents.Contains(Child)) // two inlined probes with the result unused, then the found probe + Remove 0x1411c8b00
			{
				PendingParents.Remove(Child);
			}
			FreePendingRecord(Child);
		}
	}
	Records0.GetData()[PendingIndex] = nullptr;
	if (PendingIndex < NextFreeIndex0)
	{
		NextFreeIndex0 = PendingIndex;
	}
	NetVarDeleteRecord(Record); // 0x14463d3e0
}

// 0x144668f70 (mc helper #52; decomp scratchpad\mc52\g1.c:1) (Data, &OutIndex, &Gaps, &NodeSlot; the slot is only read): links one snapshot node (and its subtree) into
// pool 1. A gap run starting at NextFreeIndex1 is skipped first (Count <= 0 moves the cursor by Count; otherwise one step per index, appending a
// null slot whenever the cursor reaches Num). The node stays owned by its slot (the root by RootNode, children by their parent's Children).
static void NetVarLoadSnapshotNode(FNetVarStoreData& Data, uint16& OutIndex, const TMap<uint16, int32>& Gaps, FNetworkedVariable* Node)
{
	const uint16 Cursor = Data.NextFreeIndex1; // +0x190
	if (Gaps.Num() != 0)
	{
		if (const int32* Count = Gaps.Find(Cursor)) // inlined probe twice (Contains, then the found element)
		{
			if (*Count <= 0)
			{
				Data.NextFreeIndex1 = Cursor + *Count;
			}
			else
			{
				for (int32 Step = *Count; Step != 0; --Step)
				{
					if (Data.Records1.Num() == ++Data.NextFreeIndex1)
					{
						Data.Records1.Add(nullptr);
					}
				}
			}
		}
	}
	OutIndex = Data.NextFreeIndex1;
	if (!GNetVarTypeHasChildren.GetData()[Node->Type - 1]) // 0x149C08480, no range check
	{
		FNetVarRecord* Record = NetVarNewValueRecord(); // 0x144642bb0
		Record->Node = Node;
		Data.NodeRecords.Add(Node, Record);             // 0x143fa7f20
		Data.Records1.GetData()[OutIndex] = Record;
		++Data.NextFreeIndex1;
		Data.Records1.Add(nullptr);
		return;
	}
	FNetVarObjectRecord* Record;
	if (Data.NextFreeIndex1 != 0)
	{
		Record = NetVarNewObjectRecord();                 // 0x144642c30
	}
	else
	{
		FNetVarStateRecord* RootRecord = NetVarNewStateRecord(); // 0x144642ec0
		Data.RootRecord = RootRecord;                            // +0x1C8
		Record = RootRecord;
	}
	Record->Node = Node;
	Data.NodeRecords.Add(Node, Record); // 0x143fa7f20
	Data.Records1.GetData()[OutIndex] = Record;
	++Data.NextFreeIndex1;
	Data.Records1.Add(nullptr);
	for (const FNetVarNodePtr& Child : static_cast<FNetworkedObjectBase*>(Node)->Children) // +0x88 read directly
	{
		uint16 ChildIndex;
		NetVarLoadSnapshotNode(Data, ChildIndex, Gaps, Child.Get()); // shipping passes the slot (&Child)
		Data.ParentIndices.Add(ChildIndex, OutIndex);          // 0x141e2a900 on +0xA0
		Record->ChildIds.Add(ChildIndex);                       // +0x10 (0x140fccb00 growth)
		Record->ChildIndices.Add(Child->Name, ChildIndex);      // +0x20, 0x14463ef40 (node +0x30)
	}
}

// 0x144655cf0 (mc helper #52; decomp scratchpad\mc52\f1.c:84)
void FNetVarStoreData::LoadSnapshot(TArray<FNetVarMessage3Entry> Gaps, FNetVarNodePtr& Root)
{
	NetVarDeleteRecord(Records1.GetData()[0]); // 0x14463d3e0 on the linked root record
	Records1.Empty();                          // Num = 0, then 0x140fb5740(.., 0) when Max != 0
	Records1.Add(nullptr);
	NextFreeIndex1 = 0;                        // +0x190
	TMap<uint16, int32> GapMap;                // TSet stride 16
	for (const FNetVarMessage3Entry& Gap : Gaps)
	{
		GapMap.Add(Gap.Unknown00, Gap.Unknown04); // 0x142f0cff0 (replaces on a duplicate key)
	}
	FNetworkedVariable* NewRoot = Root.Release();
	{
		FNetVarNodePtr OldRoot(RootNode); // +0x1C0 released through the destroy table (0x14957D570, type range-checked)
	}
	RootNode = static_cast<FNetworkedObject*>(NewRoot);
	uint16 RootIndex;
	NetVarLoadSnapshotNode(*this, RootIndex, GapMap, RootNode); // 0x144668f70 (shipping passes the slot &RootNode)
	if (Records1.GetData()[NextFreeIndex1] != nullptr)
	{
		for (++NextFreeIndex1; NextFreeIndex1 < Records1.Num(); ++NextFreeIndex1)
		{
			if (Records1.GetData()[NextFreeIndex1] == nullptr)
			{
				break;
			}
		}
		Records1.Add(nullptr); // unconditional in this branch
	}
} // GapMap and Gaps freed

// 0x144657d20 (decomp of this pass)
FNetVarIndex FNetVarStoreData::UnlinkToPending(uint16 Index)
{
	FNetVarRecord* Record = Records1.GetData()[Index]; // +0x198
	Records1.GetData()[Index] = nullptr;
	if (Index < NextFreeIndex1) // +0x190
	{
		NextFreeIndex1 = Index;
	}
	const FNetVarIndex PendingIndex = AddPendingRecord(Record); // 0x1446520a0
	if (!Record->IsObject()) // vslot 2
	{
		return PendingIndex;
	}
	Record->IsObject();                                        // vslot 2, result unused
	static_cast<FNetVarObjectRecord*>(Record)->UnknownSlot3(); // vslot 3, result unused
	FNetVarObjectRecord* Object = static_cast<FNetVarObjectRecord*>(Record);
	for (uint16& ChildId : Object->ChildIds) // +0x10
	{
		FNetVarRecord* ChildRecord = Records1.GetData()[ChildId];
		if (ParentIndices.Contains(ChildId)) // inlined probe, then Remove 0x1411c8b00
		{
			ParentIndices.Remove(ChildId);
		}
		ChildId = UnlinkToPending(ChildId).Value;                             // recursion, written back in place
		PendingParents.Add(ChildId, PendingIndex.Value);                      // +0xF0, 0x14463d780
		Object->ChildIndices.FindChecked(ChildRecord->Node->Name) = ChildId;  // +0x20 (unchecked lookup by the child's name)
	}
	return PendingIndex;
}

// 0x14466de50 (decomp of this pass)
void FNetVarStoreData::UnlinkNode(uint16 ParentIndex, uint16 Index)
{
	FNetVarRecord* ParentRecord = Records1.GetData()[ParentIndex];
	FNetVarObjectRecord* ParentObject = static_cast<FNetVarObjectRecord*>(ParentRecord);
	ParentRecord->IsObject(); // vslot 2, result unused
	if (ParentObject->UnknownSlot3()) // vslot 3: State record
	{
		ParentObject->UnknownSlot3(); // result unused
		static_cast<FNetVarStateRecord*>(ParentRecord)->PendingRemoveIds.Remove(Index); // +0x80, 0x1440fed00
	}
	if (IsPendingRemove(Index) && PendingRemoveIndices.Contains(Index)) // 0x14466a4c0, then the probe + Remove 0x1411c8b00 (+0x270)
	{
		PendingRemoveIndices.Remove(Index);
	}
	if (const uint16* Parent = ParentIndices.Find(Index)) // +0xA0: only an entry that points at ParentIndex is dropped
	{
		if (*Parent == ParentIndex)
		{
			ParentIndices.Remove(Index); // 0x1411c8b00
		}
	}
	const FName Name = Records1.GetData()[Index]->Node->Name; // record +0x08 -> node +0x30
	ParentObject->ChildIds.Remove(Index);   // +0x10, 0x1440fed00
	ParentObject->ChildIndices.Remove(Name); // +0x20
	FNetworkedObjectBase* ParentNode = static_cast<FNetworkedObjectBase*>(ParentObject->Node); // +0x08
	const int32 Slot = ParentNode->ChildIndices.FindChecked(Name); // +0x38, unchecked lookup
	FNetVarNodePtr ChildNode(ParentNode->Children[Slot].Release()); // +0x88 slot nulled; released through the destroy table at the end
	ParentNode->RemoveChild(ChildNode.Get());                       // 0x144675a70
	const FNetVarIndex PendingIndex = UnlinkToPending(Index);       // 0x144657d20
	FreePendingRecord(PendingIndex.Value);                          // 0x14466e1a0
	if (ParentObject->UnknownSlot3() && ParentIndex != 0)           // the same record pointer, re-read from Records1 in shipping
	{
		ReleaseIdleState(ParentIndex); // inlined in shipping: vslots 2/3, IsStateRecord 0x14466a3b0, the four State lists empty -> 0x14467ba30
	}
}

// 0x14466e370 (mc helper #39, decomp scratchpad\mc39\j1.c:342)
FNetVarNodePtr FNetVarStoreData::TakePendingNode(uint16 PendingIndex)
{
	FreePendingRecord(PendingIndex); // 0x14466e1a0
	FNetworkedVariable* Node = PendingNodes.FindChecked(PendingIndex).Release(); // unchecked lookup, value nulled in place
	PendingNodes.Remove(PendingIndex); // found probe + 0x144674c50 (runs the deleter on the now-null value)
	return FNetVarNodePtr(Node);
}

// ---------------------------------------------------------------------------------------------------------------------
// (mc helper #56) Node replacement and pending removals (decomp scratchpad\mc49\d1.c:183, scratchpad\mc56\a1.c, a2.c, a3.c)
// ---------------------------------------------------------------------------------------------------------------------

// 0x144665c00
FNetVarIndex FNetVarStoreData::GetPendingReplacement(uint16 Index) const
{
	return FNetVarIndex(PendingReplacements.FindChecked(Index)); // +0x310 probe; a miss reads through null in shipping
}

// 0x14466a4c0
bool FNetVarStoreData::IsPendingRemove(uint16 Index) const
{
	return PendingRemoveIndices.Contains(Index); // inlined probe of +0x270
}

// 0x144663fc0
bool FNetVarStateRecord::FindPendingAdd(FName Name, uint16& OutPendingIndex) const
{
	const uint16* PendingIndex = PendingAddsByName.Find(Name); // +0xB0
	if (PendingIndex == nullptr)
	{
		return false;
	}
	if (!PendingAddIds.Contains(*PendingIndex)) // +0x90, linear search
	{
		return false;
	}
	OutPendingIndex = *PendingIndex;
	return true;
}

// 0x144674740
void FNetVarStoreData::UnqueueSubtreeAdds(uint16 Index)
{
	if (!IsStateRecord(Index)) // 0x14466a3b0
	{
		return;
	}
	FNetVarRecord* Record = Records1.GetData()[Index]; // +0x198
	Record->IsObject();                                        // vslot 2, result unused
	static_cast<FNetVarObjectRecord*>(Record)->UnknownSlot3(); // vslot 3, result unused
	const TArray<uint16> StateChildren = static_cast<FNetVarStateRecord*>(Record)->StateChildIds; // +0x70 copy
	for (uint16 Child : StateChildren)
	{
		UnqueueSubtreeAdds(Child);
	}
	FNetVarRecord* Again = Records1.GetData()[Index];
	Again->IsObject(); // result unused
	if (static_cast<FNetVarObjectRecord*>(Again)->UnknownSlot3())
	{
		static_cast<FNetVarObjectRecord*>(Again)->UnknownSlot3(); // result unused
		const TArray<uint16> PendingAdds = static_cast<FNetVarStateRecord*>(Again)->PendingAddIds; // +0x90 copy
		for (uint16 PendingIndex : PendingAdds)
		{
			UnqueuePendingAdd(Index, PendingIndex); // 0x1446744b0
		}
	}
}

// 0x14467ce40
void FNetVarStoreData::QueuePendingRemove(uint16 ParentIndex, uint16 ChildIndex)
{
	if (IsPendingRemove(ChildIndex)) // 0x14466a4c0
	{
		return;
	}
	if (IsStateRecord(ChildIndex))
	{
		UnqueueSubtreeAdds(ChildIndex); // 0x144674740
	}
	if (!IsStateRecord(ParentIndex))
	{
		MakeStateRecord(ParentIndex); // 0x14466b640
	}
	FNetVarRecord* ParentRecord = Records1.GetData()[ParentIndex];
	ParentRecord->IsObject();                                        // vslot 2, result unused
	static_cast<FNetVarObjectRecord*>(ParentRecord)->UnknownSlot3(); // vslot 3, result unused
	if (!IsPendingRemove(ParentIndex)) // shipping tests the PARENT here
	{
		PendingRemoveIndices.Add(ChildIndex); // 0x14463d670
	}
	if (Observer) // +0x3B0
	{
		Observer->QueuedRemoves.Add(ChildIndex); // +0xB8 (0x1419aecb0 growth)
	}
	if (!IsPendingRemove(ParentIndex))
	{
		static_cast<FNetVarStateRecord*>(ParentRecord)->PendingRemoveIds.Add(ChildIndex); // +0x80 (0x140fccb00 growth)
	}
}

// 0x14467bc10
void FNetVarStoreData::UnqueuePendingRemove(uint16 ParentIndex, uint16 ChildIndex)
{
	FNetVarRecord* ParentRecord = Records1.GetData()[ParentIndex];
	ParentRecord->IsObject();                                        // vslot 2, result unused
	static_cast<FNetVarObjectRecord*>(ParentRecord)->UnknownSlot3(); // vslot 3, result unused
	if (PendingRemoveIndices.Contains(ChildIndex)) // inlined probe, then Remove 0x1411c8b00
	{
		PendingRemoveIndices.Remove(ChildIndex);
	}
	static_cast<FNetVarObjectRecord*>(ParentRecord)->UnknownSlot3(); // result unused
	static_cast<FNetVarStateRecord*>(ParentRecord)->PendingRemoveIds.Remove(ChildIndex); // +0x80, 0x14209ed00
	if (Observer != nullptr && Observer->QueuedRemoves.Num() != 0) // +0x3B0, +0xC0
	{
		Observer->QueuedRemoves.Remove(ChildIndex); // inlined RemoveAll (no shrink)
	}
	ReleaseIdleState(ParentIndex); // 0x144672280
}

// 0x144648570 (mc helper #56, decomp scratchpad\mc56\a3.c:1): NetVarMarkPendingAdd 0x1446483e0 without the IsPendingAdd test (same
// (Data, Index, &Ctx) shape; one reference passed here, as there).
static void NetVarMarkPendingAddSubtree(FNetVarStoreData& Data, uint16 PendingIndex)
{
	Data.PendingAddIndices.Add(PendingIndex); // 0x14463d670 on +0x220
	FNetVarRecord* Record = Data.Records0.GetData()[PendingIndex]; // +0x1B0
	if (Record->IsObject())
	{
		Record->IsObject(); // result unused
		for (uint16 Child : static_cast<FNetVarObjectRecord*>(Record)->ChildIds)
		{
			NetVarMarkPendingAddSubtree(Data, Child);
		}
	}
}

// 0x1446525f0 (mc helper #56, decomp scratchpad\mc56\a3.c:32; shipping: a member, this = the data block): moves pending node ChildPendingIndex
// out of PendingNodes and under pending node ParentPendingIndex (records and nodes). Name INFERRED.
static void NetVarLinkPendingToPending(FNetVarStoreData& Data, uint16 ParentPendingIndex, uint16 ChildPendingIndex)
{
	FNetworkedVariable* ChildNode = Data.PendingNodes.FindChecked(ChildPendingIndex).Release(); // unchecked find, value nulled in place
	if (Data.PendingNodes.Contains(ChildPendingIndex)) // found probe, then Remove 0x144674c50
	{
		Data.PendingNodes.Remove(ChildPendingIndex);
	}
	FNetVarRecord* ParentRecord = Data.Records0.GetData()[ParentPendingIndex]; // +0x1B0
	FNetVarRecord* ChildRecord = Data.Records0.GetData()[ChildPendingIndex];
	ParentRecord->IsObject(); // result unused
	Data.PendingParents.Add(ChildPendingIndex, ParentPendingIndex); // +0xF0, 0x14463d780
	FNetVarObjectRecord* ParentObjectRecord = static_cast<FNetVarObjectRecord*>(ParentRecord);
	ParentObjectRecord->ChildIds.Add(ChildPendingIndex);                                  // +0x10
	ParentObjectRecord->ChildIndices.Add(ChildRecord->Node->Name, ChildPendingIndex);     // +0x20, 0x14463ef40
	FNetworkedObjectBase* ParentNode = static_cast<FNetworkedObjectBase*>(ParentRecord->Node);
	const int32 ChildPosition = ParentNode->Children.Add(FNetVarNodePtr(ChildNode));      // +0x88
	ParentNode->ChildIndices.Add(ChildNode->Name, ChildPosition);                         // +0x38, 0x141031ca0
	if (ChildRecord->IsObject())
	{
		ChildRecord->IsObject();                                        // result unused
		static_cast<FNetVarObjectRecord*>(ChildRecord)->UnknownSlot3(); // result unused
	}
}

// 0x14466d9c0 (mc helper #56, decomp scratchpad\mc56\a2.c:90)
void FNetVarStoreData::AddPendingChildToPending(uint16 ParentPendingIndex, uint16 ChildPendingIndex)
{
	if (IsPendingAdd(ParentPendingIndex)) // 0x14466a440
	{
		PendingAddIndices.Add(ChildPendingIndex); // 0x14463d670 on +0x220
		FNetVarRecord* Record = Records0.GetData()[ChildPendingIndex];
		if (Record->IsObject())
		{
			Record->IsObject(); // result unused
			for (uint16 Child : static_cast<FNetVarObjectRecord*>(Record)->ChildIds)
			{
				NetVarMarkPendingAddSubtree(*this, Child); // 0x144648570
			}
		}
	}
	NetVarLinkPendingToPending(*this, ParentPendingIndex, ChildPendingIndex); // 0x1446525f0
}

// 0x14467d010 (decomp scratchpad\mc49\d1.c:183)
void FNetVarStoreData::ReplaceNode(FNetVarNodePtr NewNode, uint16 Index, bool bRemoveMissing, TSet<FName> Exclude)
{
	FNetVarRecord* Record = Records1.GetData()[Index]; // +0x198
	if (NewNode->Type != Record->Node->Type)          // byte +0x18
	{
		return; // NewNode (type-table release) and Exclude are destroyed as parameters
	}
	if (!GNetVarTypeHasChildren.GetData()[NewNode->Type - 1]) // no range check in shipping
	{
		Record->IsObject(); // vslot 2, result unused
		if (HasPendingReplacement(Index)) // 0x144668320
		{
			const uint16 PendingIndex = GetPendingReplacement(Index).Value; // 0x144665c00
			FNetworkedVariable* PendingNode = Records0.GetData()[PendingIndex]->Node; // +0x1B0
			if (NewNode->Type >= GNetVarEqualFns.Num() || !GNetVarEqualFns.GetData()[NewNode->Type](NewNode.Get(), PendingNode))
			{
				if (Observer) // +0x3B0
				{
					Observer->OnPendingValueSet(Index, PendingNode, PendingIndex); // 0x144651f00
				}
				if (PendingNode->Type < GNetVarAssignFns.Num())
				{
					GNetVarAssignFns.GetData()[PendingNode->Type](PendingNode, NewNode.Get());
				}
			}
			return;
		}
		if (NewNode->Type >= GNetVarEqualFns.Num() || !GNetVarEqualFns.GetData()[NewNode->Type](NewNode.Get(), Record->Node))
		{
			const FNetVarIndex PendingIndex = AddPendingNode(NewNode); // 0x144672d60 (takes the node)
			QueueReplacement(Index, PendingIndex.Value);               // 0x144651410
		}
		return;
	}
	if (!Record->IsObject())
	{
		return;
	}
	FNetworkedObjectBase* NewObject = static_cast<FNetworkedObjectBase*>(NewNode.Get());
	if (!GNetVarTypeHasChildren.GetData()[NewObject->Type - 1])
	{
		return;
	}
	TArray<FNetVarNodePtr> NewChildren = MoveTemp(NewObject->Children); // +0x88 taken (data, num and max zeroed)
	TSet<FName> NewNames;
	for (const FNetVarNodePtr& Child : NewChildren)
	{
		NewNames.Add(Child->Name); // 0x141030910 (node +0x30)
	}
	NewObject->ChildIndices.Empty(); // +0x38 (inlined Empty(0))

	for (FNetVarNodePtr& Child : NewChildren)
	{
		const FName ChildName = Child->Name;
		if (Exclude.Contains(ChildName))
		{
			continue;
		}
		FNetVarObjectRecord* ParentRecord = static_cast<FNetVarObjectRecord*>(Records1.GetData()[Index]); // re-read every iteration
		ParentRecord->IsObject(); // result unused
		if (!ParentRecord->UnknownSlot3())
		{
			if (ParentRecord->ChildIndices.Contains(ChildName)) // +0x20
			{
				const uint16 ChildIndex = ParentRecord->ChildIndices.FindChecked(ChildName);
				ReplaceNode(MoveTemp(Child), ChildIndex, bRemoveMissing, TSet<FName>());
			}
			else
			{
				MakeStateRecord(Index); // 0x14466b640
				const FNetVarIndex PendingIndex = AddPendingNode(Child); // 0x144672d60
				QueuePendingAdd(Index, PendingIndex.Value);              // 0x14467cca0
			}
			continue;
		}
		FNetVarStateRecord* StateRecord = static_cast<FNetVarStateRecord*>(ParentRecord);
		StateRecord->UnknownSlot3(); // result unused
		if (StateRecord->ChildIndices.Contains(ChildName))
		{
			const uint16 ChildIndex = StateRecord->ChildIndices.FindChecked(ChildName);
			if (StateRecord->PendingRemoveIds.Contains(ChildIndex)) // +0x80, linear search
			{
				UnqueuePendingRemove(Index, ChildIndex); // 0x14467bc10
			}
			ReplaceNode(MoveTemp(Child), ChildIndex, bRemoveMissing, TSet<FName>());
			continue;
		}
		uint16 PendingIndex;
		if (!StateRecord->FindPendingAdd(ChildName, PendingIndex)) // 0x144663fc0
		{
			const FNetVarIndex NewPendingIndex = AddPendingNode(Child);
			QueuePendingAdd(Index, NewPendingIndex.Value);
		}
		else
		{
			ReplacePendingNode(MoveTemp(Child), PendingIndex, bRemoveMissing, TSet<FName>()); // 0x14467dd90
		}
	}

	if (!bRemoveMissing)
	{
		return; // NewNames, NewChildren (each remaining child released), NewNode and Exclude destroyed
	}
	FNetVarRecord* CopyRecord = Records1.GetData()[Index];
	CopyRecord->IsObject(); // result unused
	const TMap<FName, uint16> OldChildren = static_cast<FNetVarObjectRecord*>(CopyRecord)->ChildIndices; // copy 0x142fb3590
	FNetVarRecord* TestRecord = Records1.GetData()[Index];
	TestRecord->IsObject(); // result unused
	const bool bIsState = static_cast<FNetVarObjectRecord*>(TestRecord)->UnknownSlot3();
	for (const TPair<FName, uint16>& Pair : OldChildren)
	{
		if (Exclude.Contains(Pair.Key) || NewNames.Contains(Pair.Key))
		{
			continue;
		}
		if (!IsPendingRemove(Pair.Value)) // 0x14466a4c0
		{
			QueuePendingRemove(Index, Pair.Value); // 0x14467ce40
		}
	}
	if (bIsState)
	{
		FNetVarRecord* StateRecord = Records1.GetData()[Index];
		StateRecord->IsObject();                                        // result unused
		static_cast<FNetVarObjectRecord*>(StateRecord)->UnknownSlot3(); // result unused
		const TArray<uint16> PendingAdds = static_cast<FNetVarStateRecord*>(StateRecord)->PendingAddIds; // +0x90 copy
		for (uint16 PendingIndex : PendingAdds)
		{
			const FName PendingName = Records0.GetData()[PendingIndex]->Node->Name; // +0x1B0, node +0x30
			if (Exclude.Contains(PendingName) || NewNames.Contains(PendingName))
			{
				continue;
			}
			UnqueuePendingAdd(Index, PendingIndex); // 0x1446744b0
		}
	}
}

// 0x14467dd90
void FNetVarStoreData::ReplacePendingNode(FNetVarNodePtr NewNode, uint16 PendingIndex, bool bRemoveMissing, TSet<FName> Exclude)
{
	FNetVarRecord* Record = Records0.GetData()[PendingIndex]; // +0x1B0
	if (NewNode->Type != Record->Node->Type)
	{
		return;
	}
	if (!GNetVarTypeHasChildren.GetData()[NewNode->Type - 1])
	{
		if (Record->Node->Type < GNetVarAssignFns.Num())
		{
			GNetVarAssignFns.GetData()[Record->Node->Type](Record->Node, NewNode.Get()); // 0x14957CD30
		}
		return;
	}
	if (!Record->IsObject())
	{
		return;
	}
	Record->IsObject(); // result unused
	FNetVarObjectRecord* ObjectRecord = static_cast<FNetVarObjectRecord*>(Record);
	if (ObjectRecord->UnknownSlot3()) // State records are left alone
	{
		return;
	}
	FNetworkedObjectBase* NewObject = static_cast<FNetworkedObjectBase*>(NewNode.Get());
	if (!GNetVarTypeHasChildren.GetData()[NewObject->Type - 1])
	{
		return;
	}
	TArray<FNetVarNodePtr> NewChildren = MoveTemp(NewObject->Children); // +0x88 taken
	TSet<FName> NewNames;
	for (const FNetVarNodePtr& Child : NewChildren)
	{
		NewNames.Add(Child->Name); // 0x141030910
	}
	NewObject->ChildIndices.Empty(); // +0x38
	Record->IsObject(); // result unused
	for (FNetVarNodePtr& Child : NewChildren)
	{
		const FName ChildName = Child->Name;
		if (ObjectRecord->ChildIndices.Contains(ChildName)) // +0x20 (Exclude is not consulted here)
		{
			const uint16 ChildIndex = ObjectRecord->ChildIndices.FindChecked(ChildName);
			ReplacePendingNode(MoveTemp(Child), ChildIndex, bRemoveMissing, TSet<FName>());
		}
		else
		{
			const FNetVarIndex ChildPendingIndex = AddPendingNode(Child); // 0x144672d60
			AddPendingChildToPending(PendingIndex, ChildPendingIndex.Value); // 0x14466d9c0
		}
	}
	if (!bRemoveMissing)
	{
		return;
	}
	// Shipping walks the record's own ChildIndices with a plain bit iterator while removing from it (sparse removal keeps the other slots).
	for (TMap<FName, uint16>::TConstIterator It = ObjectRecord->ChildIndices.CreateConstIterator(); It; ++It)
	{
		const uint16 ChildIndex = It.Value();
		if (NewNames.Contains(It.Key()))
		{
			continue;
		}
		if (IsPendingAdd(PendingIndex)) // 0x14466a440 (tests the parent)
		{
			FNetVarRecord* ParentRecord = Records0.GetData()[PendingIndex];
			ParentRecord->IsObject();                                        // result unused
			static_cast<FNetVarObjectRecord*>(ParentRecord)->UnknownSlot3(); // result unused
			FNetVarRecord* ChildRecord = Records0.GetData()[ChildIndex];
			static_cast<FNetVarObjectRecord*>(ParentRecord)->ChildIds.Remove(ChildIndex);                 // +0x10, 0x14209ed00
			static_cast<FNetVarObjectRecord*>(ParentRecord)->ChildIndices.Remove(ChildRecord->Node->Name); // +0x20, 0x141d93b50
			NetVarUnmarkPendingAdd(*this, ChildIndex); // 0x1446482f0
		}
	}
}

// 0x1446443b0 (bin0 helper #13, pedis scratchpad\bin0h13\set.asm)
void NetVarSetBool(const FNetVarRef& Ref, const bool& Value)
{
	FNetworkedVariable* Node = NetVarRecordOf(Ref.Id)->Node;
	if (Node->Type != 2) // literal 2 (= GNetVarTypeId_Bool)
	{
		return;
	}
	FNetVarStoreData* Data = Ref.Id.StoreData;
	const uint16 Index = Ref.Id.Local.Index;
	if (Data->HasPendingReplacement(Index)) // 0x144668320
	{
		const uint16 PendingIndex = Data->PendingReplacements.FindChecked(Index); // unchecked in shipping
		if (Data->Observer) // +0x3B0 (mc helper #52, pedis 0x1446444b1)
		{
			Data->Observer->OnPendingValueSet(Index, Data->Records0.GetData()[PendingIndex]->Node, PendingIndex); // 0x144651f00
		}
		static_cast<FNetworkedBool*>(Ref.Id.Store->Data.Records0.GetData()[PendingIndex]->Node)->Value = Value; // Store +0x1B8, node +0x38
		return;
	}
	if (static_cast<FNetworkedBool*>(Node)->Value == Value) // byte +0x38
	{
		return;
	}
	FNetVarNodePtr NewNode(new FNetworkedBool(Node->Name, Value)); // Malloc 0x40 (null-checked), ctor 0x14464c150 type 2, +0x3C = 0
	NetVarTrackBoolAllocation(NewNode.Get());                      // 0x144647ed0
	const FNetVarIndex PendingIndex = Data->AddPendingNode(NewNode); // 0x144672d60 (takes ownership; the emptied pointer is released after)
	Data->QueueReplacement(Index, PendingIndex.Value);            // 0x144651410
}

// 0x144643f30 (mc helper #1, pedis scratchpad\mc1\f_0x144643f30.txt)
void NetVarSetNumber(const FNetVarRef& Ref, const float& Value)
{
	FNetworkedVariable* Node = NetVarRecordOf(Ref.Id)->Node;
	if (Node->Type != 3) // literal 3 (= GNetVarTypeId_Number)
	{
		return;
	}
	FNetVarStoreData* Data = Ref.Id.StoreData;
	const uint16 Index = Ref.Id.Local.Index;
	if (Data->HasPendingReplacement(Index)) // 0x144668320
	{
		const uint16 PendingIndex = Data->PendingReplacements.FindChecked(Index); // unchecked in shipping
		if (Data->Observer) // +0x3B0 (mc helper #52, pedis 0x144644029)
		{
			Data->Observer->OnPendingValueSet(Index, Data->Records0.GetData()[PendingIndex]->Node, PendingIndex); // 0x144651f00
		}
		static_cast<FNetworkedNumber*>(Ref.Id.Store->Data.Records0.GetData()[PendingIndex]->Node)->Value = Value; // Store +0x1B8, node +0x38
		return;
	}
	if (Value == static_cast<FNetworkedNumber*>(Node)->Value) // ucomiss / je
	{
		return;
	}
	FNetVarNodePtr NewNode(new FNetworkedNumber(Node->Name, Value)); // Malloc 0x48 (null-checked), ctor 0x14464c150 type 3, +0x3C = 0
	NetVarTrackNumberAllocation(NewNode.Get());                      // 0x144647db0
	const FNetVarIndex PendingIndex = Data->AddPendingNode(NewNode);   // 0x144672d60
	Data->QueueReplacement(Index, PendingIndex.Value);               // 0x144651410
}

// 0x144644120 (mc helper #1, pedis scratchpad\mc1\f_0x144644120.txt)
void NetVarSetString(const FNetVarRef& Ref, const FString& Value)
{
	FNetworkedVariable* Node = NetVarRecordOf(Ref.Id)->Node;
	if (Node->Type != 4) // literal 4 (= GNetVarTypeId_String)
	{
		return;
	}
	FNetVarStoreData* Data = Ref.Id.StoreData;
	const uint16 Index = Ref.Id.Local.Index;
	if (Data->HasPendingReplacement(Index)) // 0x144668320
	{
		const uint16 PendingIndex = Data->PendingReplacements.FindChecked(Index); // unchecked in shipping
		if (Data->Observer) // +0x3B0 (mc helper #52, pedis 0x144644226)
		{
			Data->Observer->OnPendingValueSet(Index, Data->Records0.GetData()[PendingIndex]->Node, PendingIndex); // 0x144651f00
		}
		// Shipping: copy Value (0x140fbd730), assign the copy by (Data, Len) (0x140fc1250 = FString range assign), free the copy.
		const FString Copy = Value;
		static_cast<FNetworkedString*>(Ref.Id.Store->Data.Records0.GetData()[PendingIndex]->Node)->Value = FStringView(Copy);
		return;
	}
	if (static_cast<FNetworkedString*>(Node)->Value == Value) // Len compare + Stricmp 0x140ff44f0
	{
		return;
	}
	// Shipping re-reads the record (NetVarRecordOf(Ref.Id)) for the name here; same node.
	FNetVarNodePtr NewNode(new FNetworkedString(NetVarRecordOf(Ref.Id)->Node->Name, Value)); // Malloc 0x50, 0x14464c150 type 4, +0x48 = 0x200
	NetVarTrackStringAllocation(NewNode.Get());                      // 0x144647e40
	const FNetVarIndex PendingIndex = Data->AddPendingNode(NewNode);   // 0x144672d60
	Data->QueueReplacement(Index, PendingIndex.Value);               // 0x144651410
}

// 0x1446445a0 (mc helper #56, decomp scratchpad\mc56\a1.c:899). Unlike the other setters there is no type check.
void NetVarSetVector(const FNetVarRef& Ref, const FVector& Value)
{
	FNetVarStoreData* Data = Ref.Id.StoreData;
	const uint16 Index = Ref.Id.Local.Index;
	if (Data->HasPendingReplacement(Index)) // 0x144668320
	{
		const uint16 PendingIndex = Data->PendingReplacements.FindChecked(Index); // inlined probe, unchecked in shipping
		if (Data->Observer) // +0x3B0
		{
			Data->Observer->OnPendingValueSet(Index, Data->Records0.GetData()[PendingIndex]->Node, PendingIndex); // 0x144651f00 (call 0x144644659)
		}
		static_cast<FNetworkedVector3*>(Ref.Id.Store->Data.Records0.GetData()[PendingIndex]->Node)->Value = Value; // Store +0x1B8, node +0x38
		return;
	}
	FNetworkedVariable* Node = NetVarRecordOf(Ref.Id)->Node;
	if (Value.X == static_cast<FNetworkedVector3*>(Node)->Value.X && Value.Y == static_cast<FNetworkedVector3*>(Node)->Value.Y
		&& Value.Z == static_cast<FNetworkedVector3*>(Node)->Value.Z) // three double compares (+0x38 / +0x40 / +0x48)
	{
		return;
	}
	FNetVarNodePtr NewNode(new FNetworkedVector3(Node->Name, Value)); // Malloc 0x50 (null-checked), ctor 0x14464c150 type 7, vtable 0x148020950
	NetVarTrackVector3Allocation(NewNode.Get());                      // 0x1446480e0
	const FNetVarIndex PendingIndex = Data->AddPendingNode(NewNode);    // 0x144672d60
	Data->QueueReplacement(Index, PendingIndex.Value);                // 0x144651410
}

// 0x144640580 (mc helper #1, pedis scratchpad\mc1\f_0x144640580.txt)
bool NetVarGetBool(const FNetVarRef& Ref)
{
	FNetVarStoreData* Data = Ref.Id.StoreData;
	const uint16 Index = Ref.Id.Local.Index;
	FNetVarRecord* Record;
	if (Data->HasPendingReplacement(Index)) // 0x144668320
	{
		Record = Data->Records0.GetData()[Data->PendingReplacements.FindChecked(Index)]; // StoreData +0x1B0; lookup unchecked in shipping
	}
	else
	{
		Record = NetVarRecordOf(Ref.Id);
	}
	return static_cast<FNetworkedBool*>(Record->Node)->Value; // +0x38
}

// 0x1446b2280 (mc helper #1): NetVarGetBool with a float load
float NetVarGetNumber(const FNetVarRef& Ref)
{
	FNetVarStoreData* Data = Ref.Id.StoreData;
	const uint16 Index = Ref.Id.Local.Index;
	FNetVarRecord* Record;
	if (Data->HasPendingReplacement(Index))
	{
		Record = Data->Records0.GetData()[Data->PendingReplacements.FindChecked(Index)];
	}
	else
	{
		Record = NetVarRecordOf(Ref.Id);
	}
	return static_cast<FNetworkedNumber*>(Record->Node)->Value;
}

// 0x1446b2360 (mc helper #1): same, returns a copy of the string (0x140fbd730 into the return slot)
FString NetVarGetString(const FNetVarRef& Ref)
{
	FNetVarStoreData* Data = Ref.Id.StoreData;
	const uint16 Index = Ref.Id.Local.Index;
	FNetVarRecord* Record;
	if (Data->HasPendingReplacement(Index))
	{
		Record = Data->Records0.GetData()[Data->PendingReplacements.FindChecked(Index)];
	}
	else
	{
		Record = NetVarRecordOf(Ref.Id);
	}
	return static_cast<FNetworkedString*>(Record->Node)->Value;
}

// 0x14467c580 (bin0 helper #13; decomp scratchpad\bin0h13\j1.c:545)
void NetVarApplyValueUpdates(FNetVarStoreInstance* Instance, const TArray<FNetVarValueUpdate>& Updates)
{
	for (const FNetVarValueUpdate& Update : Updates)
	{
		FNetVarRecord* Record = Instance->Store->Data.Records1.GetData()[Update.Index]; // Store +0x1A0
		if (!Record)
		{
			break;
		}
		// FMemoryReader(Data) inlined: FArchive ctor 0x141121be0, vtable 0x147357C38, LimitSize INT64_MAX, SetIsLoading(true) 0x141125630,
		// SetIsPersistent(false) (vslot 30); dtor 0x141121ef0.
		FMemoryReader Reader(Update.Data);
		FNetVarReadContext Context;
		Context.Ar = &Reader;
		FNetworkedVariable* Node = Record->Node;
		uint8 Type = Node->Type;
		Reader << Type; // fast path or vslot 46 Serialize(1 byte)
		if (Type < GNetVarReadFns.Num())
		{
			GNetVarReadFns[Type](&Context, Node);
		}
		Instance->System->SubscriptionRegistry->NotifyPropertyChanged(Instance->Store, Update.Index); // 0x14465d010 (System +0x80)
	}
}

// 0x144651640
void FNetVarStoreSet::OnChildAdded(const FNetVarId& ParentId, const FNetVarId& ChildId)
{
	const FNetVarId Resolved = ResolveId(ParentId); // 0x144663ed0
	if (ParentId == Resolved)
	{
		Tracker->Unknown144670570(ParentId, ChildId);
		const FName ChildName = (ChildId.Local.PoolSelect == 0 ? ChildId.StoreData->Records0 : ChildId.StoreData->Records1)
			.GetData()[ChildId.Local.Index]->Node->Name;
		const TOptional<FNetVarId> Found = ParentId.FindChildIdCached(ChildName); // 0x144664bd0
		if (UpdateChildCache(ParentId, ChildId) && Found.IsSet()) // 0x144668820
		{
			// Shipping copies the cache entry (0x1446495b0; both lookups unchecked) and frees the copy after the call; it is not passed on.
			const FNetVarChildCacheEntry Entry = ParentId.Store->Data.ChildCache.FindChecked(ParentId.Local.Index).FindChecked(ChildName);
			SwitchActiveChild(ParentId, ParentId, Found.GetValue(), ChildId); // 0x14466e740 (rdx/r8 = &ParentId, r9 = &Found, [rsp+20] = &ChildId)
		}
	}
}

// 0x144663ed0
FNetVarId FNetVarStoreSet::ResolveId(const FNetVarId& Id)
{
	if (Id.Local.PoolSelect != 1 || Id.Local.Index != 0)
	{
		const FName Name = (Id.Local.PoolSelect == 0 ? Id.StoreData->Records0 : Id.StoreData->Records1).GetData()[Id.Local.Index]->Node->Name;
		const FNetVarId Resolved = ResolveId(Id.GetParentId(false)); // 0x1446666e0
		// Shipping copies the optional's value without checking bIsSet (GetValue() asserts in checked builds).
		return Resolved.FindChildIdCached(Name).GetValue(); // 0x144664bd0
	}
	return Id;
}

// 0x144652150 (bin0 helper #12, pedis): Contains loop on (PoolSelect, Index, Store), then `cmp [NewId.Store], [Id.Store]` / jle at 0x1446521c4.
bool FNetVarChildCacheEntry::AddCandidate(const FNetVarId& NewId)
{
	if (Unknown18.Contains(NewId))
	{
		return false;
	}
	if (NewId.Store->Unknown00 > Id.Store->Unknown00)
	{
		Unknown18.Add(Id);
		Id = NewId;
		return true;
	}
	Unknown18.Add(NewId);
	return false;
}

// 0x144668820 (bin0 helper #12; decomp scratchpad\bin0h8\j2.c:576, decomp_verify clean). `this` is not read.
bool FNetVarStoreSet::UpdateChildCache(const FNetVarId& ParentId, const FNetVarId& ChildId)
{
	FNetVarStoreData& ParentData = ParentId.Store->Data;
	const uint16 ParentIndex = ParentId.Local.Index;
	const uint16 ChildIndex = ChildId.Local.Index;
	const FName ChildName = NetVarRecordOf(ChildId)->Node->Name;
	if (!ParentData.ChildCache.Contains(ParentIndex))
	{
		ParentData.ChildCache.Add(ParentIndex); // 0x14463dda0
	}
	if (!ParentData.ChildCache.FindChecked(ParentIndex).Contains(ChildName)) // both lookups unchecked in shipping
	{
		if (ParentId.Store == ChildId.Store)
		{
			return false;
		}
		const TOptional<FNetVarId> Found = ParentId.FindChildId(ChildName); // 0x144664a00
		if (Found.IsSet())
		{
			ParentData.ChildCache.FindChecked(ParentIndex).Add(ChildName, FNetVarChildCacheEntry{ ChildId, TArray<FNetVarId>() }); // 0x14463ecb0
			ParentData.ChildCache.FindChecked(ParentIndex).FindChecked(ChildName).AddCandidate(Found.GetValue()); // 0x144652150, result unused
		}
		else
		{
			ParentData.ChildCache.FindChecked(ParentIndex).Add(ChildName, FNetVarChildCacheEntry{ ChildId, TArray<FNetVarId>() }); // 0x14463ecb0
		}
	}
	else
	{
		ParentId.FindChildIdCached(ChildName); // 0x144664bd0, result unused in shipping
		const FNetVarChildCacheEntry& Entry = ParentData.ChildCache.FindChecked(ParentIndex).FindChecked(ChildName);
		if (Entry.Id == ChildId)
		{
			return false;
		}
		if (Entry.Unknown18.Contains(ChildId)) // inlined loop, same comparison
		{
			return false;
		}
		if (!ParentData.ChildCache.FindChecked(ParentIndex).FindChecked(ChildName).AddCandidate(ChildId)) // 0x144652150
		{
			ChildId.Store->Data.ParentOverrides.Add(ChildIndex, ParentId); // 0x14463e810
			return false;
		}
	}
	ChildId.Store->Data.ParentOverrides.Add(ChildIndex, ParentId); // 0x14463e810
	return true;
}

// 0x14466e740 (bin0 helper #12; decomp scratchpad\bin0h8\j2.c:1048, decomp_verify clean)
void FNetVarStoreSet::SwitchActiveChild(const FNetVarId& ParentA, const FNetVarId& ParentB, const FNetVarId& OldId, const FNetVarId& NewId)
{
	if (NewId.Store->Unknown00 > OldId.Store->Unknown00)
	{
		if (System)
		{
			System->SubscriptionRegistry->Unknown14466B850(OldId, NewId); // UNetVarSystem +0x80; both ids passed as copies
		}
		Tracker->Unknown14466C150(ParentA, ParentB, OldId, NewId);
	}
	FNetVarRecord* NewRecord = NetVarRecordOf(NewId);
	FNetVarRecord* OldRecord = NetVarRecordOf(OldId);
	if (NewRecord->IsObject()) // vslot 2
	{
		const TMap<FName, TArray<FNetVarId>> Candidates = CollectChildCandidates(OldId); // 0x144665290
		TMap<FName, FNetVarId> Winners; // stack TMap, element stride 40
		for (TPair<FName, TArray<FNetVarId>> Pair : Candidates) // by-value pair copy, as in shipping
		{
			TArray<FNetVarId> Ids = Pair.Value; // second copy (the one sorted and iterated)
			for (const FNetVarId& Id : Ids)
			{
				Unknown144669890(OldId, Id); // result unused
			}
			// 0x1446428a0 = IntroSort; predicate verified at 0x1446429d3 / 0x1446429ea: ascending store priority.
			Algo::Sort(Ids, [](const FNetVarId& A, const FNetVarId& B) { return A.Store->Unknown00 < B.Store->Unknown00; });
			Winners.Add(Pair.Key, Ids.GetData()[Ids.Num() - 1]); // 0x14463da70; unchecked last element
			for (const FNetVarId& Id : Ids)
			{
				UpdateChildCache(NewId, Id);                // 0x144668820
				Tracker->Unknown144656970(NewId, Id);       // 0x144656970
			}
		}
		if (NewRecord->IsObject())
		{
			NewRecord->IsObject(); // vslot 2, result unused
			const TMap<FName, uint16> ChildIndices = static_cast<FNetVarObjectRecord*>(NewRecord)->ChildIndices; // copy 0x142fb3590
			for (const TPair<FName, uint16>& Child : ChildIndices)
			{
				const FNetVarId ChildId(NewId.Store, FNetVarLocalId(1, Child.Value)); // StoreData = Store + 8
				if (!Winners.Contains(Child.Key))
				{
					NotifyChildAttached(NewId, ChildId); // 0x14466e4a0
					continue;
				}
				const FNetVarId Previous = Winners.FindChecked(Child.Key);
				const TOptional<FNetVarId> Cached = NewId.FindChildIdCached(Child.Key); // 0x144664bd0
				// Shipping passes the optional's storage even when it is unset (GetValue() asserts there in checked builds).
				if (!Cached.IsSet() || Cached.GetValue() == Previous)
				{
					if (!Cached.IsSet() || !(Cached.GetValue() == ChildId))
					{
						SwitchActiveChild(NewId, NewId, ChildId, Cached.GetValue());
					}
				}
				else
				{
					SwitchActiveChild(NewId, NewId, Previous, Cached.GetValue());
				}
			}
		}
	}
	else
	{
		OldRecord->IsObject(); // vslot 2, result unused
		System->SubscriptionRegistry->NotifyPropertyChanged(NewId.Store, NewId.Local.Index); // 0x14465d010, no null check on System here
	}
}

// 0x14466f740 (bin0 helper #13; decomp scratchpad\bin0h13\j1.c:1). Unlike SwitchActiveChild there is no priority check.
void FNetVarStoreSet::RestoreActiveChild(const FNetVarId& ParentA, const FNetVarId& ParentB, const FNetVarId& OldId, const FNetVarId& NewId, bool bFlag)
{
	if (System)
	{
		System->SubscriptionRegistry->Unknown14466B850(OldId, NewId); // both ids passed as copies
	}
	Tracker->Unknown14466C150(ParentA, ParentB, OldId, NewId); // 0x14466c150
	FNetVarRecord* OldRecord = NetVarRecordOf(OldId);
	if (!OldRecord->IsObject()) // vslot 2
	{
		System->SubscriptionRegistry->NotifyPropertyChanged(NewId.Store, NewId.Local.Index); // 0x14465d010, no null check on System here
		return;
	}
	const TMap<FName, TArray<FNetVarId>> OldCandidates = CollectChildCandidates(OldId); // 0x144665290
	TMap<FName, FNetVarId> Winners; // built, never read (as in shipping)
	for (TPair<FName, TArray<FNetVarId>> Pair : OldCandidates) // by-value pair copy
	{
		TArray<FNetVarId> Ids = Pair.Value;
		for (const FNetVarId& Id : Ids)
		{
			Unknown144669890(OldId, Id); // 0x144669890, result unused
		}
		// IntroSort_FNetVarId_ByStorePriority (same instantiation as SwitchActiveChild): ascending store priority.
		Algo::Sort(Ids, [](const FNetVarId& A, const FNetVarId& B) { return A.Store->Unknown00 < B.Store->Unknown00; });
		Winners.Add(Pair.Key, Ids.GetData()[Ids.Num() - 1]); // 0x14463da70; unchecked last element
		for (const FNetVarId& Id : Ids)
		{
			if (Id.Store != OldId.Store)
			{
				UpdateChildCache(NewId, Id);          // 0x144668820
				Tracker->Unknown144656970(NewId, Id); // 0x144656970
			}
		}
	}
	const TMap<FName, TArray<FNetVarId>> NewCandidates = CollectChildCandidates(NewId);
	for (TPair<FName, TArray<FNetVarId>> Pair : NewCandidates)
	{
		const TArray<FNetVarId> Ids = Pair.Value;
		for (const FNetVarId& Id : Ids)
		{
			if (Id.Store == OldId.Store)
			{
				Unknown144669890(NewId, Id);
				Tracker->Unknown144656970(ParentA, Id);
			}
		}
	}
	if (OldRecord->IsObject())
	{
		OldRecord->IsObject(); // vslot 2, result unused
		for (const TPair<FName, uint16>& Child : static_cast<FNetVarObjectRecord*>(OldRecord)->ChildIndices) // record +0x20, no copy
		{
			const TOptional<FNetVarId> Cached = NewId.FindChildIdCached(Child.Key); // 0x144664bd0
			const FNetVarId ChildId(OldId.Store, FNetVarLocalId(1, Child.Value));
			if (Cached.IsSet())
			{
				RestoreActiveChild(OldId, NewId, ChildId, Cached.GetValue(), bFlag);
			}
			else
			{
				DetachChild(OldId, ChildId, bFlag); // 0x14466eff0
			}
		}
	}
}

// 0x14466eff0 (bin0 helper #13, pedis scratchpad\bin0h13\eff0.asm)
void FNetVarStoreSet::DetachChild(const FNetVarId& ParentId, const FNetVarId& Id, bool bUnlink)
{
	if (System)
	{
		System->SubscriptionRegistry->NotifyChildDetached(ParentId, Id); // 0x14465ccd0 (rcx = UNetVarSystem +0x80)
	}
	FNetVarRecord* Record = NetVarRecordOf(Id);
	if (Record->IsObject())
	{
		Record->IsObject(); // vslot 2, result unused
		const TMap<FName, uint16> ChildIndices = static_cast<FNetVarObjectRecord*>(Record)->ChildIndices; // copy 0x142fb3590
		for (const TPair<FName, uint16>& Child : ChildIndices)
		{
			DetachChild(Id, FNetVarId(Id.Store, FNetVarLocalId(1, Child.Value)), true);
		}
	}
	if (const FNetVarId* OverrideParent = Id.Store->Data.ParentOverrides.Find(Id.Local.Index)) // probe then unchecked lookup
	{
		Unknown144669890(*OverrideParent, Id);
	}
	if (Id.Store->Data.ChildCache.Contains(Id.Local.Index))
	{
		const TMap<FName, FNetVarChildCacheEntry> Cache = Id.Store->Data.ChildCache.FindChecked(Id.Local.Index); // copy 0x14464eed0
		for (const TPair<FName, FNetVarChildCacheEntry>& Pair : Cache)
		{
			const FNetVarChildCacheEntry Entry = Pair.Value; // copy 0x1446495b0
			Unknown144669890(Id, Entry.Id);
			for (const FNetVarId& Other : Entry.Unknown18)
			{
				if (Other.Store != ParentId.Store)
				{
					Unknown144669890(Id, Other);
				}
			}
		}
	}
	Unknown144669890(ParentId, Id);
	Tracker->InvalidateRefs(ParentId, Id); // 0x14465bef0 at 0x14466f659
	if (bUnlink)
	{
		// Parent index: ParentIndices[Index] (unchecked) for a non-zero index, else 0 (pool byte = Index != 0).
		const uint16 ParentIndex = Id.Local.Index != 0 ? Id.StoreData->ParentIndices.FindChecked(Id.Local.Index) : 0;
		Id.StoreData->UnlinkNode(ParentIndex, Id.Local.Index); // 0x14466de50 at 0x14466f70b
	}
}

// 0x1446695a0 (bin0 helper #14 proposal, applied by mc helper #39; decomp scratchpad\bin0h14\j1.c:802)
void FNetVarStoreSet::RemoveNode(const FNetVarId& ParentId, const FNetVarId& Id, bool bFlag)
{
	const FNetVarId CurrentParent = Id.GetParentId(false); // 0x1446666e0
	const FName Name = NetVarRecordOf(Id)->Node->Name;     // node +0x30
	const FNetVarId Active = CurrentParent.FindChildIdCached(Name).GetValue(); // 0x144664bd0; value read without an IsSet check in shipping
	// Inlined raw parent (no override lookup): Index != 0 -> {1, ParentIndices[Index]} of Id's store, else the empty id (0x144669624..0x1446696d9).
	Tracker->Unknown144656970(Id.GetParentId(true), Id); // 0x144656970
	if (Id == Active)
	{
		Unknown144669890(CurrentParent, Id); // 0x144669890 (result unused)
		const TOptional<FNetVarId> NewActive = CurrentParent.FindChildIdCached(Name); // 0x144664bd0
		if (NewActive.IsSet() && !(NewActive.GetValue() == Active))
		{
			RestoreActiveChild(CurrentParent, CurrentParent, Active, NewActive.GetValue(), bFlag); // 0x14466f740
			return;
		}
		DetachChild(CurrentParent, Active, bFlag); // 0x14466eff0
	}
	else
	{
		if (CurrentParent.Store != Id.Store)
		{
			Unknown144669890(ParentId, Id); // 0x14466979d (the only use of ParentId)
			return;
		}
		DetachChild(Id.GetParentId(true), Id, true); // raw parent inlined again (0x1446697b0..0x144669860)
	}
}

// 0x14466e5a0 (mc helper #39; decomp scratchpad\bin0h14\j3.c:402)
void FNetVarStoreSet::AttachChild(const FNetVarId& ParentId, const FNetVarId& NewId)
{
	const FNetVarId Resolved = ResolveId(ParentId);     // 0x144663ed0
	const FName Name = NetVarRecordOf(NewId)->Node->Name; // node +0x30
	const TOptional<FNetVarId> Cached = Resolved.FindChildIdCached(Name); // 0x144664bd0
	if (!Cached.IsSet())
	{
		if (!(Resolved == ParentId))
		{
			UpdateChildCache(Resolved, NewId); // 0x144668820, result unused
		}
		NotifyChildAttached(ParentId, NewId); // 0x14466e4a0
		return;
	}
	if (Cached.GetValue() == NewId)
	{
		NotifyChildAttached(ParentId, NewId);
		return;
	}
	UpdateChildCache(Resolved, NewId);
	const TOptional<FNetVarId> After = Resolved.FindChildIdCached(Name); // 0x144664bd0
	if (!After.IsSet() || !(After.GetValue() == Cached.GetValue()))
	{
		// Shipping reads After's store priority even when After is unset (GetValue() asserts there in checked builds).
		if (After.GetValue().Store->Unknown00 < Cached.GetValue().Store->Unknown00)
		{
			UpdateChildCache(Resolved, Cached.GetValue());
		}
		SwitchActiveChild(Resolved, ParentId, Cached.GetValue(), After.GetValue()); // 0x14466e740
	}
}

// 0x14466e4a0 (bin0 helper #12; decomp scratchpad\bin0h12\j2.c:2360, decomp_verify clean)
void FNetVarStoreSet::NotifyChildAttached(const FNetVarId& NewParentId, const FNetVarId& Id)
{
	if (NetVarRecordOf(Id)->IsObject())
	{
		const TArray<FNetVarId> ChildIds = Id.GetChildIds(); // 0x144667ad0
		for (const FNetVarId& ChildId : ChildIds)
		{
			NotifyChildAttached(Id, ChildId);
		}
	}
	if (System)
	{
		System->SubscriptionRegistry->Unknown14465CA70(NewParentId, Id); // 0x14465ca70
	}
}

// 0x144665290 (bin0 helper #13; decomp scratchpad\bin0h12\j2.c:814). `this` is not read.
TMap<FName, TArray<FNetVarId>> FNetVarStoreSet::CollectChildCandidates(const FNetVarId& Id)
{
	NetVarRecordOf(Id)->IsObject(); // vslot 2, result unused
	TMap<FName, TArray<FNetVarId>> Result;
	FNetVarStoreData& Data = Id.Store->Data;
	if (const TMap<FName, FNetVarChildCacheEntry>* Cache = Data.ChildCache.Find(Id.Local.Index))
	{
		const TMap<FName, FNetVarChildCacheEntry> CacheCopy = *Cache; // copy 0x14464eed0
		for (TPair<FName, FNetVarChildCacheEntry> Pair : CacheCopy) // pair copy 0x1446495b0
		{
			Result.FindOrAdd(Pair.Key);                          // 0x143550730 on a miss
			const TArray<FNetVarId> Others = Pair.Value.Unknown18; // array copy
			Result.FindChecked(Pair.Key).Add(Pair.Value.Id);
			for (const FNetVarId& Other : Others)
			{
				Result.FindChecked(Pair.Key).Add(Other);
			}
		}
	}
	FNetVarRecord* Record = NetVarRecordOf(Id);
	Record->IsObject(); // vslot 2, result unused
	for (const TPair<FName, uint16>& Child : static_cast<FNetVarObjectRecord*>(Record)->ChildIndices) // record +0x20, no copy
	{
		Result.FindOrAdd(Child.Key);
		const FNetVarId ChildId(Id.Store, FNetVarLocalId(1, Child.Value)); // StoreData = Store + 8
		if (!Result.FindChecked(Child.Key).Contains(ChildId))              // inlined loop: PoolSelect, Index, Store
		{
			Result.FindChecked(Child.Key).Add(ChildId);
		}
	}
	return Result;
}

// 0x144669890 (bin0 helper #13; decomp scratchpad\bin0h12\j2.c:1374; pedis: Remove(Id) = RemoveAll 0x144673d80, sort predicate at 0x1446426c3
// = ascending store priority, ParentOverrides.Remove 0x141ea8690 at 0x144669be3). Drops Id as a candidate for its name under ParentId; true when
// the cache entry for the name went away completely. Name kept for the API.
bool FNetVarStoreSet::Unknown144669890(const FNetVarId& ParentId, const FNetVarId& Id)
{
	FNetVarStoreData& ParentData = ParentId.Store->Data;
	const uint16 ParentIndex = ParentId.Local.Index;
	const FName Name = NetVarRecordOf(Id)->Node->Name;
	TMap<FName, FNetVarChildCacheEntry>* Cache = ParentData.ChildCache.Find(ParentIndex);
	if (!Cache || !Cache->Contains(Name))
	{
		return false;
	}
	FNetVarChildCacheEntry& Entry = ParentData.ChildCache.FindChecked(ParentIndex).FindChecked(Name);
	FNetVarId Candidate = Id; // stack copy (reused as FindChildId's result slot below)
	if (Entry.Id == Candidate)
	{
		if (Entry.Unknown18.Num() == 0)
		{
			ParentData.ChildCache.FindChecked(ParentIndex).Remove(Name); // 0x144674190
			Id.Store->Data.ParentOverrides.Remove(Id.Local.Index);      // 0x141ea8690 (after a Contains probe)
			Tracker->Unknown144656970(Id.GetParentId(false), Id);        // 0x1446666e0, 0x144656970
			return true;
		}
		// 0x144642590 = IntroSort, same predicate as in SwitchActiveChild: ascending store priority; the highest becomes the active one.
		Algo::Sort(Entry.Unknown18, [](const FNetVarId& A, const FNetVarId& B) { return A.Store->Unknown00 < B.Store->Unknown00; });
		Entry.Id = Entry.Unknown18.Pop(); // last element copied to +0x08, then RemoveAt(Num - 1) with shrinking (0x140fee300)
	}
	else
	{
		Entry.Unknown18.Remove(Candidate); // 0x144673d80
	}
	if (ParentData.ChildCache.FindChecked(ParentIndex).FindChecked(Name).Unknown18.Num() == 0)
	{
		const TOptional<FNetVarId> Found = ParentId.FindChildId(Name); // 0x144664a00
		if (Found.IsSet() && ParentData.ChildCache.FindChecked(ParentIndex).FindChecked(Name).Id == Found.GetValue())
		{
			ParentData.ChildCache.FindChecked(ParentIndex).Remove(Name); // 0x144674190
			Id.Store->Data.ParentOverrides.Remove(Id.Local.Index);
			Tracker->Unknown144656970(Id.GetParentId(false), Id);
			return true;
		}
	}
	Id.Store->Data.ParentOverrides.Remove(Id.Local.Index); // 0x141ea8690
	Tracker->Unknown144656970(Id.GetParentId(false), Id);   // 0x144656970
	return false;
}
