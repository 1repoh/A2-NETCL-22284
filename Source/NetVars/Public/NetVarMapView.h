// @reconstructed
// NOTE: (mc helper #56) NetVars typed map view and its owned watcher. Plain native C++ (no reflection); type names INFERRED (no RTTI).
// NOTE:   Shipping instantiates both for float (number children) and FString (string children). Evidence: decomp scratchpad\mc49\d1.c
// NOTE:   (0x1446d8c20, 0x1446d8f40, 0x1446d94b0, 0x1446be1b0, 0x14469c9f0, 0x14469cac0) and scratchpad\mc56\a1.c / a2.c.
// NOTE: (mc helper #59) GetValues/RefreshValues<FString> (0x1446d9750), watcher +0xA0 typed (TMap<FName, FNetVarSubscriptionHandle>), Bind
// NOTE:   0x1446fbd10 / 0x1446fc000, SubscribeChildren 0x1446b8780 / 0x1446b8a10 and the child lambdas 0x1446c65b0 / 0x1446c6740 / 0x1446c8290.
// NOTE:   Evidence: scratchpad\mc59\d1.c, d2.c, d3.c.
#pragma once

#include "CoreMinimal.h"
#include "NetVarStore.h"
#include "NetVarSubscriptionRegistry.h" // (mc helper #59) FNetVarSubscriptionHandle (watcher +0xA0)

// A map-valued node seen as TMap<FName, T>: every child of the object node is one entry (child name -> child value). Shipping sizeof 0xA0:
// a stack object in its writers (ATicketManager::UpdateTeamSizes 0x14472bf60, GenerateTeamDisplayStrings 0x144720790) and readers
// (UModuleState::RefreshTeamSizes 0x1446f6c80, ...), and the first member of TNetVarMapWatcher.
template<typename T>
struct TNetVarMapView
{
	// Inlined in every caller: Ref = FNetVarRef() (0x14469a700), Values = the empty-map state; Node is NOT written.
	TNetVarMapView() = default;
	TNetVarMapView(const TNetVarMapView&) = delete;
	TNetVarMapView& operator=(const TNetVarMapView&) = delete;

	// float: 0x1446df7d0 (this, ret). Node = the record's node (pool select of Ref.Id), Values rebuilt from it (RefreshValues); then, when
	// Ref's index has no pending replacement, the linked record's vslots 2/3 are called (results unused); returns a copy of Values
	// (0x142fb3590). (mc helper #59) FString: no out-of-line instance exists; the identical body is inlined in ULoadedGameMode's callback
	// 0x1446f01f0 (view at ULoadedGameMode +0x178: Node +0x1C0, Values +0x1C8; RefreshValues 0x1446d9750, HasPendingReplacement, vslots 2/3,
	// then the copy 0x140fd65e0). Defined out of line here like the float instance.
	TMap<FName, T> GetValues();

	// float: 0x1446d94b0, FString: 0x1446d9750 (this = &Node). Values.Empty(), then one Values.Add (float 0x1446af350, FString 0x1410a67e0)
	// per Node->ChildIndices pair: (child name, the value at +0x38 of Children[child index]).
	void RefreshValues();

	// float: 0x1446d8c20, FString: 0x1446d8f40 (this = &Node, ret). A new FNetworkedObject named FName(Node->NameString) (Malloc 0xA0 + ctor
	// 0x14464b970, tracker 0x144648020) with one new value child per Values pair (number: Malloc 0x48, tracker 0x144647db0; string: Malloc 0x50,
	// tracker 0x144647e40), each appended with Children.Add + ChildIndices.Add(Name, index) (0x141031ca0). Returned as the owning pointer.
	FNetVarNodePtr MakeNode() const;

	// Inlined in UpdateTeamSizes 0x14472bf60 (float) and GenerateTeamDisplayStrings 0x144720790 (FString): Node = the record's node,
	// Values = NewValues (copy-assign 0x142fb3590 / 0x140fd65e0), then the store-level replace 0x14467d010 with the made node, bRemoveMissing
	// true and an empty exclude set (xmmword 0x14733d810 = the empty-set header).
	void SetValues(const TMap<FName, T>& NewValues)
	{
		Node = (Ref.Id.Local.PoolSelect == 0 ? Ref.Id.StoreData->Records0 : Ref.Id.StoreData->Records1).GetData()[Ref.Id.Local.Index]->Node;
		Values = NewValues;
		Ref.Id.StoreData->ReplaceNode(MakeNode(), Ref.Id.Local.Index, true, TSet<FName>());
	}

	FNetVarRef Ref;              // +0x00
	FNetworkedVariable* Node;    // +0x48 the map's object node (set before every use; never initialised by the shipping callers)
	TMap<FName, T> Values;       // +0x50 the last read / written entries
};

template<> NETVARS_API TMap<FName, float> TNetVarMapView<float>::GetValues();
template<> NETVARS_API void TNetVarMapView<float>::RefreshValues();
template<> NETVARS_API TMap<FName, FString> TNetVarMapView<FString>::GetValues();
template<> NETVARS_API void TNetVarMapView<FString>::RefreshValues();
template<> NETVARS_API FNetVarNodePtr TNetVarMapView<float>::MakeNode() const;
template<> NETVARS_API FNetVarNodePtr TNetVarMapView<FString>::MakeNode() const;

static_assert(sizeof(TNetVarMapView<float>) == 0xA0 && STRUCT_OFFSET(TNetVarMapView<float>, Node) == 0x48
	&& STRUCT_OFFSET(TNetVarMapView<float>, Values) == 0x50, "shipping 0xA0 view (0x1446d8c20: this = view + 0x48, Values at +0x08)");
static_assert(sizeof(TNetVarMapView<FString>) == 0xA0, "shipping 0xA0 view (0x14469b200)");

// Owned watcher of a map-valued node: UModuleState +0x240 "Scores" / +0x248 "Rounds" / +0x250 "TeamSizes" (float) and +0x258
// "TeamDisplayStrings" (FString), created in 0x1446e89b0 (Malloc 0xF0 + ctor 0x1446be1b0, deleted through 0x14469c9f0 / 0x14469cac0 when
// replaced). Shipping sizeof 0xF0.
template<typename T>
class TNetVarMapWatcher
{
public:
	// 0x1446be1b0 (this, InRef by value): View default-constructed (FNetVarRef() 0x14469a700, empty map), the +0xA0 storage set to the empty-set
	// state, View.Ref = InRef (0x1446c2a30, our FNetVarRef::operator=(&&) which leaves InRef registered), then InRef's dtor releases it.
	explicit TNetVarMapWatcher(FNetVarRef InRef)
	{
		View.Ref = MoveTemp(InRef);
	}
	TNetVarMapWatcher(const TNetVarMapWatcher&) = delete;
	TNetVarMapWatcher& operator=(const TNetVarMapWatcher&) = delete;

	// Inlined in the deleters 0x14469c9f0 (float) / 0x14469cac0 (FString): while View.Ref has a holder, the holder's subscription registry
	// (Holder +0x30 manager -> its system +0x80) drops every subscription this watcher holds (UnregisterAll 0x14467be90, listener = this);
	// then the +0xA0 storage and the view are destroyed, and the 0xF0 block is freed.
	~TNetVarMapWatcher();

	// (mc helper #59) Handler signature: shipping TFunction invokers get (storage, &Key, &Value) (e.g. 0x1446cd020 -> 0x1446c40e0 reads
	// *a3 as float; 0x1446c4210 FString::operator= from a3), so both parameters are references.
	using FOnEntry = TFunction<void(const FName& /*Key*/, const T& /*Value*/)>;
	using FOnEntryRemoved = TFunction<void(const FName& /*Key*/)>;
	using FOnChild = TFunction<void(const FNetVarRef& /*Child*/)>;

	// (mc helper #59) float 0x1446fbd10 (3 callers, all in 0x1446e89b0), FString 0x1446fc000. Name INFERRED. Parameters by value (the callee
	// destroys all three). Builds the child-removed functor [OnRemoved, this] (heap 0x60, functor vtable 0x14804FA88, invoker 0x1446cd170 ->
	// 0x1446c8290) and the child-added functor [OnAdded, OnChanged, this] (heap 0xA0, vtable 0x14804FA48, invoker float 0x1446cd150 ->
	// 0x1446c65b0 / FString 0x1446cd160 -> 0x1446c6740), then SubscribeChildren(this, copy of View.Ref (0x1446488b0), added, removed, false).
	void Bind(FOnEntry OnAdded, FOnEntryRemoved OnRemoved, FOnEntry OnChanged);

	// (mc helper #59) float 0x1446b8780, FString 0x1446b8a10 (one caller each: Bind). Name INFERRED. Ref and both functors by value (destroyed
	// by the callee). Registers a child-added and a child-removed subscription on Ref (listener = Listener), then, unless bSkipExisting, runs
	// OnChildAdded for every existing child of Ref whose node type is T's type id (a fresh FNetVarRef {ParentId = child's parent, Id = child,
	// Holder = Ref.Holder}).
	static void SubscribeChildren(TNetVarMapWatcher* Listener, FNetVarRef Ref, FOnChild OnChildAdded, FOnChild OnChildRemoved, bool bSkipExisting);

	TNetVarMapView<T> View;  // +0x00
	// +0xA0 (mc helper #59, typed from 0x1446c65b0 / 0x1446c8290): child name -> the value subscription made for that child by the child-added
	// functor (Emplace 0x1446b0010; Find + release 0x1446572a0 + Remove 0x1446f4c90 in the child-removed functor). Element stride 48 = FName +
	// handle (its FString at element +0x18, freed by 0x141fdcd00 in the deleters). Name INFERRED.
	TMap<FName, FNetVarSubscriptionHandle> ValueSubscriptions;
};

template<> NETVARS_API TNetVarMapWatcher<float>::~TNetVarMapWatcher();
template<> NETVARS_API TNetVarMapWatcher<FString>::~TNetVarMapWatcher();
template<> NETVARS_API void TNetVarMapWatcher<float>::Bind(FOnEntry OnAdded, FOnEntryRemoved OnRemoved, FOnEntry OnChanged);
template<> NETVARS_API void TNetVarMapWatcher<FString>::Bind(FOnEntry OnAdded, FOnEntryRemoved OnRemoved, FOnEntry OnChanged);
template<> NETVARS_API void TNetVarMapWatcher<float>::SubscribeChildren(TNetVarMapWatcher* Listener, FNetVarRef Ref, FOnChild OnChildAdded,
	FOnChild OnChildRemoved, bool bSkipExisting);
template<> NETVARS_API void TNetVarMapWatcher<FString>::SubscribeChildren(TNetVarMapWatcher* Listener, FNetVarRef Ref, FOnChild OnChildAdded,
	FOnChild OnChildRemoved, bool bSkipExisting);

static_assert(sizeof(TNetVarMapWatcher<float>) == 0xF0 && STRUCT_OFFSET(TNetVarMapWatcher<float>, ValueSubscriptions) == 0xA0,
	"shipping Malloc 0xF0 (0x1446e89b0), storage at +0xA0 (0x1446be1b0)");
static_assert(sizeof(TNetVarMapWatcher<FString>) == 0xF0, "shipping Malloc 0xF0 (0x1446e89b0)");
