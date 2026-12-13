// @reconstructed
// NOTE: NetVars subscription registry (bin0 helper #9). Done: Register 0x144652bb0, Unregister (handle release) 0x14467c280, the change dispatch
// NOTE:   NotifyPropertyChanged 0x14465d010 / NotifySubscriptions 0x1446684a0 -> per-type update table 0x14957CD50 -> Internal_PropertyUpdate
// NOTE:   0x14470dd00 (value types) / 0x14470dd60 (Object/Array) -> FNetVarSubscriberList::NotifySubscriptions 0x1446704f0 -> slot 3 (Invoke 0x14466a050).
// NOTE:   Subscriber list dtor 0x14464e990. Node path string = FNetVarId::ToString 0x144665f80 (NetVarRef.cpp). Layouts asserted in the header.
// NOTE: bin0 helper #11: slot 3 now gets the node (Invoke(Node) at 0x14470dd39 / 0x14467051c); FNetVarSubscription::List (+0x08) replaces Unknown08.
// NOTE: (bin0 helper #12) Done: MarkDirty 0x144666860 (dirty tree DirtyNodes +0x00 / DirtyRoots +0x50, FNetVarDirtyNode 0x58), the child
// NOTE:   notifications 0x14465ca70 (attach) / 0x14465ccd0 (detach) and the child subscriptions (list +0x40 / +0x50, slot 3 0x1446e2a00).
// NOTE: (mc helper #56) Done: UnregisterAll 0x14467be90.
// NOTE: Finding: the subscription context is the UNetVarSystem itself (registry at +0x80, manager = new {this}).
#include "NetVarSubscriptionRegistry.h"
#include "NetVarStore.h"
#include "NetworkedVariable.h"
#include "UNetVarSystem.h"
#include "Internationalization/Regex.h"

// GNetVarPropertyUpdateFns (0x14957CD50) is defined in NetworkedVariable.cpp, next to the registrars that fill it (bin0 helper #10, Theo-approved).

// 0x14470dd00
void NetVarInternalPropertyUpdate_Value(FNetVarSubscriberList* List, FNetworkedVariable* Node, bool bFlag)
{
	if (!bFlag)
	{
		List->NotifySubscriptions(Node);
		for (FNetVarSubscription* Subscription : List->ValueSubscriptions)
		{
			Subscription->Invoke(Node); // slot 3, rdx = Node (0x14470dd39)
		}
	}
}

// 0x14470dd60 (a tail jump; the flag is not read)
void NetVarInternalPropertyUpdate_Object(FNetVarSubscriberList* List, FNetworkedVariable* Node, bool bFlag)
{
	List->NotifySubscriptions(Node);
}

// 0x14464e990
FNetVarSubscriberList::~FNetVarSubscriberList()
{
	for (FNetVarSubscription* Subscription : ValueSubscriptions)
	{
		delete Subscription;
	}
	for (FNetVarSubscription* Subscription : Subscriptions)
	{
		delete Subscription;
	}
	for (FNetVarSubscription* Subscription : Unknown30)
	{
		delete Subscription;
	}
	for (FNetVarSubscription* Subscription : ChildAddedSubscriptions)
	{
		delete Subscription;
	}
	for (FNetVarSubscription* Subscription : ChildRemovedSubscriptions)
	{
		delete Subscription;
	}
}

// 0x1446704f0
void FNetVarSubscriberList::NotifySubscriptions(FNetworkedVariable* Node)
{
	for (FNetVarSubscription* Subscription : Subscriptions)
	{
		Subscription->Invoke(Node); // slot 3, rdx = Node (0x14467051c)
	}
}

// 0x144652bb0
FNetVarSubscriptionHandle FNetVarSubscriptionRegistry::Register(UObject* Listener, const FNetVarId& Id, FNetVarSubscription* Subscription)
{
	FNetVarStore* Store = Id.Store;
	const uint16 Index = Id.Local.Index;
	if (!StoreSubscriptions.Contains(Store))
	{
		StoreSubscriptions.Add(Store, FNetVarStoreSubscriptions(Store)); // Emplace 0x14463df40
	}
	FNetVarStoreSubscriptions& StoreEntry = StoreSubscriptions[Store]; // no null check in shipping
	if (!StoreEntry.Lists.Contains(Index))
	{
		StoreEntry.Lists.Add(Index, MakeUnique<FNetVarSubscriberList>()); // Emplace 0x14463e5a0
		StoreEntry.Lists[Index]->Name = Id.ToString();                  // 0x144665f80 (inlined), FString move-assign 0x140fbeb00
	}
	Subscription->AddToList(StoreEntry.Lists[Index].Get()); // slot 1
	Subscription->List = StoreEntry.Lists[Index].Get();

	if (FirstFreeSubscriptionIndex == Subscriptions.Num())
	{
		Subscriptions.Add(Subscription);
	}
	else
	{
		Subscriptions[FirstFreeSubscriptionIndex] = Subscription;
	}
	const int32 SubscriptionId = FirstFreeSubscriptionIndex;
	while (FirstFreeSubscriptionIndex < Subscriptions.Num() && Subscriptions[FirstFreeSubscriptionIndex] != nullptr)
	{
		++FirstFreeSubscriptionIndex;
	}

	FNetVarSubscriptionHandle Handle{ this, SubscriptionId, FString("") };
	Handle.DebugName = Id.ToString(); // 0x144665f80 (inlined)
	// Shipping runs the matcher once and discards the result (0x141013850 = FRegexMatcher::FindNext).
	FRegexMatcher Matcher(FRegexPattern(TEXT("[^a-zA-Z0-9\\-|\\._]")), Handle.DebugName);
	Matcher.FindNext();

	ListenerHandles.FindOrAdd(Listener);     // AddByHash 0x14463d520 on a miss; result unused
	ListenerHandles[Listener].Add(Handle);   // Emplace 0x14463d8a0 (copy)
	return Handle;
}

// 0x14467be90 (mc helper #56, decomp scratchpad\mc56\a2.c:464). Name from the IDA DB (INFERRED).
void FNetVarSubscriptionRegistry::UnregisterAll(UObject* Listener)
{
	if (!ListenerHandles.Contains(Listener)) // inlined probe (PointerHash)
	{
		return;
	}
	const TSet<FNetVarSubscriptionHandle> Handles = ListenerHandles.FindChecked(Listener); // second probe + set copy 0x14464f060
	for (const FNetVarSubscriptionHandle& Handle : Handles)
	{
		Unregister(Listener, Handle); // 0x14467c280 (handle copied by value)
	}
	ListenerHandles.Remove(Listener); // 0x144673fb0
}

// 0x14467c280
void FNetVarSubscriptionRegistry::Unregister(UObject* Listener, FNetVarSubscriptionHandle Handle)
{
	if (TSet<FNetVarSubscriptionHandle>* Handles = ListenerHandles.Find(Listener))
	{
		Handles->Remove(Handle); // RemoveByIndex 0x14183afd0 on the first match
	}
	FNetVarSubscription*& Subscription = Subscriptions[Handle.SubscriptionId];
	if (Subscription)
	{
		Subscription->RemoveFromList(Subscription->List); // slot 2
		delete Subscription;
		Subscriptions[Handle.SubscriptionId] = nullptr;
		if (Handle.SubscriptionId < FirstFreeSubscriptionIndex)
		{
			FirstFreeSubscriptionIndex = Handle.SubscriptionId;
		}
	}
}

// 0x14465d010
void FNetVarSubscriptionRegistry::NotifyPropertyChanged(FNetVarStore* Store, uint16 Index)
{
	FNetVarId Id(Store, FNetVarLocalId(1, Index));
	MarkDirty(Id);
	if (StoreSubscriptions.Contains(Store))
	{
		FNetVarStoreSubscriptions& StoreEntry = StoreSubscriptions[Store];
		if (StoreEntry.Lists.Contains(Index))
		{
			FNetworkedVariable* Node = StoreEntry.Store->Data.Records1.GetData()[Index]->Node;
			if ((int32)Node->Type < GNetVarPropertyUpdateFns.Num())
			{
				GNetVarPropertyUpdateFns[Node->Type](StoreEntry.Lists[Index].Get(), Node, false);
			}
		}
	}
}

// 0x1446684a0
void FNetVarSubscriptionRegistry::NotifySubscriptions(const FNetVarId& Id)
{
	if (StoreSubscriptions.Contains(Id.Store))
	{
		FNetVarStoreSubscriptions& StoreEntry = StoreSubscriptions[Id.Store];
		if (StoreEntry.Lists.Contains(Id.Local.Index))
		{
			FNetworkedVariable* Node = (Id.Local.PoolSelect == 0 ? Id.StoreData->Records0 : Id.StoreData->Records1).GetData()[Id.Local.Index]->Node;
			if ((int32)Node->Type < GNetVarPropertyUpdateFns.Num())
			{
				GNetVarPropertyUpdateFns[Node->Type](StoreEntry.Lists[Id.Local.Index].Get(), Node, true); // tail jump
			}
		}
	}
}

// 0x14466b850
void FNetVarSubscriptionRegistry::Unknown14466B850(const FNetVarId& OldId, const FNetVarId& NewId)
{
	// (bin0 helper #13; decomp scratchpad\bin0h12\j2.c:1)
	FNetVarStoreSubscriptions* OldEntry = StoreSubscriptions.Find(OldId.Store);
	if (!OldEntry || !OldEntry->Lists.Contains(OldId.Local.Index))
	{
		return;
	}
	// The old list is released and removed (0x144674ba0 on the now-null slot). Shipping never frees it after the merge below (leak kept).
	FNetVarSubscriberList* OldList = StoreSubscriptions[OldId.Store].Lists[OldId.Local.Index].Release();
	StoreSubscriptions[OldId.Store].Lists.Remove(OldId.Local.Index);
	if (!StoreSubscriptions.Contains(NewId.Store))
	{
		StoreSubscriptions.Add(NewId.Store, FNetVarStoreSubscriptions(NewId.Store)); // Emplace 0x14463df40
	}
	FNetVarStoreSubscriptions& NewEntry = StoreSubscriptions[NewId.Store]; // unchecked
	if (!NewEntry.Lists.Contains(NewId.Local.Index))
	{
		NewEntry.Lists.Add(NewId.Local.Index, MakeUnique<FNetVarSubscriberList>()); // Malloc 0x60 + zero, Emplace 0x14463e5a0
		NewEntry.Lists[NewId.Local.Index]->Name = NewId.ToString();                 // inlined path string (as in Register), move-assign 0x140fbeb00
	}
	NewEntry.Lists[NewId.Local.Index]->TakeSubscriptions(OldList); // tail call 0x1446711b0
}

// 0x1446711b0 (bin0 helper #13, pedis)
void FNetVarSubscriberList::TakeSubscriptions(FNetVarSubscriberList* Other)
{
	for (FNetVarSubscription* Subscription : Other->ValueSubscriptions)
	{
		Subscription->List = this;
	}
	for (FNetVarSubscription* Subscription : Other->Subscriptions)
	{
		Subscription->List = this;
	}
	for (FNetVarSubscription* Subscription : Other->ChildAddedSubscriptions)
	{
		Subscription->List = this;
	}
	for (FNetVarSubscription* Subscription : Other->ChildRemovedSubscriptions)
	{
		Subscription->List = this;
	}
	for (FNetVarSubscription* Subscription : Other->Unknown30)
	{
		Subscription->List = this;
	}
	ValueSubscriptions.Append(MoveTemp(Other->ValueSubscriptions));
	Subscriptions.Append(MoveTemp(Other->Subscriptions));
	ChildAddedSubscriptions.Append(MoveTemp(Other->ChildAddedSubscriptions));
	ChildRemovedSubscriptions.Append(MoveTemp(Other->ChildRemovedSubscriptions));
	Unknown30.Append(MoveTemp(Other->Unknown30));
}

// 0x14465ca70 (bin0 helper #13; decomp scratchpad\bin0h13\j1.c:781): a child was attached under NewParentId.
void FNetVarSubscriptionRegistry::Unknown14465CA70(const FNetVarId& NewParentId, const FNetVarId& Id)
{
	MarkDirty(NewParentId)->Unknown50 = 1; // 0x144666860 on a copy, byte +0x50
	if (!StoreSubscriptions.Contains(NewParentId.Store) || !StoreSubscriptions[NewParentId.Store].Lists.Contains(NewParentId.Local.Index))
	{
		return;
	}
	FNetVarSubscriberList* List = StoreSubscriptions[NewParentId.Store].Lists[NewParentId.Local.Index].Get();
	// Stack ref {1, NewParentId, Id, Owner, 0, 0, 0} registered with Owner's tracker (0x144651880 on Owner +0x28) and released by its dtor
	// (0x144675870 when Owner is set) = the 4-arg FNetVarRef ctor + dtor.
	FNetVarRef Ref(NewParentId, Id, Owner, false);
	// slot 3 of each child-added subscription with the stack ref (iterated on a copy: a callback may subscribe or unsubscribe)
	const TArray<FNetVarSubscription*> Subscriptions = List->ChildAddedSubscriptions;
	for (FNetVarSubscription* Subscription : Subscriptions)
	{
		static_cast<FNetVarChildSubscription*>(Subscription)->InvokeChild(Ref);
	}
}

// 0x14465ccd0
void FNetVarSubscriptionRegistry::NotifyChildDetached(const FNetVarId& ParentId, const FNetVarId& Id)
{
	FNetVarDirtyNode* ParentNode = MarkDirty(ParentId); // 0x144666860
	ParentNode->Unknown50 = 1;
	if (FNetVarDirtyNode** Child = ParentNode->Children.Find(Id)) // 0x14463d760
	{
		FNetVarDirtyNode* Removed = *Child;
		ParentNode->Children.Remove(Id);
		DirtyNodes.Remove(Id);
		delete Removed; // 0x14464d550 + sized free 0x58
	}
	FNetVarStoreSubscriptions* StoreLists = StoreSubscriptions.Find(ParentId.Store);
	TUniquePtr<FNetVarSubscriberList>* ListPtr = StoreLists != nullptr ? StoreLists->Lists.Find(ParentId.Local.Index) : nullptr;
	if (ListPtr != nullptr && ListPtr->IsValid())
	{
		FNetVarRef Ref(ParentId, Id, Owner, false);
		const TArray<FNetVarSubscription*> Subscriptions = (*ListPtr)->ChildRemovedSubscriptions;
		for (FNetVarSubscription* Subscription : Subscriptions)
		{
			static_cast<FNetVarChildSubscription*>(Subscription)->InvokeChild(Ref);
		}
	}
	RemovedIds.Add(Id); // +0x168
}

// ---- child subscriptions ----
FNetVarChildSubscription::FNetVarChildSubscription(TFunction<void(const FNetVarRef&)> InCallback, uint8 InTypeFilter, bool bInRemoved)
	: FNetVarSubscription(nullptr, true, true)
	, Callback(MoveTemp(InCallback))
	, TypeFilter(InTypeFilter)
	, bRemoved(bInRemoved)
{
}

// 0x144653950 (added) / 0x1446539a0 (removed)
void FNetVarChildSubscription::AddToList(FNetVarSubscriberList* InList)
{
	(bRemoved ? InList->ChildRemovedSubscriptions : InList->ChildAddedSubscriptions).Add(this);
}

void FNetVarChildSubscription::RemoveFromList(FNetVarSubscriberList* InList)
{
	(bRemoved ? InList->ChildRemovedSubscriptions : InList->ChildAddedSubscriptions).Remove(this);
}

// 0x1446e2a00: only a child whose node type matches the filter reaches the callback
void FNetVarChildSubscription::InvokeChild(const FNetVarRef& Child)
{
	if (TypeFilter != 0)
	{
		const FNetVarRecord* Record = (Child.Id.Local.PoolSelect != 0 ? Child.Id.StoreData->Records1 : Child.Id.StoreData->Records0).GetData()[Child.Id.Local.Index];
		if (Record == nullptr || Record->Node == nullptr || Record->Node->Type != TypeFilter)
		{
			return;
		}
	}
	if (Callback)
	{
		Callback(Child);
	}
}

void FNetVarSubscriptionManager::SubscribeChildren(const FNetVarRef& Ref, UObject* Listener, TFunction<void(const FNetVarRef&)> OnAdded,
	TFunction<void(const FNetVarRef&)> OnRemoved, uint8 TypeFilter, bool bSkipExisting)
{
	FNetVarSubscriptionRegistry* Registry = Context->SubscriptionRegistry;
	if (OnRemoved)
	{
		Registry->Register(Listener, Ref.Id, new FNetVarChildSubscription(OnRemoved, TypeFilter, true));
	}
	if (OnAdded)
	{
		Registry->Register(Listener, Ref.Id, new FNetVarChildSubscription(OnAdded, TypeFilter, false));
	}
	if (bSkipExisting || !OnAdded || Ref.Id.Store == nullptr)
	{
		return;
	}
	for (const FNetVarId& ChildId : Ref.Id.GetChildIds()) // 0x144667ad0
	{
		const FNetVarRecord* Record = (ChildId.Local.PoolSelect != 0 ? ChildId.StoreData->Records1 : ChildId.StoreData->Records0).GetData()[ChildId.Local.Index];
		if (Record == nullptr || Record->Node == nullptr || (TypeFilter != 0 && Record->Node->Type != TypeFilter))
		{
			continue;
		}
		FNetVarRef Child(ChildId.GetParentId(false), ChildId, Ref.Holder, false);
		OnAdded(Child);
	}
}

// 0x144666860 (bin0 helper #12; decomp scratchpad\bin0h12\j1.c, decomp_verify clean)
FNetVarDirtyNode* FNetVarSubscriptionRegistry::MarkDirty(FNetVarId Id)
{
	(Id.Local.PoolSelect == 0 ? Id.StoreData->Records0 : Id.StoreData->Records1).GetData()[Id.Local.Index]->Node->Flag19 = 0; // byte +0x19
	if (!DirtyNodes.Contains(Id)) // probe 0x14463fd20
	{
		if (Id.Local.PoolSelect != 1 || Id.Local.Index != 0)
		{
			FNetVarDirtyNode* ParentNode = MarkDirty(Id.GetParentId(false)); // 0x1446666e0, then recursion (no null check)
			FNetVarDirtyNode* Node = new FNetVarDirtyNode();                 // Malloc 0x58 (null-checked new result)
			ParentNode->Children.Add(Id, Node);                             // 0x14463f3e0
			DirtyNodes.Add(Id, Node);                                       // 0x14463f3e0
			return Node;
		}
		FNetVarDirtyNode* Node = new FNetVarDirtyNode();
		DirtyRoot.Children.Add(Id, Node); // 0x14463f3e0 on +0x50
		DirtyNodes.Add(Id, Node);
		return Node;
	}
	return DirtyNodes.FindChecked(Id); // second probe 0x14463fd20, unchecked in shipping
}

// 0x14464d550 (bin0 helper #13, pedis: recursive call at 0x14464d715, sized free 0x58 at 0x14464d722)
FNetVarDirtyNode::~FNetVarDirtyNode()
{
	for (const TPair<FNetVarId, FNetVarDirtyNode*>& Pair : Children)
	{
		delete Pair.Value; // null-checked in shipping (delete of null is a no-op)
	}
}

// 0x144670e40 (bin0 helper #13; decomp scratchpad\bin0h13\j1.c:663). Element stride 40: id +0x00, node +0x18.
void FNetVarSubscriptionRegistry::NotifyDirtyTree(FNetVarDirtyNode* Node)
{
	for (const TPair<FNetVarId, FNetVarDirtyNode*>& Pair : Node->Children)
	{
		const FNetVarId Id = Pair.Key; // stack copy
		NotifySubscriptions(Id);       // 0x1446684a0 (flag true: only object/array lists fire)
		NotifyDirtyTree(Pair.Value);
	}
}

// 0x144662fa0 (bin0 helper #13; decomp scratchpad\bin0h13\j1.c:1782)
void FNetVarSubscriptionRegistry::FlushDirty()
{
	FNetVarDirtyNode Dirty(MoveTemp(DirtyRoot)); // map move 0x14364fa80 + byte +0xA0
	DirtyRoot = FNetVarDirtyNode();               // move-assign from an empty node, its dtor 0x14464d550
	DirtyNodes.Empty();                           // inlined TSet::Empty(0) (elements freed, MaxBits back to 128, hash size 1 + rehash 0x144673720)
	NotifyDirtyTree(&Dirty);                      // 0x144670e40
	for (const TPair<FNetVarId, FNetVarDirtyNode*>& Pair : Dirty.Children)
	{
		delete Pair.Value; // 0x14464d550 + sized free 0x58 (null-checked)
	}
	Dirty.Children.Empty(); // inlined Empty(0) + hash rebuild; then the dtor 0x14464d550 on the empty node
}

// 0x1446713d0 (bin0 helper #14 proposal, applied by mc helper #39; decomp scratchpad\bin0h14\j1.c:971)
void FNetVarSubscriptionRegistry::PurgeRemovedLists()
{
	for (const FNetVarId& Id : RemovedIds)
	{
		if (StoreSubscriptions.Contains(Id.Store)) // first probe (PointerHash), then a second probe for the value
		{
			FNetVarStoreSubscriptions& Subs = StoreSubscriptions[Id.Store];
			if (TUniquePtr<FNetVarSubscriberList>* List = Subs.Lists.Find(Id.Local.Index))
			{
				if ((*List)->ValueSubscriptions.Num() != 0 || (*List)->Subscriptions.Num() != 0 || (*List)->ChildAddedSubscriptions.Num() != 0
					|| (*List)->ChildRemovedSubscriptions.Num() != 0 || (*List)->Unknown30.Num() != 0)
				{
					FString Name = (*List)->Name; // copied and destroyed unused in shipping (a compiled-out log)
				}
				Subs.Lists.Remove(Id.Local.Index); // 0x144674ba0 (remove by element id; destroys the TUniquePtr list)
			}
		}
	}
	RemovedIds.Empty(); // Num = 0, then 0x140fcd070(.., 0) when Max != 0
}
