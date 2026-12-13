// @reconstructed
// NetVars value-node model (native, non-reflected). Layouts from shipping evidence; see the comment on each member.
// Names: "NetworkedVariable", "NetworkedObject", "NetworkedObjectBase", "NetworkedVector3" are SHIPPING strings
// (NetVars type registry, 0x14801f148 / 0x148020908 / 0x1480208e0 / 0x148020938, registered by 0x144648020 -> 0x1446470f0).
// FNetworkedBool / FNetworkedNumber / FNetworkedString are INFERRED names (after the UBool/UNumber/UStringNetVar wrappers).
// Offsets are shipping offsets. A2Editor has 12-byte FNames (WITH_CASE_PRESERVING_NAME), so the asserts only run without it.
#pragma once

#include "CoreMinimal.h"
#include "Templates/SharedPointer.h"

class FNetworkedVariable;

// Type ids. Assigned at static init by the per-type registrars (NetworkedVariable.cpp, initializer 0x144729320):
// id = GNetVarNextTypeId++ in the shipping call order Object, Bool, Number, String, Array, type 6, Vector3, Rotation => 1..8
// (equal to the .data initial values and to the ctor type constants).
extern NETVARS_API uint8 GNetVarTypeId_Object;   // 0x14957C9E8
extern NETVARS_API uint8 GNetVarTypeId_Bool;     // 0x14957CD60
extern NETVARS_API uint8 GNetVarTypeId_Number;   // 0x14957CD61
extern NETVARS_API uint8 GNetVarTypeId_String;   // 0x14957CD62
extern NETVARS_API uint8 GNetVarTypeId_Array;    // 0x149580F98 ("NetworkedArray"; FNetworkedArray)
extern NETVARS_API uint8 GNetVarTypeId_Type6;    // 0x149581178 (registrar 0x14470f1d0; name built at runtime; FNetworkedBytes, mc helper #48)
extern NETVARS_API uint8 GNetVarTypeId_Vector3;  // 0x14957CCF8 ("NetworkedVector3")
extern NETVARS_API uint8 GNetVarTypeId_Rotation; // 0x149580FE0 ("NetworkedRotation"; FNetworkedRotation, mc helper #48)
extern NETVARS_API uint8 GNetVarNextTypeId;      // 0x14957C9E9 (.data 1)

// Per-type destroy functions, indexed by FNetworkedVariable::Type. 0x14957D570 (Num at 0x14957D578).
extern NETVARS_API TArray<void (*)(FNetworkedVariable*)> GNetVarDestroyFns;

// Default values of freshly made value nodes (INFERRED names; read from memory by the factories, so they are globals in shipping).
extern NETVARS_API float GNetVarDefaultNumber;   // 0x14957CA00 (.data -1020304.0f)
extern NETVARS_API bool GNetVarDefaultBool;      // 0x149C08270 (zero-initialised, no writer)
extern NETVARS_API FString GNetVarDefaultString; // 0x149C084E0 (= TEXT(""), dynamic initializer 0x140e9f9a0)

// Live node count: ++ in the node ctor 0x14464c150, -- in the dtor 0x144650ba0. 0x149C084D8.
extern NETVARS_API int32 GNetVarNodeCount;

// Base node. Shipping sizeof 0x38 (the dtor 0x144650ba0 frees 0x38 bytes). vtable 0x1480208b0 has a single slot (the dtor).
class NETVARS_API FNetworkedVariable : public TSharedFromThis<FNetworkedVariable, ESPMode::ThreadSafe>
{
public:
	// 0x14464c150
	FNetworkedVariable(const FName& InName, uint8 InType);
	// 0x144650ba0
	virtual ~FNetworkedVariable();

	// +0x00 vptr, +0x08 WeakThis (TSharedFromThis; the dtor drops its weak count at controller+0xC)
	uint8 Type;               // +0x18 indexes GNetVarDestroyFns / the clone table 0x14957CD10
	uint8 Flag19 = 0;         // +0x19 (ctor: dword 0x100 at +0x19)
	uint8 bFlag1A = 1;        // +0x1A (ctor: dword 0x100 at +0x19); meaning unknown
	uint8 Pad1B[5] = {};      // +0x1B..+0x1F zeroed by the ctor (dword +0x19, word +0x1D, byte +0x1F)
	FString NameString;       // +0x20 = Name.ToString()
	FName Name;               // +0x30
};

// Owning node pointer. Shipping owns nodes through a unique pointer whose deleter is the type-table release 0x14465c730
// (never `delete`): hidden-pointer returns in 0x14466a830/0x14466ade0, the per-element inlined release in the Children dtor 0x14464d3c0.
struct NETVARS_API FNetVarNodeDeleter
{
	// 0x14465c730 (out-of-line instance; TUniquePtr null-checks before calling it, as the shipping callers do)
	void operator()(FNetworkedVariable* Node) const;
};
using FNetVarNodePtr = TUniquePtr<FNetworkedVariable, FNetVarNodeDeleter>;

// "NetworkedObjectBase" (shipping string): owns the children. vtable 0x1480208F8: slot 0 dtor 0x144650b60 (-> 0x14464e580), slot 1 0x140f9a560.
// The object dtor 0x14464e580 stores this vtable first, then destroys Children (+0x88) and ChildIndices (+0x38), so both members are declared here.
class NETVARS_API FNetworkedObjectBase : public FNetworkedVariable
{
public:
	FNetworkedObjectBase(const FName& InName, uint8 InType);
	// Non-copyable (owns its children). Needed because NETVARS_API would otherwise instantiate the implicit copy of TArray<FNetVarNodePtr>.
	FNetworkedObjectBase(const FNetworkedObjectBase&) = delete;
	FNetworkedObjectBase& operator=(const FNetworkedObjectBase&) = delete;
	// 0x14464e580
	virtual ~FNetworkedObjectBase() override;

	// slot 1, 0x140f9a560: the shared `xor eax,eax; ret` stub (COMDAT-folded). NOTE: no call through this slot was identified, so its
	// name cannot be recovered; the body returns 0 as in shipping.
	virtual void* UnknownSlot1() const;

	// 0x1446fe400
	FNetworkedVariable* FindChildByName(const FName& InName) const;
	// 0x144675a70 (this, Child): drops Child->Name from ChildIndices, shifts the higher indices down by one, then removes that Children slot
	// (the element released through the destroy table, the rest moved down, ResizeShrink 0x140fb56b0). Caller: FNetVarStoreData::UnlinkNode
	// 0x14466de50, which takes the node out of the slot first. Name INFERRED.
	void RemoveChild(const FNetworkedVariable* Child);

	TMap<FName, int32> ChildIndices;          // +0x38 (TSet 0x50: element stride 20, FirstFreeIndex=-1 +0x68, MaxBits=128 +0x64, HashSize +0x80; ctor 0x14464b970)
	TArray<FNetVarNodePtr> Children;          // +0x88 (data +0x88, num +0x90; iterated by the config merge 0x145413260; dtor 0x14464d3c0)
	uint8 Pad98[8];                           // +0x98 NOTE: not written by the ctor 0x14464b970 and not read by any reconstructed function; use unknown
};

// "NetworkedObject" (shipping string). Shipping sizeof 0xA0 (Malloc 0xA0 in 0x1446b2bd0; scalar-deleting dtor 0x144650b20 frees 0xA0).
// vtable 0x148020918: slot 0 0x144650b20, slot 1 0x140f9a560 (inherited). Its own dtor is trivial (0x14464e580 starts with the base vtable).
class NETVARS_API FNetworkedObject : public FNetworkedObjectBase
{
public:
	// 0x14464b970 (base ctor with type 1)
	explicit FNetworkedObject(const FName& InName);

protected:
	// (Theo) the array factory 0x144643560 inlines the same body with type 5
	FNetworkedObject(const FName& InName, uint8 InType);
};

// "NetworkedArray" (shipping stats name). The factory 0x144643560 builds exactly an FNetworkedObject (Malloc 0xA0, base ctor 0x14464c150 with
// type 5, the same ChildIndices init, vtable 0x148020918) and the array decoder 0x144659c90 fills Children / ChildIndices like the object one,
// with the element index as the child name. No own members or virtuals: shipping uses the FNetworkedObject vtable.
class NETVARS_API FNetworkedArray : public FNetworkedObject
{
public:
	// inlined in 0x144643560 (type literal 5)
	explicit FNetworkedArray(const FName& InName);
};

// Bool node. Shipping sizeof 0x40 (Malloc 64 in the MakeBool exec thunk 0x14467ed70), type 2, vtable 0x148021308.
class NETVARS_API FNetworkedBool : public FNetworkedVariable
{
public:
	FNetworkedBool(const FName& InName, bool InValue);

	bool Value;               // +0x38
	int32 Unknown3C = 0;      // +0x3C zeroed at construction; use unknown
};

// Number node. Shipping sizeof 0x48 (Malloc 72 in the MakeNumber exec thunk), type 3, vtable 0x148021310.
class NETVARS_API FNetworkedNumber : public FNetworkedVariable
{
public:
	FNetworkedNumber(const FName& InName, float InValue);

	float Value;              // +0x38 (the config merge 0x145413260 copies this dword)
	uint8 Unknown3C[8] = {};  // +0x3C qword zeroed at construction; use unknown
};

// String node. Shipping sizeof 0x50 (Malloc 80 in the MakeString exec thunk), type 4, vtable 0x148021318.
class NETVARS_API FNetworkedString : public FNetworkedVariable
{
public:
	FNetworkedString(const FName& InName, const FString& InValue);

	FString Value;            // +0x38
	int32 Unknown48 = 0x200;  // +0x48 dword 0x200 at construction; use unknown
};

// Vector node. Shipping sizeof 0x50 (Malloc 80 in the MakeVector exec thunk), type 7, vtable 0x148020950.
class NETVARS_API FNetworkedVector3 : public FNetworkedVariable
{
public:
	FNetworkedVector3(const FName& InName, const FVector& InValue);
	// (mc helper #52) inlined in the deserializer 0x1447091a0: base ctor type 7 and the vtable only; Value is left unset (the reader fills it).
	explicit FNetworkedVector3(const FName& InName);

	FVector Value;            // +0x38 (24 bytes: OWORD +0x38 + QWORD +0x48)
};

// (mc helper #48) Type-6 node: a byte-array value. Shipping sizeof 0x50 (Malloc 80 in the factory 0x1446b4b10), type 6, vtable 0x14804BDA0
// (dtor 0x1446c8f70: frees +0x38, base dtor, sized Free 0x50). The registrar 0x14470f1d0 builds its type name at runtime (qword 0x149C086B0), so
// the class name is INFERRED. Value reader 0x1446594b0 = TArray<uint8> operator<< 0x14102e380 on +0x38.
class NETVARS_API FNetworkedBytes : public FNetworkedVariable
{
public:
	FNetworkedBytes(const FName& InName, const TArray<uint8>& InValue);

	TArray<uint8> Value;      // +0x38 (copied with ResizeForCopy 0x140fcc1a0 + memcpy)
	uint8 Unknown48[8] = {};  // +0x48 not written by the factory; use unknown
};

// (mc helper #48, moved here from SandboxEngine NetworkedObjectPrefab.h where mc helper #44 declared it) "NetworkedRotation" (shipping string
// 0x14804FB50, the stats name of the tracker 0x1447138d0). Shipping sizeof 0x50 (Malloc 0x50 in the clone 0x1447058d0 and the prefab ctor
// 0x144716fe0), type 8, vtable 0x14804FB68.
class NETVARS_API FNetworkedRotation : public FNetworkedVariable
{
public:
	FNetworkedRotation(const FName& InName, const FRotator& InValue);
	// (mc helper #52) inlined in the deserializer 0x1447090d0: base ctor type 8 and the vtable only; Value is left unset (the reader fills it).
	explicit FNetworkedRotation(const FName& InName);

	FRotator Value;           // +0x38 (24 bytes: OWORD +0x38 + QWORD +0x48, copied raw by 0x1447058d0 / 0x144721ca0 / 0x144716fe0)
};

// 0x14465c730: destroys a node through the per-type destroy table (tail jump with rcx = Node). FNetVarNodeDeleter's body.
NETVARS_API void NetVarReleaseNode(FNetworkedVariable* Node);

// ---------------------------------------------------------------------------------------------------------------------
// NetVar memory statistics (names INFERRED; shipping strings: "Net Var Memory Difference Report", "System", the per-type path names).
// A tree of per-name nodes rooted at the global 0x149C08350 (its children map is the root's +0xC8). Every tracked allocation walks a
// fixed name path, e.g. {"NetworkedVariable", "NetworkedBoolean"} or {"State", "DataNode", "DataTree"}: each node on the way gets
// InclusiveCount += 1 / InclusiveBytes += Size, the leaf also gets InstanceSize / ExactCount / ExactBytes and records the object pointer.
// Child nodes are 0x128-byte TSharedPtr allocations (controller vtable 0x1480243E8, node ctor 0x14464a730, node size 0x118).
// The shipping walkers are unrolled per path depth and size (track 0x144645750 / 0x144644ed0 / 0x144645310 / 0x1446bc100 /
// 0x1446470f0 -> 0x144646ef0 -> 0x144646cb0 / 0x144645b90 / 0x1446461f0 / 0x144646650 -> 0x144646880; untrack 0x1447129a0 /
// 0x1447126a0 / 0x144712820 / 0x144712ca0 / 0x1446472f0 / 0x1446475f0 / 0x1446479d0); NetVarMemoryStatsTrack/Untrack are the
// generic form of the same walk. The report printer 0x144664870 (via 0x14466c780) reads this tree.
// ---------------------------------------------------------------------------------------------------------------------
struct NETVARS_API FNetVarMemoryStatNode
{
	int64 InstanceSize = 0;   // +0x00 set to the tracked size by the leaf track (0x144646cb0: `*(node) = 0xA0`)
	int64 ExactCount = 0;     // +0x08 leaf only (+1 / -1)
	int64 InclusiveCount = 0; // +0x10 every node on the path (+1 / -1)
	int64 ExactBytes = 0;     // +0x18 leaf only (+Size / -Size)
	int64 InclusiveBytes = 0; // +0x20 every node on the path (+Size / -Size)
	TSet<const void*> LiveObjects; // +0x28 leaf: the tracked objects (Add on track 0x14122e610, Remove on untrack 0x1411c8300)
	// +0x78 a second 0x50-byte set (zeroed by 0x14464a730); no tracker touches it (it belongs to the report side), not modelled.
	TMap<FName, TSharedPtr<FNetVarMemoryStatNode>> Children; // +0xC8 (pair stride 32: FName key, TSharedPtr value)
};

// 0x149C08350: the root ("System" in the report). Function-local static so the static-init registrars can't run ahead of it.
NETVARS_API FNetVarMemoryStatNode& NetVarMemoryStatsRoot();
// 0x14957CC60: the pointers whose stats were untracked (Add on untrack 0x141030f60, Remove on track 0x1411c8300).
NETVARS_API TSet<const void*>& NetVarMemoryStatsReleased();
// The two guard bytes every tracker tests: 0x149C08500 (lazy init flag, set to 1 by 0x144678f10 / inline) and 0x149C08501 (stats disabled;
// no writer exists in shipping, so the stats are always on). Returns true when the stats are collected.
NETVARS_API bool NetVarMemoryStatsEnabled();
// Walk Path from the root: track (FindOrAdd children) / untrack (stop at the first missing child; the nodes visited before it are still
// decremented, as in shipping). Callers check NetVarMemoryStatsEnabled() first, like the shipping wrappers.
NETVARS_API void NetVarMemoryStatsTrack(const void* Object, int64 Size, std::initializer_list<FName> Path);
NETVARS_API void NetVarMemoryStatsUntrack(const void* Object, int64 Size, std::initializer_list<FName> Path);

// Allocation statistics (INFERRED names). Called right after each node allocation. They count nodes and bytes per type
// (guards 0x149C08500 / 0x149C08501; the destroy functions undo it). Implemented on the memory-stats tree above.
NETVARS_API void NetVarTrackObjectAllocation(FNetworkedVariable* Node); // 0x144648020 (via 0x1446470f0)
NETVARS_API void NetVarTrackNumberAllocation(FNetworkedVariable* Node); // 0x144647db0
NETVARS_API void NetVarTrackBoolAllocation(FNetworkedVariable* Node);   // 0x144647ed0
NETVARS_API void NetVarTrackStringAllocation(FNetworkedVariable* Node); // 0x144647e40
NETVARS_API void NetVarTrackArrayAllocation(FNetworkedVariable* Node);  // 0x144647f60
NETVARS_API void NetVarTrackVector3Allocation(FNetworkedVariable* Node); // 0x1446480e0 (mc helper #39; called by the vector clone 0x144705960)
NETVARS_API void NetVarTrackBytesAllocation(FNetworkedVariable* Node);   // 0x1446bc830 (mc helper #48; called by the type-6 factory 0x1446b4b10)
NETVARS_API void NetVarTrackRotationAllocation(FNetworkedVariable* Node); // 0x1447138d0 (mc helper #48; called by the rotation clone 0x1447058d0)

// (mc helper #39) Per-type deep-copy functions, indexed by FNetworkedVariable::Type: 0x14957CD10 (Num 0x14957CD18; .data { nullptr }, Num 1, like
// GNetVarDestroyFns). Shipping returns the new node through a hidden pointer (rcx = &Result, rdx = Node), i.e. an owning pointer by value.
// Filled by the registrars in NetworkedVariable.cpp. Callers inline `Type < Num ? Fns[Type](Node) : null` (UNetVarSystem::CollectChanges
// 0x144657620, FNetVarStoreInstance::ApplyAdds 0x144652890, the object/array clones themselves). Name INFERRED.
using FNetVarCloneFn = FNetVarNodePtr (*)(const FNetworkedVariable* Node);
extern NETVARS_API TArray<FNetVarCloneFn> GNetVarCloneFns;

// The inlined clone-table dispatch (no null check of Node; a type outside the table gives a null node).
FORCEINLINE FNetVarNodePtr NetVarCloneNode(const FNetworkedVariable* Node)
{
	return Node->Type < GNetVarCloneFns.Num() ? GNetVarCloneFns[Node->Type](Node) : FNetVarNodePtr();
}

// (mc helper #56) 0x14957CD20 (Num 0x14957CD28; .data { nullptr }, Num 1, like GNetVarCloneFns): per-type value equality, indexed by
// FNetworkedVariable::Type. Callers inline `Type < Num && Fns[Type](A, B)` (a type outside the table counts as "different"):
// FNetVarStoreData::ReplaceNode 0x14467d010 (A = the new node) and the object/array entry 0x144705bb0 for each child pair. Name INFERRED.
using FNetVarEqualFn = bool (*)(const FNetworkedVariable* A, const FNetworkedVariable* B);
extern NETVARS_API TArray<FNetVarEqualFn> GNetVarEqualFns;
// (mc helper #56) 0x14957CD30 (Num 0x14957CD38; .data { nullptr }, Num 1): per-type value assignment Dest <- Src (the object/array entry is
// the empty function 0x140f9a450). Callers inline `Dest->Type < Num ? Fns[Type](Dest, Src)`: ReplaceNode 0x14467d010 and
// ReplacePendingNode 0x14467dd90. Name INFERRED.
using FNetVarAssignFn = void (*)(FNetworkedVariable* Dest, const FNetworkedVariable* Src);
extern NETVARS_API TArray<FNetVarAssignFn> GNetVarAssignFns;

// Node factories (INFERRED names): new node with the default value + allocation stats, returned as the owning pointer.
NETVARS_API FNetVarNodePtr NetVarMakeNumberNode(const FName& InName); // 0x1446432d0
NETVARS_API FNetVarNodePtr NetVarMakeBoolNode(const FName& InName);   // 0x1446434e0
NETVARS_API FNetVarNodePtr NetVarMakeStringNode(const FName& InName); // 0x144643350
NETVARS_API FNetVarNodePtr NetVarMakeArrayNode(const FName& InName);  // 0x144643560 (callers: 0x14465b4f0 x2)
// (mc helper #48) 0x1446b4b10 (ret, &Name, &Value): new FNetworkedBytes (Malloc 0x50, null-checked) with a copy of Value, then the tracker
// 0x1446bc830 (called with the result either way). Callers: the type-6 clone 0x1447052e0 and 2 more.
NETVARS_API FNetVarNodePtr NetVarMakeBytesNode(const FName& InName, const TArray<uint8>& InValue);
// (mc helper #52) 0x14470e080 (ret, &Name): new FNetworkedBytes (Malloc 0x50, null-checked) with a copy of GNetVarDefaultBytes, then the tracker
// 0x1446bc830 (called with the result either way). Callers: the type-6 deserializer 0x144708b70 and 1 more. Name INFERRED.
NETVARS_API FNetVarNodePtr NetVarMakeDefaultBytesNode(const FName& InName);
// (mc helper #52) 0x149C084F0 (data) / 0x149C084F8 (Num): the type-6 default value read by 0x14470e080 (zero-initialised; no writer found).
// Name INFERRED.
extern NETVARS_API TArray<uint8> GNetVarDefaultBytes;

#if !WITH_CASE_PRESERVING_NAME
static_assert(sizeof(FNetworkedVariable) == 0x38, "shipping sizeof 0x38");
static_assert(sizeof(FNetworkedObject) == 0xA0, "shipping sizeof 0xA0");
static_assert(sizeof(FNetVarNodePtr) == 8, "shipping unique pointer is one qword");
static_assert(sizeof(FNetworkedBool) == 0x40, "shipping sizeof 0x40");
static_assert(sizeof(FNetworkedNumber) == 0x48, "shipping sizeof 0x48");
static_assert(sizeof(FNetworkedString) == 0x50, "shipping sizeof 0x50");
static_assert(sizeof(FNetworkedVector3) == 0x50, "shipping sizeof 0x50");
static_assert(sizeof(FNetworkedBytes) == 0x50 && STRUCT_OFFSET(FNetworkedBytes, Value) == 0x38, "shipping sizeof 0x50 (0x1446b4b10)");
static_assert(sizeof(FNetworkedRotation) == 0x50 && STRUCT_OFFSET(FNetworkedRotation, Value) == 0x38, "shipping sizeof 0x50 (0x1447058d0)");
#endif
