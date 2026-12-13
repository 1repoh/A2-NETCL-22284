// NOTE(Theo): NOT COMPLETE - unmarked 14:2x; Do NOT regen. (mc helper #39) Open items listed in UNetVarSystem.cpp.
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "NetVarsTypes.h"
#include "NetVarRef.h"
#include "U_Interface_NetVarSystem.h"
#include "Containers/Queue.h"
#include "NetVarEndpoint.h" // FNetVarBatch (complete: owned through TQueue / TUniquePtr members)
#include "UNetVarSystem.generated.h"

class FNetVarStore;
class FNetVarStoreSet;
class FNetVarSubscriptionRegistry;
class FNetVarEndpoint;
class FNetVarServerEndpoint;
class FNetVarClientEndpoint;
class UNetVarSystem;

// (bin0 helper #10) The 0x98-byte object UNetVarSystem's ctor 0x14464c430 allocates first (+0x88 DefaultInstance). It owns one store
// (+0x20, whose data +0x598 points back here), is named ("" from the ctor, then "Default"), and is registered in the system's instance tables
// (+0x90 / +0xA0 by name / +0xF0 by Id / +0x140 its store). Type name INFERRED (no RTTI, no shipping string). Freed field by field in
// UNetVarSystem::BeginDestroy 0x144655fa0 (store deleting dtor 0x1446507c0, +0x88, +0x78 elements (+0x20 each), +0x50 delegate, Name, Free 0x98).
class NETVARS_API FNetVarStoreInstance
{
public:
	// Inlined in 0x14464c430 (Malloc 0x98): every field below, then Store = new FNetVarStore (0x14464aa00), Store->Data.Instance = this.
	FNetVarStoreInstance();
	FNetVarStoreInstance(const FNetVarStoreInstance&) = delete;
	FNetVarStoreInstance& operator=(const FNetVarStoreInstance&) = delete;

	uint8 Unknown00 = 0;                    // +0x00 NOTE: zeroed by the ctor 0x14464c430; no reader identified
	FString Name;                           // +0x08 key of UNetVarSystem::InstancesByName when not empty
	uint16 Id = 0;                          // +0x18 key of UNetVarSystem::InstancesById
	FNetVarStore* Store = nullptr;          // +0x20 owned (deleted in BeginDestroy 0x144655fa0)
	// +0x28 1 from the ctor; set to 1 again when the system registers the instance (0x14464c430). (mc helper #52) ApplySnapshot 0x144672820
	// runs only while it is set and clears it (then broadcasts OnReady): "awaiting the first snapshot".
	uint8 bRegistered = 1;                  // +0x28
	int32 Unknown2C = 0;                    // +0x2C (mc helper #52) sent as FNetVarMessage3::Unknown18 by MakeSnapshotMessage 0x144666b70; writer unknown
	uint16 Unknown30 = 0;                   // +0x30 NOTE: zeroed by the ctor 0x14464c430; no reader identified
	int32 Unknown34 = 0;                    // +0x34 NOTE: zeroed by the ctor 0x14464c430; no reader identified
	uint8 Unknown38 = 0;                    // +0x38 set to 1 by UNetVarSystem's ctor for the default instance; reader unknown
	UNetVarSystem* System = nullptr;        // +0x40 the owning system (set twice by 0x14464c430)
	uint8 Unknown48[0x08] = {};             // +0x48 not written by the ctor
	// +0x50 the "ready" delegate (ctor {0, 0, threshold 2}; dtor 0x140fbe2d0 in BeginDestroy): broadcast once the instance leaves its
	// pending state (MarkReady 0x144663d40 on the authority, ApplySnapshot 0x144672820 on clients). UGamemodesManager::Init binds to it.
	TMulticastDelegate<void()> OnReady;
	uint64 Unknown68 = 0;                   // +0x68 NOTE: zeroed by the ctor 0x14464c430; no reader identified
	uint8 Unknown70[0x08] = {};             // +0x70 not written by the ctor
	// +0x78 TArray of 56-byte elements that own an allocation at +0x20; +0x88 TArray (only its storage is freed): BeginDestroy 0x144655fa0 is
	// their only user. NOTE: no writer was identified, so both stay empty and are kept as zeroed bytes (= the empty TArray state the ctor
	// builds); their element types cannot be recovered from a free-only use.
	uint8 Unknown78[0x10] = {};             // +0x78
	uint8 Unknown88[0x10] = {};             // +0x88
	// (bin0 helper #14) 0x144652890 (this, &Op): kind-1 apply (UNetVarSystem::ApplyMessages 0x144654780). Per entry: clone the received node
	// (clone table 0x14957CD10, flag byte +0x1A copied), optionally through the parent node's vslot 2, record it as pending in THIS instance's
	// store (0x144672d60), link it under the parent index (0x14466d450), then the store set's 0x14466e5a0(ParentId, NewId). Name INFERRED.
	void ApplyAdds(const FNetVarAddOp& Op);
	// (mc helper #52) 0x144666b70 (this, ret): the instance snapshot sent by the server endpoint's HandleMessage10 0x1446776b0: a new
	// FNetVarMessage3 {Id, Unknown2C, the unused linked index runs (0x144648490 from the root), payload = the parent overrides (0x144643be0) then
	// the root node (NetVarSerializeNode)}. Name INFERRED.
	TUniquePtr<FNetVarMessage> MakeSnapshotMessage();
	// (mc helper #52) 0x144672820 (this, &Msg): the client side (HandleMessage11 0x144672c90), only while bRegistered (+0x28) is set: reads the
	// overrides and the root node from the payload, rebuilds the store (FNetVarStoreData::LoadSnapshot 0x144655cf0), attaches the root's
	// children (AttachChild 0x14466e5a0), re-applies the overrides whose instance exists (OnChildAdded 0x144651640), then clears +0x28 and
	// broadcasts OnReady. Name INFERRED.
	void ApplySnapshot(const TUniquePtr<FNetVarMessage>& Msg);
	// 0x144663d40: the authority side of leaving the pending state: when bRegistered (+0x28) is set, clears it and broadcasts OnReady. Name INFERRED.
	void MarkReady();
};

// shipping size 0x1E0
UCLASS(Blueprintable, BlueprintType)
class NETVARS_API UNetVarSystem : public U_Interface_NetVarSystem
{
	GENERATED_BODY()

public:
	// 0x14464c430 (starts with FObjectInitializer::Get(), so the source used the default ctor).
	UNetVarSystem();
	// 0x144655fa0 (vtable slot of UObject::BeginDestroy): tears the native graph down, then Super::BeginDestroy 0x14138a8e0.
	virtual void BeginDestroy() override;

	// 0x1411918e0 (`lea rax,[rcx+0x150]; ret`; called on UNetVarsManager::netVarSystem by BindToWorld 0x145379f90).
	FNetVarRef& GetRootRef() { return RootRef; }

	// Non-reflected native layout (bin0 helpers #8/#10, Theo 09:18: explicit padding + static_asserts in UNetVarSystem.cpp). UNetVarSystem has no
	// reflected properties (reflection.json: 0 props, size 0x1E0; base U_Interface_NetVarSystem 0x40), so 0x40..0x1E0 is all native.
	// Member order = reverse of the destruction order in the dtor 0x144650fb0 (+0x1C8, +0x1B0, +0x150, +0x140, +0xF0, +0xA0, +0x90, +0x60, +0x48).
	uint8 Unknown40 = 0;                    // +0x40 zeroed by the ctor 0x14464c430 (word store 0 at +0x40 covers +0x40/+0x41), set to 1 by CreateEndpoint 0x14466876f. NOTE: no reader identified
	bool bIsReady = false;                  // +0x41 (read by UNetVarsManager::IsNetVarSystemReady 0x14466a430: movzx [rax+0x41])
	uint8 Pad42[0x48 - 0x42] = {};          // +0x42
	// +0x48 / +0x60 two multicast delegates: ctor {0, 0, CompactionThreshold 2}, dtor 0x140fbe2d0 on each. Signature void(): every
	// broadcast (InitNetVarSystem 0x1446558bd / 0x1446558d2, SetReady 0x144654500) goes through the parameterless Broadcast 0x140fda4b0.
	TMulticastDelegate<void()> Unknown48;   // +0x48
	TMulticastDelegate<void()> Unknown60;   // +0x60
	// The store set (Malloc 0x60 in the ctor 0x14464c430). FindOrAddObject 0x1446b2bd0 / AddChild 0x14463ba30 read StoreSet->Tracker->Store,
	// and 0x144651640 runs on it. Theo-approved 09:18. Deleted in BeginDestroy 0x144655fa0.
	FNetVarStoreSet* StoreSet = nullptr;    // +0x78
	// The subscription registry (Malloc 0x178 + memset in 0x14464c430; Owner = this). FNetVarSubscriptionManager::Subscribe reaches it through
	// its Context (= this system).
	FNetVarSubscriptionRegistry* SubscriptionRegistry = nullptr; // +0x80
	FNetVarStoreInstance* DefaultInstance = nullptr;             // +0x88 the "Default" instance (0x14464c430)
	TArray<FNetVarStoreInstance*> Instances;                     // +0x90 registered instances (ctor: Add)
	TMap<FString, FNetVarStoreInstance*> InstancesByName;        // +0xA0 (ctor: Add 0x14117e7f0 when the name is not empty)
	TMap<uint16, FNetVarStoreInstance*> InstancesById;           // +0xF0 (ctor: inlined Add, key = Instance->Id)
	TArray<FNetVarStore*> InstanceStores;                        // +0x140 the instances' stores (the registration is skipped when it already holds the store)
	// (bin0 helper #6, Theo-approved) Built by the ctor 0x14464c430: default-constructed, then move-assigned the root ref with Holder = this.
	FNetVarRef RootRef;                     // +0x150
	// (gm helper #1) 0x144668680: creates the network endpoint. bServer: new FNetVarServerEndpoint (+0x1A0), else new FNetVarClientEndpoint
	// (+0x1A8); both also stored at +0x198 with Endpoint->System = this; then Unknown40 = 1 and the U_Interface byte +0x38 = bServer. Name inferred.
	void CreateEndpoint(bool bServer);

	// 0x1446537d0: registers Instance (System = this; Instances, InstancesByName when named, InstancesById, InstanceStores, bRegistered = 1),
	// unless its store is registered already. Name INFERRED.
	void AddStoreInstance(FNetVarStoreInstance* Instance);
	// 0x144667030 (this, ret, Store): the root ref {1, 0} of Store, held (and tracked) by this system. Name INFERRED.
	FNetVarRef MakeStoreRootRef(FNetVarStore* Store);

	// +0x198 the endpoint of either kind (deleted through vtable slot 0 in BeginDestroy 0x144655fa0, not by the dtor).
	FNetVarEndpoint* Endpoint = nullptr;               // +0x198
	FNetVarServerEndpoint* ServerEndpoint = nullptr;   // +0x1A0 (AddConnection 0x144652260 / RemoveConnection 0x144675540 callers)
	FNetVarClientEndpoint* ClientEndpoint = nullptr;   // +0x1A8 (UNetVarsManager::TickDataChannel 0x144679c40)
	// (bin0 helper #14) +0x1B0 batches received before the system was ready (TQueue: Head +0x1B0 / Tail +0x1B8; the ctor's `Head = Tail = new
	// TNode()` (Malloc 0x10) is TQueue's own ctor; SetReady 0x144654500 drains it with the inlined Dequeue). NOTE: no Enqueue site was
	// identified among the known NetVars functions, so nothing fills the queue in this reconstruction. Name INFERRED.
	TQueue<TUniquePtr<FNetVarBatch>> PendingBatches; // +0x1B0
	bool bInBatch = false;                  // +0x1C0 set by BeginBatch 0x1446566a0, cleared by Commit 0x1446716c0. Name INFERRED.
	uint8 Pad1C1[0x07] = {};                // +0x1C1
	// +0x1C8 the batch being built (BeginBatch 0x1446566a0 creates it; Commit 0x1446716c0 takes it; destroyed with 0x1446500a0 by the dtor).
	TUniquePtr<FNetVarBatch> CurrentBatch;  // +0x1C8
	uint64 Unknown1D0 = 0;                  // +0x1D0 copied into each new batch's +0x00 (0x1446566b4). NOTE: zeroed by the ctor; no writer identified

	// (bin0 helper #14) 0x144654780: applies one batch of NetVars operations (kinds 0/1/2, see FNetVarOp) when bIsReady, validating first that
	// every parent exists and is not being removed (LogTemp errors, NetVarSystem.cpp:731/748/750/758/760); then FlushDirty. Name INFERRED
	// (the IDA name UNetVarSystem::ApplyMessages is kept).
	void ApplyMessages(TUniquePtr<FNetVarBatch>& Batch);
	// (bin0 helper #14) 0x144654500: FlushDirty, then once: bIsReady = 1, apply every queued batch (PendingBatches), bIsReady = 1, broadcast
	// +0x48 then +0x60 (0x140fda4b0). Called by the client endpoint's HandleMessage11 0x144672c90 after the initial state. Name INFERRED.
	void SetReady();
	// (bin0 helper #14) 0x1446566a0: bInBatch = 1; CurrentBatch = a new batch {Unknown1D0, BatchId from FGuid::NewGuid() 0x1410eb050:
	// (uint64(A) << 32) | B} (the previous one is destroyed). Name INFERRED.
	void BeginBatch();
	// (bin0 helper #14) 0x1446716c0 (this, ret): the LOCAL COMMIT. Returns {0, 0} unless bIsReady. BeginBatch, then per registered store
	// (InstanceStores) the change collection 0x144657620 on a temp root ref; then takes CurrentBatch (bInBatch = 0), applies it here when this
	// is the server (U_Interface byte +0x38) and hands it to Endpoint->SendBatch (vslot 14). Returns the batch's first 16 bytes. Callers include
	// 0x14465d760, 0x14465e0e0, 0x14466a540, 0x14466aa70, 0x1446e1af0, 0x1453aa6e0, 0x1454cab20. Name INFERRED.
	FNetVarBatchKey Commit();
	// (bin0 helper #14 / mc helper #39) 0x144657620 (this, &Id): per-store STRUCTURAL change collection, called by Commit 0x1446717a7 /
	// CommitRef with the temp root ref's Id (ref +0x20). When Id's record is a State record: the queued adds/removals are collected
	// (0x144664330). A store with an owning instance (data +0x598) turns them into a kind-1 op (cloned nodes, parent path) and a kind-2 op on
	// CurrentBatch, then drops the pending nodes (0x14466e370); a store without one (the tracker's) links the adds (0x14466d450 +
	// AttachChild 0x14466e5a0) and removes the removals (RemoveNode 0x1446695a0 + PurgeRemovedLists 0x1446713d0) directly. Name INFERRED.
	void CollectChanges(const FNetVarId& Id);
	// (bin0 helper #14) 0x1446720f0 (this, ret, &Ref): Commit for one ref: same as Commit, plus CollectValueUpdates(Ref.Id) after the per-store
	// collection. Called by the game after value sets (0x1446ad48a, 0x1446c7736, 0x1446c7871, 0x1446c898b, 0x1446ebdec, 0x1446f2b7c,
	// 0x1446ff925). Name INFERRED.
	FNetVarBatchKey CommitRef(const FNetVarRef& Ref);
	// (bin0 helper #14 / mc helper #48) 0x1446719e0 (this, &Id): when Id's record is a State record, its (and its State children's) pending
	// replacements (0x144664570, unqueued) become one kind-0 op on CurrentBatch: per replacement {Index, Name, the node's value written by
	// 0x144662cc0}, the pending node taken (0x14466e370) and released. Opens (BeginBatch) and commits (ApplyMessages when server, then
	// Endpoint->SendBatch) its own batch when none is open. Name INFERRED.
	void CollectValueUpdates(const FNetVarId& Id);
	// (mc helper #29) 0x14466a540 (this, JsonFilePath by value, &bOutSuccess, &OutInfoMessage, &Ref): reads the JSON file (NetVarReadJsonFile
	// 0x144665c90, LogTemp Error NetVarSystem.cpp:469 on failure); when it parsed, loads it again as a "root" node tree (NetVarLoadJsonRootObject
	// 0x14466a830), records each root child as a pending node of Ref's store (0x144672d60) queued under Ref's node (0x14467cca0), empties the
	// root, then Commit 0x1446716c0. Callers: ALocalNetworkedVaraibleConfig::BeginPlay 0x1446564c3 and one more. Name INFERRED.
	void LoadJsonFileIntoRef(FString JsonFilePath, bool& bOutSuccess, FString& OutInfoMessage, const FNetVarRef& Ref);
	// 0x14466aa70 (this, JsonFilePath by value, &bOutSuccess, &OutInfoMessage, two more arguments the body never reads: UNetVarsManager passes 0
	// and DefaultInstance->Store): LoadJsonFileIntoRef on a registered copy of RootRef (+0x150), the copy taken only once the file parsed.
	// Caller: UNetVarsManager::InitNetVarSystem 0x1446558b0 (Content/NetVars/config.json). Name INFERRED.
	void LoadJsonFileIntoRoot(FString JsonFilePath, bool& bOutSuccess, FString& OutInfoMessage);
	// 0x144671fe0: per registered store (InstanceStores), CollectValueUpdates on a temp root ref {1, 0} (same temp ref as Commit). Tail-called
	// every frame by UNetVarsManager::TickDataChannel 0x144679c40 once the system is ready. Name INFERRED.
	void FlushValueUpdates();
	uint8 Pad1D8[0x1E0 - 0x1D8] = {};       // +0x1D8
};
