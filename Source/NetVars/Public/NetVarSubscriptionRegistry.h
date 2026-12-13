// @reconstructed
// NetVars subscription registry (bin0 helper #9). Plain native C++ (no reflection). Offsets are shipping offsets.
// All type names are INFERRED (no RTTI). FNetVarSubscriptionManager follows the shipping profiler string
// L"NetVars.SubscriptionManager::Internal_PropertyUpdate<%hs> (Calling User Code)" (0x148050840).
// FNetVarSubscriberList / Registry / Context / Manager were moved here from NetVarRef.h (announced in agent_notes 09:25).
// None of these types contains an FName, so the asserts are unconditional.
#pragma once

#include "CoreMinimal.h"
#include "Templates/UniquePtr.h"
#include "NetVarRef.h"
#include "UNetVarSystem.h" // FNetVarSubscriptionManager::Context (bin0 helper #10)

class FNetworkedVariable;
class U_Interface_NetVarSystem;

// (bin0 helper #12) Node of the registry's dirty tree, created by FNetVarSubscriptionRegistry::MarkDirty 0x144666860: Malloc 0x58, then the
// default TMap init (MaxBits 128 at +0x2C, FirstFree -1 at +0x30, rest 0) and byte +0x50 = 0. Name INFERRED. The child map uses the same
// TMap Emplace 0x14463f3e0 (element stride 40, FNetVarId hash/== of NetVarRef.h, probe 0x14463fd20) as the registry's own maps.
struct NETVARS_API FNetVarDirtyNode
{
	FNetVarDirtyNode() = default;
	// (bin0 helper #13) Moved as a whole by the flush 0x144662fa0 (map move 0x14364fa80 + the byte). Copy not observed.
	FNetVarDirtyNode(FNetVarDirtyNode&&) = default;
	FNetVarDirtyNode& operator=(FNetVarDirtyNode&&) = default;
	FNetVarDirtyNode(const FNetVarDirtyNode&) = delete;
	FNetVarDirtyNode& operator=(const FNetVarDirtyNode&) = delete;
	// 0x14464d550 (bin0 helper #13): deletes every child node (recursive dtor + sized free 0x58), then the map.
	~FNetVarDirtyNode();

	TMap<FNetVarId, FNetVarDirtyNode*> Children;  // +0x00 dirty child id -> its node (owned: 0x14464d550)
	uint8 Unknown50 = 0;                          // +0x50 1 = a child was attached / detached (0x14465ca70 / 0x14465ccd0). NOTE: FlushDirty 0x144662fa0 only moves it with the node
	                                              // (0x144663001 / 0x14466304a); no other reader identified
};

// Per-node listener lists. Shipping sizeof 0x60: Malloc 0x60 + 12 zeroed qwords (MakeUnique) in 0x144652bb0, dtor 0x14464e990 + sized free 0x60.
// Every array owns its elements (the dtor deletes them through vtable slot 0).
struct NETVARS_API FNetVarSubscriberList
{
	FNetVarSubscriberList() = default;
	FNetVarSubscriberList(const FNetVarSubscriberList&) = delete;
	FNetVarSubscriberList& operator=(const FNetVarSubscriberList&) = delete;
	// 0x14464e990
	~FNetVarSubscriberList();

	// 0x1446704f0: every plain subscription's slot 3 (Invoke), in order.
	void NotifySubscriptions(FNetworkedVariable* Node);
	// 0x1446711b0 (bin0 helper #13, pedis): every subscription of Other (+0x10, +0x20, +0x40, +0x50, +0x30) gets List = this, then each array is
	// appended by move (+0x10, +0x20 (0x1428cc020), +0x40, +0x50, +0x30; source Num = 0, storage kept). Name INFERRED.
	void TakeSubscriptions(FNetVarSubscriberList* Other);

	FString Name;                                   // +0x00 the node path (FNetVarId string form 0x144665f80), set when the list is created
	TArray<FNetVarSubscription*> ValueSubscriptions; // +0x10 slot 3 called with the node by the value-type update 0x14470dd00
	TArray<FNetVarSubscription*> Subscriptions;      // +0x20 plain subscriptions (FNetVarSubscription::AddToList 0x1446539f0 / RemoveFromList 0x144675790)
	TArray<FNetVarSubscription*> Unknown30;          // +0x30 freed by the dtor 0x14464e990; no subscription class adds to it
	TArray<FNetVarSubscription*> ChildAddedSubscriptions;   // +0x40 child-added subscriptions (AddToList 0x144653950), run by 0x14465ca70
	TArray<FNetVarSubscription*> ChildRemovedSubscriptions; // +0x50 child-removed subscriptions (AddToList 0x1446539a0), run by 0x14465ccd0
};

// Per-type property-update entry (table 0x14957CD50, Num 0x14957CD58), indexed by FNetworkedVariable::Type. Called with the node's list, the node
// and a flag: 0x14465d010 passes false, 0x1446684a0 passes true.
using FNetVarPropertyUpdateFn = void (*)(FNetVarSubscriberList* List, FNetworkedVariable* Node, bool bFlag);
// 0x14957CD50. Shipping: one push per type registrar (NetworkedVariable.cpp matrix): Object/Array -> 0x14470dd60, all others -> 0x14470dd00.
// Filled by the registrars in NetworkedVariable.cpp (bin0 helper #10; defined there, ahead of the registration object).
extern NETVARS_API TArray<FNetVarPropertyUpdateFn> GNetVarPropertyUpdateFns;
// The two table entries (shipping profiler name "NetVars.SubscriptionManager::Internal_PropertyUpdate<%hs> (Calling User Code)", one per type;
// the bodies are COMDAT-folded into two). 0x14470dd00: value types (Bool, Number, String, Type6, Vector3, Rotation); when !bFlag, the plain
// subscriptions, then ValueSubscriptions' slot 3.
NETVARS_API void NetVarInternalPropertyUpdate_Value(FNetVarSubscriberList* List, FNetworkedVariable* Node, bool bFlag);
// 0x14470dd60: Object and Array; the plain subscriptions (flag not read).
NETVARS_API void NetVarInternalPropertyUpdate_Object(FNetVarSubscriberList* List, FNetworkedVariable* Node, bool bFlag);

// The registry's per-store entry (value of FNetVarSubscriptionRegistry::StoreSubscriptions). Shipping sizeof 0x58 (pair stride 0x68).
// Built on the stack in 0x144652bb0 as {Store, empty map} and moved in.
struct FNetVarStoreSubscriptions
{
	explicit FNetVarStoreSubscriptions(FNetVarStore* InStore)
		: Store(InStore)
	{
	}
	FNetVarStoreSubscriptions(FNetVarStoreSubscriptions&&) = default;
	FNetVarStoreSubscriptions& operator=(FNetVarStoreSubscriptions&&) = default;
	FNetVarStoreSubscriptions(const FNetVarStoreSubscriptions&) = delete;
	FNetVarStoreSubscriptions& operator=(const FNetVarStoreSubscriptions&) = delete;

	FNetVarStore* Store;                                        // +0x00 = the key (0x14465d010 reads its records through it)
	TMap<uint16, TUniquePtr<FNetVarSubscriberList>> Lists;      // +0x08 node index -> list (pair stride 24, key hash = index)
};

// Handle set comparator / hash, read from the probes in 0x14467c280 and the Emplace 0x14463d8a0: only the int32 at +0x08 is hashed
// (identity) and compared; the registry pointer and the FString are not.
FORCEINLINE bool operator==(const FNetVarSubscriptionHandle& A, const FNetVarSubscriptionHandle& B)
{
	return A.SubscriptionId == B.SubscriptionId;
}

FORCEINLINE uint32 GetTypeHash(const FNetVarSubscriptionHandle& Handle)
{
	return GetTypeHash(Handle.SubscriptionId);
}

// Value subscription: the other 0x20-byte FNetVarSubscription subclass (vtable 0x1480239C0, ctor 0x1446486a0 / base part 0x1446ab7b0).
// Shipping +0x10 holds a heap delegate called through its instance vtable +0x58 with &Node->Value (+0x38); +0x18 = the value type id.
// Kept in the subscriber list's ValueSubscriptions (+0x10) and run by the value-type update 0x14470dd00 with the changed node.
// Here the callback is a type-erased TFunction taking the node (FNetVarSubscriptionManager::SubscribeValue reads the value). Name INFERRED.
class NETVARS_API FNetVarValueSubscription : public FNetVarSubscription
{
public:
	FNetVarValueSubscription(TFunction<void(FNetworkedVariable*)> InCallback, uint8 InValueType);
	// slot 1, 0x144653900: List->ValueSubscriptions.Add(this)
	virtual void AddToList(FNetVarSubscriberList* InList) override;
	// slot 2, 0x144675670: List->ValueSubscriptions.Remove(this)
	virtual void RemoveFromList(FNetVarSubscriberList* InList) override;
	// slot 3, 0x14466a020: only a node of the subscribed type reaches the callback
	virtual void Invoke(FNetworkedVariable* Node) override;

	TFunction<void(FNetworkedVariable*)> Callback;
	uint8 ValueType;                                 // shipping +0x18
};

// Child subscriptions: shipping 0x28-byte subclasses, child-added vtable 0x14804C2F0 (base ctor 0x14464a960, AddToList 0x144653950 -> list +0x40)
// and child-removed vtable 0x14804C310 (base 0x14464ae10, AddToList 0x1446539a0 -> list +0x50). +0x18 holds a heap TDelegate<void(const FNetVarRef&)>,
// +0x20 the child type filter; slot 3 (0x1446e2a00) is called with the child's FNetVarRef and runs the delegate when the child node's type equals
// the filter. Created by the child-subscription helpers (e.g. 0x1446b5a20 / 0x1446b6fa0 / 0x144718ca0). Here the callback is a TFunction and a
// filter of 0 accepts every type.
class NETVARS_API FNetVarChildSubscription : public FNetVarSubscription
{
public:
	FNetVarChildSubscription(TFunction<void(const FNetVarRef&)> InCallback, uint8 InTypeFilter, bool bInRemoved);
	virtual void AddToList(FNetVarSubscriberList* InList) override;
	virtual void RemoveFromList(FNetVarSubscriberList* InList) override;
	// Child subscriptions are only run through InvokeChild.
	virtual void Invoke(FNetworkedVariable* Node) override {}
	// 0x1446e2a00
	void InvokeChild(const FNetVarRef& Child);

	TFunction<void(const FNetVarRef&)> Callback;
	uint8 TypeFilter;
	bool bRemoved;
};

// The subscription registry. Shipping sizeof 0x178: Malloc 0x178 + memset + TSet inits, inlined in UNetVarSystem's ctor 0x14464c430,
// which stores it at UNetVarSystem +0x80 and sets +0xA8 = the system.
class NETVARS_API FNetVarSubscriptionRegistry
{
public:
	FNetVarSubscriptionRegistry() = default;
	FNetVarSubscriptionRegistry(const FNetVarSubscriptionRegistry&) = delete;
	FNetVarSubscriptionRegistry& operator=(const FNetVarSubscriptionRegistry&) = delete;

	// 0x144652bb0 (this, ret, Listener (hashed as a pointer), &Ref.Id, Subscription (ownership passes to the registry))
	FNetVarSubscriptionHandle Register(UObject* Listener, const FNetVarId& Id, FNetVarSubscription* Subscription);
	// 0x14467c280 (Handle by value: the callee destroys it). Releases a handle returned by Register.
	void Unregister(UObject* Listener, FNetVarSubscriptionHandle Handle);
	// (mc helper #56) 0x14467be90 (12 callers): every handle Listener holds is released (copy of its handle set, Unregister per handle), then
	// its ListenerHandles entry is removed. Listeners are only hashed (PointerHash), never dereferenced: TNetVarMapWatcher passes itself.
	void UnregisterAll(UObject* Listener);
	// 0x14465d010: the store's change notification for node {1, Index}. Callers (all reconstructed): SwitchActiveChild 0x14466e740,
	// RestoreActiveChild 0x14466f740, NetVarApplyValueUpdates 0x14467c580.
	void NotifyPropertyChanged(FNetVarStore* Store, uint16 Index);
	// 0x1446684a0: same dispatch for an id, with flag true (the value-type update then does nothing). Caller: NotifyDirtyTree 0x144670e40.
	void NotifySubscriptions(const FNetVarId& Id);
	// 0x14466b850 (this, &OldId, &NewId), called by FNetVarStoreSet::SwitchActiveChild 0x14466e740 / RestoreActiveChild 0x14466f740.
	// (bin0 helper #13) Real: moves Old's listener list into New's (created + named like Register when missing). Name kept for the API.
	void Unknown14466B850(const FNetVarId& OldId, const FNetVarId& NewId);
	// 0x14465ca70 (this, &NewParentId, &Id), called by FNetVarStoreSet::NotifyChildAttached 0x14466e4a0. (bin0 helper #13)
	// Real: marks NewParentId dirty (+0x50 = 1), then runs NewParentId's child-added subscriptions with the stack ref {NewParentId, Id}.
	void Unknown14465CA70(const FNetVarId& NewParentId, const FNetVarId& Id);
	// 0x14465ccd0 (bin0h9 f_0x14465ccd0): Id was detached from ParentId: the parent's dirty node gets +0x50 = 1 and loses Id's dirty node, the
	// parent's child-removed subscriptions run with {ParentId, Id}, and Id is queued in RemovedIds. Name INFERRED.
	void NotifyChildDetached(const FNetVarId& ParentId, const FNetVarId& Id);
	// 0x144666860 (Id by value: rdx = pointer to the caller's copy). Called first by NotifyPropertyChanged. Clears the node's Flag19 and returns
	// Id's dirty-tree node, creating it (and, recursively, its ancestors') on a miss.
	FNetVarDirtyNode* MarkDirty(FNetVarId Id);
	// 0x144670e40 (bin0 helper #13): for each dirty child of Node: NotifySubscriptions(child id) (0x1446684a0), then recurse into it.
	void NotifyDirtyTree(FNetVarDirtyNode* Node);
	// 0x144662fa0 (bin0 helper #13): takes the dirty tree (DirtyRoot moved out, DirtyNodes emptied), notifies it (0x144670e40), frees it.
	// Callers 0x144654510 / 0x14465501c are in UNetVarSystem (0x144654780 = the message apply). Name INFERRED.
	void FlushDirty();

	// (bin0 helper #12) The dirty tree of 0x144666860 (ctor: default TMap inits, MaxBits 128 / FirstFree -1). Names INFERRED.
	TMap<FNetVarId, FNetVarDirtyNode*> DirtyNodes;  // +0x00 every dirty id -> its node (Emplace 0x14463f3e0, probe 0x14463fd20); not owning
	// (bin0 helper #13) +0x50..+0xA7 is one FNetVarDirtyNode (was DirtyRoots map + Unknown0A0 byte + pad): 0x144662fa0 moves the map and the
	// byte at +0xA0 together and passes the moved node to 0x144670e40, which walks child nodes with the same code. Its Children = the root ids.
	FNetVarDirtyNode DirtyRoot;                                    // +0x50
	U_Interface_NetVarSystem* Owner = nullptr;                    // +0xA8 the UNetVarSystem that owns the registry (0x14464c430)
	TMap<FNetVarStore*, FNetVarStoreSubscriptions> StoreSubscriptions; // +0xB0 key hash = PointerHash(Store)
	int32 FirstFreeSubscriptionIndex = 0;                          // +0x100 lowest free slot in Subscriptions
	uint8 Pad104[0x04] = {};
	TArray<FNetVarSubscription*> Subscriptions;                    // +0x108 indexed by FNetVarSubscriptionHandle::SubscriptionId; null = free slot
	TMap<UObject*, TSet<FNetVarSubscriptionHandle>> ListenerHandles; // +0x118 listener -> its handles (pair stride 96, PointerHash)
	// (bin0 helper #14 / mc helper #39) +0x168 ids whose subscriber lists PurgeRemovedLists 0x1446713d0 drops (element stride 24 = FNetVarId; it
	// reads word +0x02 (Index) and qword +0x10 (Store)). Zeroed by the ctor's memset (= the empty TArray). Name INFERRED.
	TArray<FNetVarId> RemovedIds;                                  // +0x168

	// (bin0 helper #14 / mc helper #39) 0x1446713d0: for every RemovedIds entry, drops the subscriber list of {Store, Index}; then
	// RemovedIds.Empty(). Callers: UNetVarSystem::ApplyMessages 0x144654e13, CollectChanges 0x144657cb2. Name INFERRED.
	void PurgeRemovedLists();
};

// (bin0 helper #10, Theo-approved) The subscription context IS the UNetVarSystem: its ctor 0x14464c430 allocates the registry at this +0x80
// (UNetVarSystem::SubscriptionRegistry) and the manager (+0x30) as an 8-byte {this}. The former overlay struct FNetVarSubscriptionContext is gone.

// 0x1446572a0 (5 callers; first reconstructed file-local in ULuauBehavior.cpp): the handle goes by value to its own registry's Unregister
// (FString copied, 0x14467c280), then Handle.Registry is cleared. Name INFERRED.
inline void NetVarReleaseSubscription(FNetVarSubscriptionHandle& Handle, UObject* Listener)
{
	Handle.Registry->Unregister(Listener, Handle);
	Handle.Registry = nullptr;
}

// U_Interface_NetVarSystem +0x30. Shipping sizeof 8 (Malloc 8 in 0x14464c430).
class FNetVarSubscriptionManager
{
public:
	// Header template; shipping instantiation 0x145358dd0 (UA2FeatureFlagSubsystem, callback 0x145374750).
	// Heap TDelegate<void()> bound with BindUObject (instance vtable 0x1485535f8, handle 0x140fc5500, weak object 0x14138bc80, method +0x20),
	// moved into a new FNetVarSubscription(.., true, true) (0x14464b870), then Context->Registry->Register (0x144652bb0).
	template<class UserClass>
	FNetVarSubscriptionHandle Subscribe(const FNetVarRef& Ref, UserClass* Listener, void (UserClass::*Method)())
	{
		TUniquePtr<TDelegate<void()>> NewDelegate = MakeUnique<TDelegate<void()>>();
		NewDelegate->BindUObject(Listener, Method);
		FNetVarSubscriptionRegistry* Registry = Context->SubscriptionRegistry; // *(Context + 0x80)
		return Registry->Register(Listener, Ref.Id, new FNetVarSubscription(MoveTemp(NewDelegate), true, true));
	}


	// (value-subscription helpers) Shipping instantiations 0x1453d3640 (AAxGameState, bool) / 0x1453d2fe0 (UA2OutOfBoundsComponent, number) and
	// the 19 UPropMovementComponent bindings: a value subscription of type TNode on Ref whose callback gets the node's value; registered
	// (0x144652bb0) with Listener. The callback is not run here.
	template<typename TNode, typename TValue>
	FNetVarSubscriptionHandle SubscribeValue(const FNetVarRef& Ref, UObject* Listener, uint8 ValueTypeId, TFunction<void(const TValue&)> Callback)
	{
		FNetVarSubscriptionRegistry* Registry = Context->SubscriptionRegistry; // *(Context + 0x80)
		TFunction<void(FNetworkedVariable*)> NodeCallback = [Callback = MoveTemp(Callback)](FNetworkedVariable* Node)
		{
			Callback(static_cast<TNode*>(Node)->Value); // node +0x38
		};
		return Registry->Register(Listener, Ref.Id, new FNetVarValueSubscription(MoveTemp(NodeCallback), ValueTypeId));
	}

	// The child-subscription helpers (0x1446b5a20 / 0x1446b6fa0 for the map watchers, 0x144718ca0 for UObject listeners): a child-added and a
	// child-removed subscription on Ref (listener = Listener), then, unless bSkipExisting, OnAdded for every existing child whose type passes the
	// filter (0 = any). The handles stay with the registry (UnregisterAll(Listener) drops them).
	NETVARS_API void SubscribeChildren(const FNetVarRef& Ref, UObject* Listener, TFunction<void(const FNetVarRef&)> OnAdded,
		TFunction<void(const FNetVarRef&)> OnRemoved, uint8 TypeFilter, bool bSkipExisting);

	UNetVarSystem* Context;                   // +0x00 the owning system (0x14464c430)
};

static_assert(sizeof(FNetVarSubscriberList) == 0x60 && STRUCT_OFFSET(FNetVarSubscriberList, ValueSubscriptions) == 0x10
	&& STRUCT_OFFSET(FNetVarSubscriberList, Subscriptions) == 0x20 && STRUCT_OFFSET(FNetVarSubscriberList, ChildRemovedSubscriptions) == 0x50,
	"shipping list layout (0x14464e990 / 0x1446704f0 / 0x14470dd00)");
static_assert(sizeof(FNetVarStoreSubscriptions) == 0x58 && STRUCT_OFFSET(FNetVarStoreSubscriptions, Lists) == 0x08,
	"shipping: pair stride 0x68, map at pair +0x10 (0x144652bb0)");
static_assert(sizeof(TPair<uint16, TUniquePtr<FNetVarSubscriberList>>) == 0x10, "shipping: pair stride 24 with the hash links");
static_assert(sizeof(TPair<UObject*, TSet<FNetVarSubscriptionHandle>>) == 0x58, "shipping: pair stride 96 with the hash links");
static_assert(sizeof(TSetElement<FNetVarSubscriptionHandle>) == 0x28, "shipping: handle set element stride 40 (0x14467c280)");
static_assert(sizeof(FNetVarDirtyNode) == 0x58 && STRUCT_OFFSET(FNetVarDirtyNode, Unknown50) == 0x50, "shipping: Malloc 0x58 in 0x144666860");
static_assert(sizeof(TSetElement<TPair<FNetVarId, FNetVarDirtyNode*>>) == 40, "shipping: element stride 40 (0x14463fd20 / 0x14463f3e0)");
static_assert(STRUCT_OFFSET(FNetVarSubscriptionRegistry, DirtyNodes) == 0x00 && STRUCT_OFFSET(FNetVarSubscriptionRegistry, DirtyRoot) == 0x50
	&& STRUCT_OFFSET(FNetVarSubscriptionRegistry, DirtyRoot) + STRUCT_OFFSET(FNetVarDirtyNode, Unknown50) == 0xA0,
	"shipping dirty tree (0x144666860, 0x144662fa0)");
static_assert(STRUCT_OFFSET(FNetVarSubscriptionRegistry, Owner) == 0xA8 && STRUCT_OFFSET(FNetVarSubscriptionRegistry, StoreSubscriptions) == 0xB0
	&& STRUCT_OFFSET(FNetVarSubscriptionRegistry, FirstFreeSubscriptionIndex) == 0x100
	&& STRUCT_OFFSET(FNetVarSubscriptionRegistry, Subscriptions) == 0x108
	&& STRUCT_OFFSET(FNetVarSubscriptionRegistry, ListenerHandles) == 0x118
	&& STRUCT_OFFSET(FNetVarSubscriptionRegistry, RemovedIds) == 0x168, "shipping registry offsets (0x144652bb0 / 0x14467c280 / 0x1446713d0)");
static_assert(sizeof(FNetVarSubscriptionRegistry) == 0x178, "shipping: Malloc 0x178 in 0x14464c430");
static_assert(sizeof(FNetVarSubscriptionManager) == 0x8, "shipping: Malloc 8 in 0x14464c430");
