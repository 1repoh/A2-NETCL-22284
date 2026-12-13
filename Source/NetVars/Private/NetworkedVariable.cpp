// @reconstructed
// NOTE: NetVars value nodes (bin0 helper #4, Theo-approved design). Done: base/ObjectBase/object ctors+dtors, FNetVarNodeDeleter, FindChildByName 0x1446fe400, NetVarReleaseNode 0x14465c730,
// NOTE:   value-node ctors (inlined in the Make* exec thunks), type-id / destroy-table / node-count globals.
// NOTE: (bin0 helper #5) Done: the static-init type registration 0x144729320 (8 registrars in shipping order, ids from GNetVarNextTypeId, real destroy entries),
// NOTE:   node factories 0x1446432d0/0x1446434e0/0x144643350, default-value globals. Object dtor 0x14464e580 verified = member dtors.
// NOTE: The allocation-stats bodies (every tracker and the untrack half of every destroy entry) are implemented on the memory-stats tree
// NOTE:   (NetVarMemoryStatsTrack / Untrack). The registrar tables that are not reconstructed are listed with their reason above the registrars.
// NOTE: Finding: 0x1447102d0 is the OBJECT registrar. The 0x10-low decomp (071044_2556_362aaa.c) made D570 look like the TMap; pedis shows D570 = destroy TArray, D580 = TMap.
// NOTE: (bin0 helper #10) Done: every registrar pushes GNetVarPropertyUpdateFns (0x14957CD50) and GNetVarTypeHasChildren (0x149C08480), verified per
// NOTE:   registrar with pedis (Object/Array: 0x14470dd60 + 1; the other six: 0x14470dd00 + 0). Both tables are DEFINED here, ahead of the
// NOTE:   registration object, so the static-init order is safe (moved from NetVarSubscriptionRegistry.cpp / NetVarStore.cpp, Theo-approved).
// NOTE: Finding: the two extra registrars are 0x14470e940 and 0x14470e4f0 (both push HasChildren 1). Caller 0x144724e50 runs them once
// NOTE:   (guard byte 0x149C09FDC); each first calls 0x144729320 if byte 0x149C09FDB is 0, the byte 0x144729320 sets at its end.
// NOTE: (mc helper #48) Done: FNetworkedBytes (type 6, factory 0x1446b4b10) and FNetworkedRotation (type 8, moved from SandboxEngine) with their
// NOTE:   clones 0x1447052e0 / 0x1447058d0 (trackers 0x1446bc830 / 0x1447138d0 are stats stubs like the others); the Type6 and Vector3/Rotation
// NOTE:   value entries (0x1446594b0, 0x144659730); the serialize-with-name table D5F0 and the value table D610 with the name encoder 0x14471ee60,
// NOTE:   the object value writer 0x144660860, NetVarWriteValue 0x144662cc0 and NetVarSerializeNode 0x1446628d0 (send path, NetVarEndpoint.cpp).
// NOTE: (mc helper #52) Receive side: the object/array reader 0x144659560, the deserialize table D5E0 (8 entries 0x144708aa0..0x1447091a0),
// NOTE:   NetVarReadName 0x14471cf60, NetVarMakeDefaultBytesNode 0x14470e080 (+ GNetVarDefaultBytes), value-less Vector3/Rotation ctors.
#include "NetworkedVariable.h"
#include "NetVarStore.h"
#include "NetVarSubscriptionRegistry.h"
#include "Serialization/MemoryWriter.h"
#include "NetVarJsonEncoder.h"
#include "Misc/Base64.h"

TArray<bool> GNetVarTypeHasChildren;                       // 0x149C08480 (extern in NetVarStore.h)
// (bin0 helper #12) Starts as { nullptr }: dynamic initializer 0x140e9e870 (ResizeForCopy 0x1411c9c50 (1, 0), element 0 = 0; .data Num = 1 at
// 0x14957CD58), so the registrars' pushes land at index 1..8 = the type ids and the dispatch indexes by Type (0x14465d1f1, no -1).
TArray<FNetVarPropertyUpdateFn> GNetVarPropertyUpdateFns = { nullptr };  // 0x14957CD50 (extern in NetVarSubscriptionRegistry.h)

// (bin0 helper #13) 0x14957D600: per-type value readers (extern in NetVarStore.h). { nullptr } like the destroy/update tables (.data Num = 1,
// dynamic initializer near 0x140e9e6b7), so index = Type.
TArray<FNetVarReadFn> GNetVarReadFns = { nullptr };

// (mc helper #39) 0x14957CD10: per-type clone functions (extern in NetworkedVariable.h). { nullptr } like the tables above (.data Num = 1).
TArray<FNetVarCloneFn> GNetVarCloneFns = { nullptr };
TArray<FNetVarEqualFn> GNetVarEqualFns = { nullptr };   // 0x14957CD20 (mc helper #56)
TArray<FNetVarAssignFn> GNetVarAssignFns = { nullptr }; // 0x14957CD30 (mc helper #56)

// Bool 0x144709460 -> 0x1446594d0: FArchive bool read (fast path 4 bytes, else Serialize 4 + error 0x141125570 when > 1) into +0x38.
static void NetVarRead_Bool(FNetVarReadContext* Context, FNetworkedVariable* Node)
{
	*Context->Ar << static_cast<FNetworkedBool*>(Node)->Value;
}

// Number 0x144709300 -> 0x144659460: float read (fast path, byte-swap branch 0x1411243a0) into +0x38.
static void NetVarRead_Number(FNetVarReadContext* Context, FNetworkedVariable* Node)
{
	*Context->Ar << static_cast<FNetworkedNumber*>(Node)->Value;
}

// String 0x1447093c0 -> 0x1446594c0: tail call 0x140fbec70 (operator<<(FArchive&, FString&), INFERRED from its use in a Serialize slot) on +0x38.
static void NetVarRead_String(FNetVarReadContext* Context, FNetworkedVariable* Node)
{
	*Context->Ar << static_cast<FNetworkedString*>(Node)->Value;
}

// (mc helper #52) 0x14957D5E0, see NetVarStore.h. Defined ahead of its first user (the object reader below).
TArray<FNetVarDeserializeFn> GNetVarDeserializeFns = { nullptr };

// Object/Array 0x1447094e0 -> 0x144659560 (mc helper #52; decomp scratchpad\mc52\a1.c:674): int32 child count, then per child its type byte,
// the type's deserializer (a bad type sets the archive error and leaves a null child), Children.Add and ChildIndices.Add(Name, index).
// Type6 0x144709360 -> 0x1446594b0 (real since mc helper #48: FNetworkedBytes), Vector3/Rotation 0x144709770 -> 0x144659730.
static void NetVarRead_Object(FNetVarReadContext* Context, FNetworkedVariable* Node)
{
	FNetworkedObjectBase* Object = static_cast<FNetworkedObjectBase*>(Node);
	int32 NumChildren = 0;
	*Context->Ar << NumChildren; // byte-swap path 0x1411243a0
	for (int32 ChildNum = 0; ChildNum < NumChildren; ++ChildNum)
	{
		uint8 Type;
		*Context->Ar << Type; // vslot 46
		FNetVarNodePtr Child;
		if (Type < GNetVarDeserializeFns.Num() && Type != 0) // 0x14957D5E8
		{
			Child = GNetVarDeserializeFns[Type](Context);
		}
		else
		{
			Context->Ar->SetError(); // 0x141125570
		}
		const FName ChildName = Child->Name;                          // +0x30, read unchecked (a null child crashes, as in shipping)
		const int32 ChildIndex = Object->Children.Add(MoveTemp(Child)); // +0x88
		Object->ChildIndices.Add(ChildName, ChildIndex);              // +0x38, Emplace 0x141031ca0
	}
}

// 0x14465b360 (mc helper #52; decomp scratchpad\mc52\f1.c:1)
FNetVarNodePtr NetVarDeserializeNode(FArchive& Ar)
{
	FNetVarReadContext Context; // bUseNameTable = 1 (0x1410204b0 is part of its map init)
	Context.Ar = &Ar;
	Ar << Context.Names; // 0x140fd3c30
	uint8 Type;
	*Context.Ar << Type;
	if (Type < GNetVarDeserializeFns.Num() && Type != 0) // 0x14957D5E8
	{
		return GNetVarDeserializeFns[Type](&Context);
	}
	Context.Ar->SetError(); // 0x141125570
	return FNetVarNodePtr();
}

// 0x14471cf60 (mc helper #52; decomp scratchpad\mc52\e1.c:1)
void NetVarReadName(FNetVarReadContext* Context, FString& Name)
{
	if (Context->bUseNameTable)
	{
		uint16 NameIndex = 0;
		*Context->Ar << NameIndex;
		if (NameIndex < Context->Names.Num())
		{
			Name = FStringView(Context->Names[NameIndex]); // 0x140fc1250 (range assign)
		}
	}
	else
	{
		*Context->Ar << Name; // 0x140fbec70
	}
}
static void NetVarRead_Type6(FNetVarReadContext* Context, FNetworkedVariable* Node)
{
	*Context->Ar << static_cast<FNetworkedBytes*>(Node)->Value; // 0x1446594b0 -> 0x14102e380 (TArray<uint8> operator<<) on +0x38 (mc helper #48)
}
// (mc helper #48) 0x144709770 -> 0x144659730: three separate 8-byte serializations of +0x38 / +0x40 / +0x48 (fast path or vslot 46, byte-swap
// 0x141124400), no UEVer branch, so not FVector's operator<<. Shared by Vector3 and Rotation (same entry in both registrars; FRotator has
// the same three doubles at +0x38).
static void NetVarRead_Vector(FNetVarReadContext* Context, FNetworkedVariable* Node)
{
	FVector& Value = static_cast<FNetworkedVector3*>(Node)->Value;
	*Context->Ar << Value.X;
	*Context->Ar << Value.Y;
	*Context->Ar << Value.Z;
}

// (mc helper #48) 0x14957D5F0 / 0x14957D610 (externs in NetVarStore.h), { nullptr } like the tables above.
TArray<FNetVarReadFn> GNetVarSerializeFns = { nullptr };
TArray<FNetVarReadFn> GNetVarValueFns = { nullptr };

// 0x14471ee60 (mc helper #48, pedis)
void NetVarSerializeName(FNetVarReadContext* Context, FString& Name)
{
	if (!Context->bUseNameTable)
	{
		*Context->Ar << Name; // tail jump 0x140fbec70
		return;
	}
	if (uint16* Found = Context->NameIndices.Find(Name)) // Strihash 0x140fbcf20 + FindId 0x1410023d0
	{
		*Context->Ar << *Found; // by reference
		++Context->NameHits;    // +0x74
	}
	else
	{
		const uint16 NewIndex = (uint16)Context->Names.Add(Name); // 0x140fb51c0 growth, FString copy 0x140fbd730
		Context->NameIndices.Add(Name, NewIndex);                 // 0x14470af20
		uint16 Written = NewIndex;
		*Context->Ar << Written;
	}
}

// 0x144660860 (mc helper #48, pedis)
void NetVarSerializeObjectValue(FNetVarReadContext* Context, FNetworkedVariable* Node)
{
	FNetworkedObjectBase* Object = static_cast<FNetworkedObjectBase*>(Node);
	int32 NumChildren = Object->Children.Num(); // +0x90
	*Context->Ar << NumChildren;
	for (const FNetVarNodePtr& Child : Object->Children) // +0x88
	{
		uint8 Type = Child->Type; // +0x18
		*Context->Ar << Type;
		if (Type < GNetVarSerializeFns.Num()) // 0x14957D5F8
		{
			GNetVarSerializeFns[Type](Context, Child.Get());
		}
	}
}

// 0x144662cc0 (mc helper #48, pedis)
void NetVarWriteValue(FArchive& Ar, FNetworkedVariable* Node)
{
	FNetVarReadContext Context;
	Context.Ar = &Ar;
	uint8 Type = Node->Type;
	Ar << Type;
	if (Type < GNetVarValueFns.Num()) // 0x14957D618
	{
		GNetVarValueFns[Type](&Context, Node);
	}
}

// 0x1446628d0 (mc helper #48; decomp scratchpad\mc48\k1.c:703)
void NetVarSerializeNode(FArchive& Ar, FNetworkedVariable* Node)
{
	if (Ar.IsSaving()) // state byte +0x28 bit 2
	{
		TArray<uint8> Bytes;
		FMemoryWriter Writer(Bytes); // vtable 0x147357EA8, SetIsSaving(true), SetIsPersistent(false)
		FNetVarReadContext Context;
		Context.Ar = &Writer;
		uint8 Type = Node->Type;
		Writer << Type;
		if (Type < GNetVarSerializeFns.Num()) // 0x14957D5F8
		{
			GNetVarSerializeFns[Type](&Context, Node);
		}
		Ar << Context.Names;                       // 0x140fd3c30
		Ar.Serialize(Bytes.GetData(), Bytes.Num()); // vslot 46, no length prefix
	}
	else
	{
		FNetVarReadContext Context;
		Context.Ar = &Ar;
		Ar << Context.Names; // 0x140fd3c30
		uint8 Type = Node->Type;
		Ar << Type;
		if (Type < GNetVarSerializeFns.Num())
		{
			GNetVarSerializeFns[Type](&Context, Node);
		}
	}
}

// (mc helper #48) 0x14957D5F0 entries: the node's name (NameString +0x20) through the context, then the value. Object and Array share 0x14470b280,
// Vector3 and Rotation share 0x14470b330.
static void NetVarSerialize_Object(FNetVarReadContext* Context, FNetworkedVariable* Node) // 0x14470b280
{
	NetVarSerializeName(Context, Node->NameString); // 0x14471ee60
	NetVarSerializeObjectValue(Context, Node);      // 0x144660860
}
static void NetVarSerialize_Bool(FNetVarReadContext* Context, FNetworkedVariable* Node) // 0x14470b250
{
	NetVarSerializeName(Context, Node->NameString);
	NetVarRead_Bool(Context, Node); // 0x1446594d0
}
static void NetVarSerialize_Number(FNetVarReadContext* Context, FNetworkedVariable* Node) // 0x14470b1c0
{
	NetVarSerializeName(Context, Node->NameString);
	NetVarRead_Number(Context, Node); // 0x144659460
}
static void NetVarSerialize_String(FNetVarReadContext* Context, FNetworkedVariable* Node) // 0x14470b220
{
	NetVarSerializeName(Context, Node->NameString);
	NetVarRead_String(Context, Node); // 0x1446594c0
}
static void NetVarSerialize_Type6(FNetVarReadContext* Context, FNetworkedVariable* Node) // 0x14470b1f0
{
	NetVarSerializeName(Context, Node->NameString);
	NetVarRead_Type6(Context, Node); // 0x1446594b0
}
static void NetVarSerialize_Vector(FNetVarReadContext* Context, FNetworkedVariable* Node) // 0x14470b330
{
	NetVarSerializeName(Context, Node->NameString);
	NetVarRead_Vector(Context, Node); // 0x144659730
}

// (mc helper #52) 0x14957D5E0 entries (decomp scratchpad\mc52\c1.c:1414..1755). Each starts the same way (inlined): an empty FString, the name
// read 0x14471cf60, then FName(Len, Chars, FNAME_Add) (0x141139f60, Len = Num - 1 or 0); the temp string is freed at the end.
static FORCEINLINE FName NetVarReadNodeName(FNetVarReadContext* Context, FString& NameString)
{
	NetVarReadName(Context, NameString); // 0x14471cf60
	return FName(NameString.Len(), NameString.GetCharArray().GetData(), FNAME_Add); // 0x141139f60
}
static FNetVarNodePtr NetVarDeserialize_Object(FNetVarReadContext* Context) // 0x144708e10
{
	FString NameString;
	const FName Name = NetVarReadNodeName(Context, NameString);
	FNetworkedObject* Node = new FNetworkedObject(Name); // Malloc 0xA0, ctor 0x14464b970
	NetVarTrackObjectAllocation(Node);                   // 0x144648020 (called with the result either way)
	NetVarRead_Object(Context, Node);                    // 0x144659560
	return FNetVarNodePtr(Node);
}
static FNetVarNodePtr NetVarDeserialize_Bool(FNetVarReadContext* Context) // 0x144708c90
{
	FString NameString;
	const FName Name = NetVarReadNodeName(Context, NameString);
	FNetworkedBool* Node = new FNetworkedBool(Name, GNetVarDefaultBool); // Malloc 0x40, type 2, +0x3C = 0, byte 0x149C08270
	NetVarTrackBoolAllocation(Node);                                     // 0x144647ed0
	NetVarRead_Bool(Context, Node);                                      // 0x1446594d0
	return FNetVarNodePtr(Node);
}
static FNetVarNodePtr NetVarDeserialize_Number(FNetVarReadContext* Context) // 0x144708aa0
{
	FString NameString;
	const FName Name = NetVarReadNodeName(Context, NameString);
	FNetworkedNumber* Node = new FNetworkedNumber(Name, GNetVarDefaultNumber); // Malloc 0x48, type 3, qword +0x3C = 0, dword 0x14957CA00
	NetVarTrackNumberAllocation(Node);                                         // 0x144647db0
	NetVarRead_Number(Context, Node);                                          // 0x144659460
	return FNetVarNodePtr(Node);
}
static FNetVarNodePtr NetVarDeserialize_String(FNetVarReadContext* Context) // 0x144708c00
{
	FString NameString;
	const FName Name = NetVarReadNodeName(Context, NameString);
	FNetVarNodePtr Node = NetVarMakeStringNode(Name); // 0x144643350 (out of line here)
	NetVarRead_String(Context, Node.Get());           // 0x1446594c0
	return Node;
}
static FNetVarNodePtr NetVarDeserialize_Array(FNetVarReadContext* Context) // 0x144708d60
{
	FString NameString;
	const FName Name = NetVarReadNodeName(Context, NameString);
	FNetworkedArray* Node = new FNetworkedArray(Name); // Malloc 0xA0, ctor 0x14464b910
	NetVarTrackArrayAllocation(Node);                  // 0x144647f60
	NetVarRead_Object(Context, Node);                  // 0x144659560
	return FNetVarNodePtr(Node);
}
static FNetVarNodePtr NetVarDeserialize_Type6(FNetVarReadContext* Context) // 0x144708b70
{
	FString NameString;
	const FName Name = NetVarReadNodeName(Context, NameString);
	FNetVarNodePtr Node = NetVarMakeDefaultBytesNode(Name); // 0x14470e080
	NetVarRead_Type6(Context, Node.Get());                  // 0x1446594b0
	return Node;
}
static FNetVarNodePtr NetVarDeserialize_Vector3(FNetVarReadContext* Context) // 0x1447091a0
{
	FString NameString;
	const FName Name = NetVarReadNodeName(Context, NameString);
	FNetworkedVector3* Node = new FNetworkedVector3(Name); // Malloc 0x50, type 7, vtable 0x148020950 (value not initialised)
	NetVarTrackVector3Allocation(Node);                    // 0x1446480e0
	NetVarRead_Vector(Context, Node);                      // 0x144659730
	return FNetVarNodePtr(Node);
}
static FNetVarNodePtr NetVarDeserialize_Rotation(FNetVarReadContext* Context) // 0x1447090d0
{
	FString NameString;
	const FName Name = NetVarReadNodeName(Context, NameString);
	FNetworkedRotation* Node = new FNetworkedRotation(Name); // Malloc 0x50, type 8, vtable 0x14804FB68 (value not initialised)
	NetVarTrackRotationAllocation(Node);                     // 0x1447138d0
	NetVarRead_Vector(Context, Node);                        // 0x144659730 (shared with Vector3)
	return FNetVarNodePtr(Node);
}

uint8 GNetVarTypeId_Object = 1;   // 0x14957C9E8 (.data 1), reassigned by the object registrar 0x1447102d0 at 0x1447106f4
uint8 GNetVarTypeId_Bool = 2;     // 0x14957CD60 (.data 2), registrar 0x14470fa50
uint8 GNetVarTypeId_Number = 3;   // 0x14957CD61 (.data 3), registrar 0x14470ed90
uint8 GNetVarTypeId_String = 4;   // 0x14957CD62 (.data 4), registrar 0x14470f610
uint8 GNetVarTypeId_Array = 5;    // 0x149580F98 (.data 5), registrar 0x14470fe90
uint8 GNetVarTypeId_Type6 = 6;    // 0x149581178 (.data 6), registrar 0x14470f1d0
uint8 GNetVarTypeId_Vector3 = 7;  // 0x14957CCF8 (.data 7), registrar 0x144710b50
uint8 GNetVarTypeId_Rotation = 8; // 0x149580FE0 (.data 8), registrar 0x144710710
uint8 GNetVarNextTypeId = 1;      // 0x14957C9E9 (.data 1)
// (bin0 helper #12) Starts as { nullptr }: dynamic initializer 0x140e9e6f0 (ResizeForCopy 0x1411c9c50 (1, 0), element 0 = 0; .data Num = 1 at
// 0x14957D578). Index 0 is the null entry, so NetVarReleaseNode's [Type] (0x14465c745) hits the right registrar. GNetVarTypeHasChildren has
// no such initializer (.data Num 0 at 0x149C08488), hence its [Type - 1] read in 0x144672d8b.
TArray<void (*)(FNetworkedVariable*)> GNetVarDestroyFns = { nullptr }; // 0x14957D570 (filled by the registrars below)
int32 GNetVarNodeCount = 0; // 0x149C084D8
float GNetVarDefaultNumber = -1020304.0f; // 0x14957CA00
bool GNetVarDefaultBool = false;          // 0x149C08270
FString GNetVarDefaultString = TEXT("");  // 0x149C084E0, dynamic initializer 0x140e9f9a0 (FString from L"" 0x14733bb60)

// 0x14464c150
FNetworkedVariable::FNetworkedVariable(const FName& InName, uint8 InType)
	: Type(InType)
	, Name(InName)
{
	NameString = InName.ToString();
	++GNetVarNodeCount;
}

// 0x144650ba0
FNetworkedVariable::~FNetworkedVariable()
{
	--GNetVarNodeCount;
	// NameString (+0x20) and WeakThis (+0x08) are released by their own destructors, in the order shipping does.
}

// Inlined into 0x14464b970 (FNetworkedObject's ctor); the ObjectBase vtable store is elided there.
FNetworkedObjectBase::FNetworkedObjectBase(const FName& InName, uint8 InType)
	: FNetworkedVariable(InName, InType)
{
}

// 0x14464e580. Evidence for the hierarchy: it stores vtable 0x1480208F8 first, then destroys Children (+0x88, 0x14464d3c0: per element the
// null-checked release, then the storage), the ChildIndices hash (+0x78/+0x80) and sparse array (+0x38, 0x14103b800), then stores the base vtable 0x1480208B0.
// The member destructors do exactly that, so the body is empty.
FNetworkedObjectBase::~FNetworkedObjectBase()
{
}

// 0x140f9a560
void* FNetworkedObjectBase::UnknownSlot1() const
{
	return nullptr;
}

// 0x1446fe400
FNetworkedVariable* FNetworkedObjectBase::FindChildByName(const FName& InName) const
{
	if (const int32* Index = ChildIndices.Find(InName))
	{
		return Children[*Index].Get(); // no bounds check in shipping
	}
	return nullptr;
}

// 0x14464b970
FNetworkedObject::FNetworkedObject(const FName& InName)
	: FNetworkedObjectBase(InName, 1)
{
}

FNetworkedObject::FNetworkedObject(const FName& InName, uint8 InType)
	: FNetworkedObjectBase(InName, InType)
{
}

// inlined in 0x144643560
FNetworkedArray::FNetworkedArray(const FName& InName)
	: FNetworkedObject(InName, 5)
{
}

// UE's ~TUniquePtr / Reset call the deleter unconditionally, even with null (TDefaultDelete relies on `delete` being null-safe).
// Shipping's inlined releases are all null-checked (e.g. 0x14464d3c0, InitParameterTables `if (v77) 0x14465c730(v77)`), while the
// out-of-line 0x14465c730 itself has no null check. So the check lives here and NetVarReleaseNode stays without one.
void FNetVarNodeDeleter::operator()(FNetworkedVariable* Node) const
{
	if (Node)
	{
		NetVarReleaseNode(Node);
	}
}

// ctor inlined in the MakeBool exec thunk 0x14467ed70
FNetworkedBool::FNetworkedBool(const FName& InName, bool InValue)
	: FNetworkedVariable(InName, 2)
	, Value(InValue)
{
}

// ctor inlined in the MakeNumber exec thunk
FNetworkedNumber::FNetworkedNumber(const FName& InName, float InValue)
	: FNetworkedVariable(InName, 3)
	, Value(InValue)
{
	// NOTE: shipping calls isnan(Value) here and discards the result (a compiled-out NaN diagnostic); it has no effect, so nothing is emitted.
}

// ctor inlined in the MakeString exec thunk
FNetworkedString::FNetworkedString(const FName& InName, const FString& InValue)
	: FNetworkedVariable(InName, 4)
	, Value(InValue)
{
}

// ctor inlined in the MakeVector exec thunk
FNetworkedVector3::FNetworkedVector3(const FName& InName, const FVector& InValue)
	: FNetworkedVariable(InName, 7)
	, Value(InValue)
{
}

// (mc helper #48) inlined in the factory 0x1446b4b10: base ctor type 6, vtable 0x14804BDA0, Value copied (+0x48 not written)
FNetworkedBytes::FNetworkedBytes(const FName& InName, const TArray<uint8>& InValue)
	: FNetworkedVariable(InName, 6)
	, Value(InValue)
{
}

// (mc helper #48) inlined in the clone 0x1447058d0 and the prefab ctor 0x144716fe0: base ctor type 8, vtable 0x14804FB68, 24-byte value
FNetworkedRotation::FNetworkedRotation(const FName& InName, const FRotator& InValue)
	: FNetworkedVariable(InName, 8)
	, Value(InValue)
{
}

// (mc helper #52) inlined in the deserializers 0x1447091a0 / 0x1447090d0: base ctor + vtable only (FVector / FRotator default ctors leave the value unset)
FNetworkedVector3::FNetworkedVector3(const FName& InName)
	: FNetworkedVariable(InName, 7)
{
}
FNetworkedRotation::FNetworkedRotation(const FName& InName)
	: FNetworkedVariable(InName, 8)
{
}

TArray<uint8> GNetVarDefaultBytes; // 0x149C084F0 (mc helper #52)

// 0x14470e080 (mc helper #52; decomp scratchpad\mc52\e1.c:48)
FNetVarNodePtr NetVarMakeDefaultBytesNode(const FName& InName)
{
	FNetworkedBytes* Node = new FNetworkedBytes(InName, GNetVarDefaultBytes); // Malloc 0x50 (null-checked), type 6, vtable 0x14804BDA0
	NetVarTrackBytesAllocation(Node);                                         // 0x1446bc830
	return FNetVarNodePtr(Node);
}

// 0x144675a70 (decomp of this pass)
void FNetworkedObjectBase::RemoveChild(const FNetworkedVariable* Child)
{
	int32 RemovedIndex = INDEX_NONE;
	if (const int32* Found = ChildIndices.Find(Child->Name)) // FindId 0x143ebbba0 (node +0x30)
	{
		RemovedIndex = *Found;
		ChildIndices.Remove(Child->Name); // RemoveByIndex 0x141258430
	}
	for (TPair<FName, int32>& Pair : ChildIndices)
	{
		if (Pair.Value > RemovedIndex)
		{
			--Pair.Value;
		}
	}
	Children.RemoveAt(RemovedIndex); // element released through the destroy table (null-checked), memmove, Num--, shrink (0x140fb56b0)
}

// 0x14465c730 (no null check in shipping; the deleter checks)
void NetVarReleaseNode(FNetworkedVariable* Node)
{
	if ((int32)Node->Type < GNetVarDestroyFns.Num())
	{
		GNetVarDestroyFns[Node->Type](Node);
	}
}

// ---------------------------------------------------------------------------------------------------------------------
// Allocation statistics (the memory-stats tree, NetworkedVariable.h)
// ---------------------------------------------------------------------------------------------------------------------

static bool GNetVarMemoryStatsInitialized = false; // 0x149C08500 (set by 0x144678f10 or inline in each tracker)
static bool GNetVarMemoryStatsDisabled = false;    // 0x149C08501 (only read in shipping; no writer)

// 0x149C08350
FNetVarMemoryStatNode& NetVarMemoryStatsRoot()
{
	static FNetVarMemoryStatNode Root;
	return Root;
}

// 0x14957CC60
TSet<const void*>& NetVarMemoryStatsReleased()
{
	static TSet<const void*> Released;
	return Released;
}

// The guard prologue of every tracker: `if (!byte 0x149C08500) byte 0x149C08500 = 1; if (!byte 0x149C08501) { ... }`.
bool NetVarMemoryStatsEnabled()
{
	if (!GNetVarMemoryStatsInitialized)
	{
		GNetVarMemoryStatsInitialized = true; // 0x144678f10
	}
	return !GNetVarMemoryStatsDisabled;
}

// Generic form of the unrolled track walkers (e.g. 0x1446470f0 -> 0x144646ef0 -> 0x144646cb0 for the object node).
void NetVarMemoryStatsTrack(const void* Object, int64 Size, std::initializer_list<FName> Path)
{
	FNetVarMemoryStatNode* Node = &NetVarMemoryStatsRoot();
	for (const FName& Name : Path)
	{
		++Node->InclusiveCount;       // ++*(node + 0x10)
		Node->InclusiveBytes += Size; // *(node + 0x20) += Size
		TSharedPtr<FNetVarMemoryStatNode>* Child = Node->Children.Find(Name);
		if (!Child)
		{
			// Malloc 0x128 (refcounts 1/1, vtable 0x1480243E8, node ctor 0x14464a730), then TMap::Emplace 0x141157d50.
			Child = &Node->Children.Add(Name, MakeShared<FNetVarMemoryStatNode>());
		}
		Node = Child->Get();
	}
	// Leaf (tail of 0x144646cb0): IsInGameThread() result discarded, Released.Remove(Object) 0x1411c8300, InstanceSize = Size,
	// {ExactCount, InclusiveCount} += {1, 1}, {ExactBytes, InclusiveBytes} += {Size, Size}, LiveObjects.Add(Object) 0x14122e610.
	NetVarMemoryStatsReleased().Remove(Object);
	Node->InstanceSize = Size;
	++Node->ExactCount;
	++Node->InclusiveCount;
	Node->ExactBytes += Size;
	Node->InclusiveBytes += Size;
	Node->LiveObjects.Add(Object);
}

// Generic form of the unrolled untrack walkers (e.g. 0x144709d10 -> 0x1447129a0 for the bool node).
void NetVarMemoryStatsUntrack(const void* Object, int64 Size, std::initializer_list<FName> Path)
{
	FNetVarMemoryStatNode* Node = &NetVarMemoryStatsRoot();
	for (const FName& Name : Path)
	{
		--Node->InclusiveCount;       // --*(node + 0x10)
		Node->InclusiveBytes -= Size; // *(node + 0x20) -= Size
		TSharedPtr<FNetVarMemoryStatNode>* Child = Node->Children.Find(Name);
		if (!Child)
		{
			return; // shipping returns as soon as a path name is missing
		}
		Node = Child->Get();
	}
	// Leaf (tail of 0x1447129a0): IsInGameThread() result discarded, Released.Add(Object) 0x141030f60, {ExactCount, InclusiveCount} += {-1, -1},
	// {ExactBytes, InclusiveBytes} += {-Size, -Size}, LiveObjects.Remove(Object) 0x1411c8300.
	NetVarMemoryStatsReleased().Add(Object);
	--Node->ExactCount;
	--Node->InclusiveCount;
	Node->ExactBytes -= Size;
	Node->InclusiveBytes -= Size;
	Node->LiveObjects.Remove(Object);
}

// Shipping type-name strings used by the trackers (each wrapper builds FName(..., FNAME_Add) per call).
static const TCHAR* const NetVarStatName_Variable = TEXT("NetworkedVariable");     // 0x14957CC50 / literal
static const TCHAR* const NetVarStatName_ObjectBase = TEXT("NetworkedObjectBase"); // 0x14957CCD8
static const TCHAR* const NetVarStatName_Object = TEXT("NetworkedObject");         // 0x14957CCE0
static const TCHAR* const NetVarStatName_Array = TEXT("NetworkedArray");           // 0x14957CCE8
static const TCHAR* const NetVarStatName_Vector3 = TEXT("NetworkedVector3");       // 0x14957CCF0
static const TCHAR* const NetVarStatName_Boolean = TEXT("NetworkedBoolean");       // 0x149C08548 (= *0x14957C9F0, initializer 0x140e9e420)
static const TCHAR* const NetVarStatName_Float = TEXT("NetworkedFloat");           // 0x149C08560 (= *0x14957CA08, initializer 0x140e9e3f0)
static const TCHAR* const NetVarStatName_String = TEXT("NetworkedString");         // 0x149C08578 (= *0x14957C9F8, initializer 0x140e9e410)
static const TCHAR* const NetVarStatName_RawData = TEXT("NetworkedRawData");       // 0x149C086B0 (= *0x14957CA10, initializer 0x140e9e400)
static const TCHAR* const NetVarStatName_Rotation = TEXT("NetworkedRotation");     // 0x149580FD8

// 0x144648020 -> 0x1446470f0: {"NetworkedVariable", "NetworkedObjectBase", "NetworkedObject"}, 0xA0 bytes.
void NetVarTrackObjectAllocation(FNetworkedVariable* Node)
{
	if (NetVarMemoryStatsEnabled())
	{
		NetVarMemoryStatsTrack(Node, 0xA0, { FName(NetVarStatName_Variable), FName(NetVarStatName_ObjectBase), FName(NetVarStatName_Object) });
	}
}

// 0x144647db0 -> 0x144644ed0: {"NetworkedVariable", "NetworkedFloat"}, 0x48 bytes.
void NetVarTrackNumberAllocation(FNetworkedVariable* Node)
{
	if (NetVarMemoryStatsEnabled())
	{
		NetVarMemoryStatsTrack(Node, 0x48, { FName(NetVarStatName_Variable), FName(NetVarStatName_Float) });
	}
}

// 0x144647ed0 -> 0x144645750: {"NetworkedVariable", "NetworkedBoolean"}, 0x40 bytes.
void NetVarTrackBoolAllocation(FNetworkedVariable* Node)
{
	if (NetVarMemoryStatsEnabled())
	{
		NetVarMemoryStatsTrack(Node, 0x40, { FName(NetVarStatName_Variable), FName(NetVarStatName_Boolean) });
	}
}

// 0x144647e40 -> 0x144645310: {"NetworkedVariable", "NetworkedString"}, 0x50 bytes.
void NetVarTrackStringAllocation(FNetworkedVariable* Node)
{
	if (NetVarMemoryStatsEnabled())
	{
		NetVarMemoryStatsTrack(Node, 0x50, { FName(NetVarStatName_Variable), FName(NetVarStatName_String) });
	}
}

// 0x144647f60 -> 0x1446470f0: {"NetworkedVariable", "NetworkedObjectBase", "NetworkedArray"}, 0xA0 bytes.
void NetVarTrackArrayAllocation(FNetworkedVariable* Node)
{
	if (NetVarMemoryStatsEnabled())
	{
		NetVarMemoryStatsTrack(Node, 0xA0, { FName(NetVarStatName_Variable), FName(NetVarStatName_ObjectBase), FName(NetVarStatName_Array) });
	}
}

// ---------------------------------------------------------------------------------------------------------------------
// Node factories (out-of-line in shipping; the converter 0x14465b4f0 also inlines the number/bool ones)
// ---------------------------------------------------------------------------------------------------------------------

// 0x1446432d0: Malloc 0x48, base ctor type 3, vtable 0x148021310, qword +0x3C = 0, Value = GNetVarDefaultNumber; then the stats track.
FNetVarNodePtr NetVarMakeNumberNode(const FName& InName)
{
	FNetworkedNumber* Node = new FNetworkedNumber(InName, GNetVarDefaultNumber);
	NetVarTrackNumberAllocation(Node);
	return FNetVarNodePtr(Node);
}

// 0x1446434e0: Malloc 0x40, type 2, vtable 0x148021308, dword +0x3C = 0, Value = GNetVarDefaultBool; then the stats track.
FNetVarNodePtr NetVarMakeBoolNode(const FName& InName)
{
	FNetworkedBool* Node = new FNetworkedBool(InName, GNetVarDefaultBool);
	NetVarTrackBoolAllocation(Node);
	return FNetVarNodePtr(Node);
}

// 0x144643350: Malloc 0x50, type 4, vtable 0x148021318, +0x48 = 0x200, Value = copy of GNetVarDefaultString; then the stats track.
FNetVarNodePtr NetVarMakeStringNode(const FName& InName)
{
	FNetworkedString* Node = new FNetworkedString(InName, GNetVarDefaultString);
	NetVarTrackStringAllocation(Node);
	return FNetVarNodePtr(Node);
}

// 0x144643560 (Malloc 0xA0, null-checked; the tracker is called with the result either way)
FNetVarNodePtr NetVarMakeArrayNode(const FName& InName)
{
	FNetworkedArray* Node = new FNetworkedArray(InName);
	NetVarTrackArrayAllocation(Node); // 0x144647f60
	return FNetVarNodePtr(Node);
}

// 0x1446480e0 (mc helper #39) -> 0x144645310: {"NetworkedVariable", "NetworkedVector3"}, 0x50 bytes.
void NetVarTrackVector3Allocation(FNetworkedVariable* Node)
{
	if (NetVarMemoryStatsEnabled())
	{
		NetVarMemoryStatsTrack(Node, 0x50, { FName(NetVarStatName_Variable), FName(NetVarStatName_Vector3) });
	}
}

// 0x1446bc830 (mc helper #48) -> 0x1446bc100: {"NetworkedVariable", "NetworkedRawData"}, 0x50 bytes.
void NetVarTrackBytesAllocation(FNetworkedVariable* Node)
{
	if (NetVarMemoryStatsEnabled())
	{
		NetVarMemoryStatsTrack(Node, 0x50, { FName(NetVarStatName_Variable), FName(NetVarStatName_RawData) });
	}
}

// 0x1447138d0 (mc helper #48) -> 0x1446bc100: {"NetworkedVariable", "NetworkedRotation"}, 0x50 bytes.
void NetVarTrackRotationAllocation(FNetworkedVariable* Node)
{
	if (NetVarMemoryStatsEnabled())
	{
		NetVarMemoryStatsTrack(Node, 0x50, { FName(NetVarStatName_Variable), FName(NetVarStatName_Rotation) });
	}
}

// 0x1446b4b10 (mc helper #48; decomp scratchpad\mc48\k1.c:1408)
FNetVarNodePtr NetVarMakeBytesNode(const FName& InName, const TArray<uint8>& InValue)
{
	FNetworkedBytes* Node = new FNetworkedBytes(InName, InValue); // Malloc 0x50 (null-checked)
	NetVarTrackBytesAllocation(Node);                             // 0x1446bc830
	return FNetVarNodePtr(Node);
}

// ---------------------------------------------------------------------------------------------------------------------
// (mc helper #39) Clone table entries (0x14957CD10; decomp scratchpad\mc39\j3.c). Each makes a new node with the source's name (the base ctor
// 0x14464c150 resets Flag19 / bFlag1A, so callers copy bFlag1A themselves), copies the value, then calls the type's allocation tracker.
// ---------------------------------------------------------------------------------------------------------------------

// 0x14463cbc0 (Object): children are cloned through the table and appended in order (Children.Add, then ChildIndices.Add 0x141031ca0).
static FNetVarNodePtr NetVarClone_Object(const FNetworkedVariable* Node)
{
	FNetworkedObject* Clone = new FNetworkedObject(Node->Name); // Malloc 0xA0 (null-checked) + the inlined object ctor (type 1)
	NetVarTrackObjectAllocation(Clone);                          // 0x144648020
	for (const FNetVarNodePtr& Child : static_cast<const FNetworkedObjectBase*>(Node)->Children) // +0x88
	{
		FNetVarNodePtr ChildClone = NetVarCloneNode(Child.Get());
		FNetworkedVariable* RawChild = ChildClone.Get();
		const int32 Position = Clone->Children.Add(MoveTemp(ChildClone));
		Clone->ChildIndices.Add(RawChild->Name, Position); // 0x141031ca0
	}
	return FNetVarNodePtr(Clone);
}

// 0x1447053a0 (Bool): Malloc 0x40, value byte +0x38, +0x3C = 0.
static FNetVarNodePtr NetVarClone_Bool(const FNetworkedVariable* Node)
{
	FNetworkedBool* Clone = new FNetworkedBool(Node->Name, static_cast<const FNetworkedBool*>(Node)->Value);
	NetVarTrackBoolAllocation(Clone); // 0x144647ed0
	return FNetVarNodePtr(Clone);
}

// 0x144705260 (Number): Malloc 0x48, value dword +0x38, qword +0x3C = 0 (and the discarded isnan of the ctor).
static FNetVarNodePtr NetVarClone_Number(const FNetworkedVariable* Node)
{
	FNetworkedNumber* Clone = new FNetworkedNumber(Node->Name, static_cast<const FNetworkedNumber*>(Node)->Value);
	NetVarTrackNumberAllocation(Clone); // 0x144647db0
	return FNetVarNodePtr(Clone);
}

// 0x144705320 (String): Malloc 0x50, FString copy +0x38, +0x48 = 0x200.
static FNetVarNodePtr NetVarClone_String(const FNetworkedVariable* Node)
{
	FNetworkedString* Clone = new FNetworkedString(Node->Name, static_cast<const FNetworkedString*>(Node)->Value);
	NetVarTrackStringAllocation(Clone); // 0x144647e40
	return FNetVarNodePtr(Clone);
}

// 0x144705410 (Array): as the object clone, with the out-of-line array ctor 0x14464b910 (type 5) and the array tracker.
static FNetVarNodePtr NetVarClone_Array(const FNetworkedVariable* Node)
{
	FNetworkedArray* Clone = new FNetworkedArray(Node->Name); // Malloc 0xA0 (null-checked) + 0x14464b910
	NetVarTrackArrayAllocation(Clone);                         // 0x144647f60
	for (const FNetVarNodePtr& Child : static_cast<const FNetworkedObjectBase*>(Node)->Children)
	{
		FNetVarNodePtr ChildClone = NetVarCloneNode(Child.Get());
		FNetworkedVariable* RawChild = ChildClone.Get();
		const int32 Position = Clone->Children.Add(MoveTemp(ChildClone));
		Clone->ChildIndices.Add(RawChild->Name, Position); // 0x141031ca0
	}
	return FNetVarNodePtr(Clone);
}

// 0x1447052e0 (Type6, mc helper #48): the factory with the source's name and value (+0x30 / +0x38); the factory's temporary is moved out.
static FNetVarNodePtr NetVarClone_Type6(const FNetworkedVariable* Node)
{
	return NetVarMakeBytesNode(Node->Name, static_cast<const FNetworkedBytes*>(Node)->Value); // 0x1446b4b10
}

// 0x144705960 (Vector3): Malloc 0x50, 24-byte value +0x38.
static FNetVarNodePtr NetVarClone_Vector3(const FNetworkedVariable* Node)
{
	FNetworkedVector3* Clone = new FNetworkedVector3(Node->Name, static_cast<const FNetworkedVector3*>(Node)->Value);
	NetVarTrackVector3Allocation(Clone); // 0x1446480e0
	return FNetVarNodePtr(Clone);
}

// 0x1447058d0 (Rotation, mc helper #48): Malloc 0x50 (null-checked), 24-byte value +0x38, then the tracker (called with the result either way).
static FNetVarNodePtr NetVarClone_Rotation(const FNetworkedVariable* Node)
{
	FNetworkedRotation* Clone = new FNetworkedRotation(Node->Name, static_cast<const FNetworkedRotation*>(Node)->Value);
	NetVarTrackRotationAllocation(Clone); // 0x1447138d0
	return FNetVarNodePtr(Clone);
}

// ---------------------------------------------------------------------------------------------------------------------
// (mc helper #56) Equality (0x14957CD20) and assignment (0x14957CD30) entries (decomp scratchpad\mc56\a1.c:700-898)
// ---------------------------------------------------------------------------------------------------------------------

// 0x144705bb0 (Object and Array): same child count, then per child (in Children order) same type byte, same FName and an equal value.
static bool NetVarEqual_Object(const FNetworkedVariable* A, const FNetworkedVariable* B)
{
	const FNetworkedObjectBase* ObjectA = static_cast<const FNetworkedObjectBase*>(A);
	const FNetworkedObjectBase* ObjectB = static_cast<const FNetworkedObjectBase*>(B);
	if (ObjectA->Children.Num() != ObjectB->Children.Num()) // +0x90
	{
		return false;
	}
	for (int32 Index = 0; Index < ObjectA->Children.Num(); ++Index)
	{
		const FNetworkedVariable* ChildA = ObjectA->Children[Index].Get();
		const FNetworkedVariable* ChildB = ObjectB->Children[Index].Get();
		if (ChildA->Type != ChildB->Type || ChildA->Name != ChildB->Name // byte +0x18, FName +0x30
			|| ChildA->Type >= GNetVarEqualFns.Num() || !GNetVarEqualFns[ChildA->Type](ChildA, ChildB))
		{
			return false;
		}
	}
	return true;
}

// 0x144705ba0
static bool NetVarEqual_Bool(const FNetworkedVariable* A, const FNetworkedVariable* B)
{
	return static_cast<const FNetworkedBool*>(A)->Value == static_cast<const FNetworkedBool*>(B)->Value; // byte +0x38
}

// 0x144705af0
static bool NetVarEqual_Number(const FNetworkedVariable* A, const FNetworkedVariable* B)
{
	return static_cast<const FNetworkedNumber*>(B)->Value == static_cast<const FNetworkedNumber*>(A)->Value; // float +0x38 (ucomiss)
}

// 0x144705b50: the inlined FString == (Num compare, then Stricmp 0x140ff44f0).
static bool NetVarEqual_String(const FNetworkedVariable* A, const FNetworkedVariable* B)
{
	return static_cast<const FNetworkedString*>(A)->Value == static_cast<const FNetworkedString*>(B)->Value;
}

// 0x144705b10: the inlined TArray<uint8> == (Num compare, then memcmp).
static bool NetVarEqual_Type6(const FNetworkedVariable* A, const FNetworkedVariable* B)
{
	return static_cast<const FNetworkedBytes*>(A)->Value == static_cast<const FNetworkedBytes*>(B)->Value;
}

// 0x144705d30 (Vector3; COMDAT-shared with the Rotation entry): three doubles at +0x38/+0x40/+0x48 compared.
static bool NetVarEqual_Vector(const FNetworkedVariable* A, const FNetworkedVariable* B)
{
	return static_cast<const FNetworkedVector3*>(B)->Value == static_cast<const FNetworkedVector3*>(A)->Value;
}

// 0x144705d30 (Rotation; same folded body as NetVarEqual_Vector).
static bool NetVarEqual_Rotation(const FNetworkedVariable* A, const FNetworkedVariable* B)
{
	return static_cast<const FNetworkedRotation*>(B)->Value == static_cast<const FNetworkedRotation*>(A)->Value;
}

// 0x140f9a450 (Object and Array): the shared empty function.
static void NetVarAssign_Object(FNetworkedVariable* Dest, const FNetworkedVariable* Src)
{
}

// 0x144708250
static void NetVarAssign_Bool(FNetworkedVariable* Dest, const FNetworkedVariable* Src)
{
	static_cast<FNetworkedBool*>(Dest)->Value = static_cast<const FNetworkedBool*>(Src)->Value;
}

// 0x144708160 (dword copy)
static void NetVarAssign_Number(FNetworkedVariable* Dest, const FNetworkedVariable* Src)
{
	static_cast<FNetworkedNumber*>(Dest)->Value = static_cast<const FNetworkedNumber*>(Src)->Value;
}

// 0x1447081f0: copy of the source (0x140fbd730), range assign of the copy (0x140fc1250), copy freed (as NetVarSetString).
static void NetVarAssign_String(FNetworkedVariable* Dest, const FNetworkedVariable* Src)
{
	const FString Copy = static_cast<const FNetworkedString*>(Src)->Value;
	static_cast<FNetworkedString*>(Dest)->Value = FStringView(Copy);
}

// 0x144708170: copy of the source array (ResizeForCopy 0x140fcc1a0 + memcpy), moved into the destination (0x141cf1430).
static void NetVarAssign_Type6(FNetworkedVariable* Dest, const FNetworkedVariable* Src)
{
	TArray<uint8> Copy = static_cast<const FNetworkedBytes*>(Src)->Value;
	static_cast<FNetworkedBytes*>(Dest)->Value = MoveTemp(Copy);
}

// 0x1447082e0 (Vector3; COMDAT-shared with the Rotation entry): 24-byte copy of +0x38.
static void NetVarAssign_Vector(FNetworkedVariable* Dest, const FNetworkedVariable* Src)
{
	static_cast<FNetworkedVector3*>(Dest)->Value = static_cast<const FNetworkedVector3*>(Src)->Value;
}

// 0x1447082e0 (Rotation; same folded body).
static void NetVarAssign_Rotation(FNetworkedVariable* Dest, const FNetworkedVariable* Src)
{
	static_cast<FNetworkedRotation*>(Dest)->Value = static_cast<const FNetworkedRotation*>(Src)->Value;
}

// ---------------------------------------------------------------------------------------------------------------------
// Static-init type registration
// ---------------------------------------------------------------------------------------------------------------------
// Each registrar pushes one entry per type into parallel per-type tables (indexed by the type id) and then assigns the id from
// GNetVarNextTypeId. Only the destroy table (0x14957D570, used by NetVarReleaseNode) is reconstructed. Matrix of the other entries
// (pedis, entries are 0x1447xxxxx unless written in full), in push order:
//   table        Object    Bool      Number    String    Array     Type6     Vector3   Rotation
//   0x14957D570  709fa0    709d10    709800    709b60    709ec0    7099b0    70a410    70a260    <- destroy (reconstructed)
//   0x14957D5D0  70b700    70b530    70b360    70b490    70b5d0    70b410    70b960    70b8e0
//   0x14957D580  TMap<FName, decoder> Add: keys = FName globals 0x149C08510 / C08540 / C08558 / C08570 / C08518 / C086A8 / C08528 / C08520,
//                values 7094f0 7093d0 709270 709370 709470 709310 709780 7096f0 (= GNetVarJsonDecoders, NetVarJsonEncoder.h)
//   0x14957D5F0  70b280    70b250    70b1c0    70b220    70b280    70b1f0    70b330    70b330
//   0x14957D5E0  708e10    708c90    708aa0    708c00    708d60    708b70    7091a0    7090d0
//   0x14957D610  70b6f0    709460    709300    7093c0    70b6f0    709360    709770    709770
//   0x14957D600  7094e0    709460    709300    7093c0    7094e0    709360    709770    709770
//   0x14957CD50  70dd60    70dd00    70dd00    70dd00    70dd60    70dd00    70dd00    70dd00
//   FString::Printf(L"NetVars.SubscriptionManager::Internal_PropertyUpdate<%hs> (Calling User Code)" 0x148050840, type name) -> FString array 0x149C08530,
//                and a per-type qword (object: 0x149580F28) = that entry's data pointer (a profiler scope name)
//   0x14957CD20  705bb0    705ba0    705af0    705b50    705bb0    705b10    705d30    705d30
//   0x14957CD30  0x140f9a450 708250  708160    7081f0  0x140f9a450 708170    7082e0    7082e0
//   0x14957CD40  0x14463d340 7053a0  705260    705320    7059f0    7052e0    705960    7058d0
//   0x14957CD10  0x14463cbc0 7053a0  705260    705320    705410    7052e0    705960    7058d0    <- clone (per bin0 #4)
//   0x14957CD00  704770    704650    704290    704510    704770    7043b0    704cc0    704cc0
//   0x14957D620  0x140f9a580 70a5f0  70a5c0    70a5e0  0x140f9a580 70a5d0    70a610    70a600
//   0x14957D630  70a650    70a630    70a630    70a630    70a640    70a630    70a630    70a630
//   byte array 0x149C08480: Add(1)
// Each registrar starts with a call that builds the "NetVars.SystemScopedVariableHandle<%hs>::GetActiveProperty / GetPropertyTypedRecursive /
// operator[] / AddProperty / ZipperMergeWith / GetActiveValue" profiler names for its type (Object 0x144706f30, Bool 0x144706810,
// Number 0x144705d60, String 0x144706480, Array 0x144706ba0, Type6 0x1447060f0, Vector3 0x144707d70, Rotation 0x1447079e0).

// Destroy entries. All have the same shape: stats untrack (lazy init 0x144678f10 behind guard 0x149C08500; skipped while 0x149C08501 is set;
// count--, bytes -= node size, per-type record), then `if (Node) Node->vtable[0](Node, 1)`, i.e. the virtual deleting destructor.

// 0x144709fa0 -> 0x144712ca0: {"NetworkedVariable", "NetworkedObjectBase", "NetworkedObject"}, 0xA0 bytes.
static void NetVarDestroyNode_Object(FNetworkedVariable* Node)
{
	if (NetVarMemoryStatsEnabled())
	{
		NetVarMemoryStatsUntrack(Node, 0xA0, { FName(NetVarStatName_Variable), FName(NetVarStatName_ObjectBase), FName(NetVarStatName_Object) });
	}
	delete Node;
}

// 0x144709d10 -> 0x1447129a0: {"NetworkedVariable", "NetworkedBoolean"}, 0x40 bytes.
static void NetVarDestroyNode_Bool(FNetworkedVariable* Node)
{
	if (NetVarMemoryStatsEnabled())
	{
		NetVarMemoryStatsUntrack(Node, 0x40, { FName(NetVarStatName_Variable), FName(NetVarStatName_Boolean) });
	}
	delete Node;
}

// 0x144709800 -> 0x1447126a0: {"NetworkedVariable", "NetworkedFloat"}, 0x48 bytes.
static void NetVarDestroyNode_Number(FNetworkedVariable* Node)
{
	if (NetVarMemoryStatsEnabled())
	{
		NetVarMemoryStatsUntrack(Node, 0x48, { FName(NetVarStatName_Variable), FName(NetVarStatName_Float) });
	}
	delete Node;
}

// 0x144709b60 -> 0x144712820: {"NetworkedVariable", "NetworkedString"}, 0x50 bytes.
static void NetVarDestroyNode_String(FNetworkedVariable* Node)
{
	if (NetVarMemoryStatsEnabled())
	{
		NetVarMemoryStatsUntrack(Node, 0x50, { FName(NetVarStatName_Variable), FName(NetVarStatName_String) });
	}
	delete Node;
}

// 0x144709ec0 -> 0x144712ca0: {"NetworkedVariable", "NetworkedObjectBase", "NetworkedArray"}, 0xA0 bytes.
static void NetVarDestroyNode_Array(FNetworkedVariable* Node)
{
	if (NetVarMemoryStatsEnabled())
	{
		NetVarMemoryStatsUntrack(Node, 0xA0, { FName(NetVarStatName_Variable), FName(NetVarStatName_ObjectBase), FName(NetVarStatName_Array) });
	}
	delete Node;
}

// 0x1447099b0 -> 0x144712820: {"NetworkedVariable", "NetworkedRawData"}, 0x50 bytes.
static void NetVarDestroyNode_Type6(FNetworkedVariable* Node)
{
	if (NetVarMemoryStatsEnabled())
	{
		NetVarMemoryStatsUntrack(Node, 0x50, { FName(NetVarStatName_Variable), FName(NetVarStatName_RawData) });
	}
	delete Node;
}

// 0x14470a410 -> 0x144712820: {"NetworkedVariable", "NetworkedVector3"}, 0x50 bytes.
static void NetVarDestroyNode_Vector3(FNetworkedVariable* Node)
{
	if (NetVarMemoryStatsEnabled())
	{
		NetVarMemoryStatsUntrack(Node, 0x50, { FName(NetVarStatName_Variable), FName(NetVarStatName_Vector3) });
	}
	delete Node;
}

// 0x14470a260 -> 0x144712820: {"NetworkedVariable", "NetworkedRotation"}, 0x50 bytes.
static void NetVarDestroyNode_Rotation(FNetworkedVariable* Node)
{
	if (NetVarMemoryStatsEnabled())
	{
		NetVarMemoryStatsUntrack(Node, 0x50, { FName(NetVarStatName_Variable), FName(NetVarStatName_Rotation) });
	}
	delete Node;
}

// ---------------------------------------------------------------------------------------------------------------------
// JSON decoder entries (map 0x14957D580, key = the type's name FName (globals 0x149C08510..), pushed by every registrar).
// Each makes the type's default node named Name, then fills it from the context (BaseEncodings.cpp helpers).
// ---------------------------------------------------------------------------------------------------------------------

// 0x1447094f0
static FNetVarNodePtr NetVarJsonDecode_Object(FNetVarJsonContext& Context, FName Name)
{
	FNetworkedObject* Node = new FNetworkedObject(Name); // Malloc 0xA0 + 0x14464b970
	NetVarTrackObjectAllocation(Node);                   // 0x144648020
	NetVarJsonDecodeObject(Context, Node);               // 0x14465a060
	return FNetVarNodePtr(Node);
}

// 0x1447093d0
static FNetVarNodePtr NetVarJsonDecode_Bool(FNetVarJsonContext& Context, FName Name)
{
	FNetVarNodePtr Node = NetVarMakeBoolNode(Name);
	NetVarJsonDecodeBool(Context, static_cast<FNetworkedBool*>(Node.Get())); // 0x144659b90
	return Node;
}

// 0x144709270
static FNetVarNodePtr NetVarJsonDecode_Number(FNetVarJsonContext& Context, FName Name)
{
	FNetVarNodePtr Node = NetVarMakeNumberNode(Name);
	NetVarJsonDecodeNumber(Context, static_cast<FNetworkedNumber*>(Node.Get())); // 0x144659830
	return Node;
}

// 0x144709370
static FNetVarNodePtr NetVarJsonDecode_String(FNetVarJsonContext& Context, FName Name)
{
	FNetVarNodePtr Node = NetVarMakeStringNode(Name); // 0x144643350
	NetVarJsonDecodeString(Context, static_cast<FNetworkedString*>(Node.Get())); // 0x144659ae0
	return Node;
}

// 0x144709470
static FNetVarNodePtr NetVarJsonDecode_Array(FNetVarJsonContext& Context, FName Name)
{
	FNetVarNodePtr Node = NetVarMakeArrayNode(Name); // 0x14464b910
	NetVarJsonDecodeArray(Context, static_cast<FNetworkedArray*>(Node.Get())); // 0x144659c90
	return Node;
}

// 0x144659930 (BaseEncodings.cpp): the value string is Base64; from {"value": ...} when the context has an object.
static void NetVarJsonDecodeRawData(FNetVarJsonContext& Context, FNetworkedBytes* Node)
{
	FString Encoded;
	if (Context.Object.IsSet())
	{
		if (!Context.Object.GetValue()->TryGetStringField(TEXT("value"), Encoded))
		{
			UE_LOG(LogTemp, Warning, TEXT("Failed to find \"value\" property in config"));
		}
	}
	else
	{
		Encoded = Context.Value.GetValue()->AsString(); // 0x1411726c0
	}
	TArray<uint8> Bytes;
	FBase64::Decode(Encoded, Bytes); // 0x143115f80
	Node->Value = MoveTemp(Bytes);
}

// 0x144709310
static FNetVarNodePtr NetVarJsonDecode_Type6(FNetVarJsonContext& Context, FName Name)
{
	FNetVarNodePtr Node = NetVarMakeBytesNode(Name, GNetVarDefaultBytes); // 0x14470e080
	NetVarJsonDecodeRawData(Context, static_cast<FNetworkedBytes*>(Node.Get()));
	return Node;
}

// 0x14465a720 (Vector3) / 0x14465a570 (Rotation): a number fills all three components, an array the three in order; no value -> zero.
static void NetVarJsonDecodeTriple(FNetVarJsonContext& Context, double (&Out)[3])
{
	Out[0] = Out[1] = Out[2] = 0.0;
	if (!Context.Value.IsSet() || !Context.Value.GetValue().IsValid())
	{
		return;
	}
	const TSharedPtr<FJsonValue>& Value = Context.Value.GetValue();
	if (Value->Type == EJson::Number)
	{
		Out[0] = Out[1] = Out[2] = Value->AsNumber();
	}
	else if (Value->Type == EJson::Array)
	{
		const TArray<TSharedPtr<FJsonValue>> Elements = Value->AsArray();
		for (int32 Index = 0; Index < 3 && Index < Elements.Num(); ++Index)
		{
			Out[Index] = Elements[Index]->AsNumber();
		}
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("Unexpected JSON value for a vector property"));
	}
}

// 0x144709780
static FNetVarNodePtr NetVarJsonDecode_Vector3(FNetVarJsonContext& Context, FName Name)
{
	double Values[3];
	NetVarJsonDecodeTriple(Context, Values);
	FNetworkedVector3* Node = new FNetworkedVector3(Name, FVector(Values[0], Values[1], Values[2])); // Malloc 0x50, type 7
	NetVarTrackVector3Allocation(Node);
	return FNetVarNodePtr(Node);
}

// 0x1447096f0
static FNetVarNodePtr NetVarJsonDecode_Rotation(FNetVarJsonContext& Context, FName Name)
{
	double Values[3];
	NetVarJsonDecodeTriple(Context, Values);
	FNetworkedRotation* Node = new FNetworkedRotation(Name, FRotator(Values[0], Values[1], Values[2])); // Malloc 0x50, type 8
	NetVarTrackRotationAllocation(Node); // 0x1447138d0
	return FNetVarNodePtr(Node);
}

// One registrar per type, in shipping push order. Reconstructed: destroy (D570), JSON decoder map (D580), serialize-with-name (D5F0, mc #48),
// deserialize (D5E0, mc #52), value (D610, mc #48), read (D600), property update (CD50), equality (CD20) and assignment (CD30) (mc #56),
// clone (CD10, mc #39) and has-children (0x149C08480, last push before the id).
// NOTE: not pushed here, because nothing in this reconstruction consumes them and their entries wrap code that only those consumers reach:
//   - the leading profiler-name call (0x144706f30 / 0x144706810 / ...) and the profiler FString array 0x149C08530 ("NetVars.SubscriptionManager::
//     Internal_PropertyUpdate<%hs> (Calling User Code)"): trace-scope names only; the reconstructed property updates open no trace scope.
//   (D5D0, the JSON encoders, IS pushed now: GNetVarJsonEncoders, NetVarJsonEncoder.cpp; entries 0x14470b700.. above the registrars.)
//   - CD40 (the "empty copy" clone: object/array entries build an empty node of the same name, value entries = the clone): read only by
//     0x144667d50 / 0x1446681d0 (not reconstructed).
//   - CD00 (child merge entries 0x144704290..): read only by 0x144652570 / 0x1446b3b10 / 0x144704770 / 0x1447055f0 (not reconstructed).
//   - D620 / D630: the ImGui value editors of the NetVars debug inspector (0x14470a5c0 -> 0x144676020: InputFloat "%.3f", ...), read by the
//     inspector's draw code (0x144677440 / 0x14465df60 / 0x14465e0e0 / 0x144676b20); the inspector is not built (UNetVarsManager.cpp) and the
//     NetVars module has no ImGui dependency.
//   The SandboxEngine registrars (ObjectPrefab / ObjectMetaData) follow the same reduced push list, so the tables stay index-aligned.

// JSON encoder table entries (0x14957D5D0), in registrar push order. Typed = {"type": <registrar type name>, "value": ...}.
// 0x14470b700
static void NetVarJsonEncode_Object(FNetVarJsonContext& Out, const FNetworkedVariable* Node, FString Name)
{
	NetVarJsonEncodePlain(Out, Node, MoveTemp(Name), &NetVarJsonVisitObject); // 0x14470bc50
}
// 0x14470b530: typed when the dword +0x3C is set
static void NetVarJsonEncode_Bool(FNetVarJsonContext& Out, const FNetworkedVariable* Node, FString Name)
{
	if (static_cast<const FNetworkedBool*>(Node)->Unknown3C != 0)
	{
		NetVarJsonEncodeTyped(Out, Node, MoveTemp(Name), FName(TEXT("NetworkedBool")), &NetVarJsonVisitBool); // 0x14470c890
	}
	else
	{
		NetVarJsonEncodePlain(Out, Node, MoveTemp(Name), &NetVarJsonVisitBool); // 0x14470bb80
	}
}
// 0x14470b360: typed (with minValue / maxValue) when the floats +0x3C / +0x40 are not both 0
static void NetVarJsonEncode_Number(FNetVarJsonContext& Out, const FNetworkedVariable* Node, FString Name)
{
	float Range[2];
	FMemory::Memcpy(Range, static_cast<const FNetworkedNumber*>(Node)->Unknown3C, 8);
	if (Range[0] == 0.f && Range[1] == 0.f)
	{
		NetVarJsonEncodePlain(Out, Node, MoveTemp(Name), &NetVarJsonVisitNumber); // 0x14470b9e0
	}
	else
	{
		NetVarJsonEncodeTyped(Out, Node, MoveTemp(Name), FName(TEXT("NetworkedNumber")), &NetVarJsonVisitNumber); // 0x14470bf90
	}
}
// 0x14470b490: plain when the dword +0x48 is 0x200 (its construction value)
static void NetVarJsonEncode_String(FNetVarJsonContext& Out, const FNetworkedVariable* Node, FString Name)
{
	if (static_cast<const FNetworkedString*>(Node)->Unknown48 == 0x200)
	{
		NetVarJsonEncodePlain(Out, Node, MoveTemp(Name), &NetVarJsonVisitString); // 0x14470bab0
	}
	else
	{
		NetVarJsonEncodeTyped(Out, Node, MoveTemp(Name), FName(TEXT("NetworkedString")), &NetVarJsonVisitString); // 0x14470c590
	}
}
// 0x14470b5d0 (inlined plain form)
static void NetVarJsonEncode_Array(FNetVarJsonContext& Out, const FNetworkedVariable* Node, FString Name)
{
	NetVarJsonEncodePlain(Out, Node, MoveTemp(Name), &NetVarJsonVisitArray);
}
// 0x14470b410
static void NetVarJsonEncode_Bytes(FNetVarJsonContext& Out, const FNetworkedVariable* Node, FString Name)
{
	NetVarJsonEncodeTyped(Out, Node, MoveTemp(Name), FName(TEXT("NetworkedRawData")), &NetVarJsonVisitBytes); // 0x14470c290
}
// 0x14470b960
static void NetVarJsonEncode_Vector3(FNetVarJsonContext& Out, const FNetworkedVariable* Node, FString Name)
{
	NetVarJsonEncodeTyped(Out, Node, MoveTemp(Name), FName(TEXT("NetworkedVector3")), &NetVarJsonVisitVector3); // 0x14470d490
}
// 0x14470b8e0
static void NetVarJsonEncode_Rotation(FNetVarJsonContext& Out, const FNetworkedVariable* Node, FString Name)
{
	NetVarJsonEncodeTyped(Out, Node, MoveTemp(Name), FName(TEXT("NetworkedRotation")), &NetVarJsonVisitRotation); // 0x14470d190
}

// 0x1447102d0
static void NetVarRegisterType_Object()
{
	GNetVarDestroyFns.Add(&NetVarDestroyNode_Object);
	GNetVarCloneFns.Add(&NetVarClone_Object);  // 0x14957CD10 (mc helper #39)
	GNetVarSerializeFns.Add(&NetVarSerialize_Object); // 0x14957D5F0 (mc helper #48)
	GNetVarDeserializeFns.Add(&NetVarDeserialize_Object); // 0x14957D5E0 (mc helper #52)
	GNetVarValueFns.Add(&NetVarSerializeObjectValue); // 0x14957D610 (mc helper #48)
	GNetVarReadFns.Add(&NetVarRead_Object);                      // 0x1447094e0
	GNetVarPropertyUpdateFns.Add(&NetVarInternalPropertyUpdate_Object); // 0x14470dd60
	GNetVarEqualFns.Add(&NetVarEqual_Object); // 0x14957CD20 0x144705bb0 (mc helper #56)
	GNetVarAssignFns.Add(&NetVarAssign_Object); // 0x14957CD30 0x140f9a450 (mc helper #56)
	GNetVarJsonDecoders.Add(FName(TEXT("NetworkedObject")), &NetVarJsonDecode_Object); // 0x14957D580, key 0x149C08510
	GNetVarJsonEncoders.Add(&NetVarJsonEncode_Object); // 0x14957D5D0
	GNetVarTypeHasChildren.Add(true);                                   // 0x1447106e9
	GNetVarTypeId_Object = GNetVarNextTypeId++;
}

// 0x14470fa50
static void NetVarRegisterType_Bool()
{
	GNetVarDestroyFns.Add(&NetVarDestroyNode_Bool);
	GNetVarCloneFns.Add(&NetVarClone_Bool);  // 0x14957CD10 (mc helper #39)
	GNetVarSerializeFns.Add(&NetVarSerialize_Bool); // 0x14957D5F0 (mc helper #48)
	GNetVarDeserializeFns.Add(&NetVarDeserialize_Bool); // 0x14957D5E0 (mc helper #52)
	GNetVarValueFns.Add(&NetVarRead_Bool); // 0x14957D610 (mc helper #48)
	GNetVarReadFns.Add(&NetVarRead_Bool);                        // 0x144709460
	GNetVarPropertyUpdateFns.Add(&NetVarInternalPropertyUpdate_Value); // 0x14470dd00
	GNetVarEqualFns.Add(&NetVarEqual_Bool); // 0x14957CD20 0x144705ba0 (mc helper #56)
	GNetVarAssignFns.Add(&NetVarAssign_Bool); // 0x14957CD30 0x144708250 (mc helper #56)
	GNetVarJsonDecoders.Add(FName(TEXT("NetworkedBool")), &NetVarJsonDecode_Bool); // key 0x149C08540
	GNetVarJsonEncoders.Add(&NetVarJsonEncode_Bool); // 0x14957D5D0
	GNetVarTypeHasChildren.Add(false);                                 // 0x14470fe69
	GNetVarTypeId_Bool = GNetVarNextTypeId++;
}

// 0x14470ed90
static void NetVarRegisterType_Number()
{
	GNetVarDestroyFns.Add(&NetVarDestroyNode_Number);
	GNetVarCloneFns.Add(&NetVarClone_Number);  // 0x14957CD10 (mc helper #39)
	GNetVarSerializeFns.Add(&NetVarSerialize_Number); // 0x14957D5F0 (mc helper #48)
	GNetVarDeserializeFns.Add(&NetVarDeserialize_Number); // 0x14957D5E0 (mc helper #52)
	GNetVarValueFns.Add(&NetVarRead_Number); // 0x14957D610 (mc helper #48)
	GNetVarReadFns.Add(&NetVarRead_Number);                      // 0x144709300
	GNetVarPropertyUpdateFns.Add(&NetVarInternalPropertyUpdate_Value); // 0x14470dd00
	GNetVarEqualFns.Add(&NetVarEqual_Number); // 0x14957CD20 0x144705af0 (mc helper #56)
	GNetVarAssignFns.Add(&NetVarAssign_Number); // 0x14957CD30 0x144708160 (mc helper #56)
	GNetVarJsonDecoders.Add(FName(TEXT("NetworkedNumber")), &NetVarJsonDecode_Number); // key 0x149C08558
	GNetVarJsonEncoders.Add(&NetVarJsonEncode_Number); // 0x14957D5D0
	GNetVarTypeHasChildren.Add(false);                                 // 0x14470f1a9
	GNetVarTypeId_Number = GNetVarNextTypeId++;
}

// 0x14470f610
static void NetVarRegisterType_String()
{
	GNetVarDestroyFns.Add(&NetVarDestroyNode_String);
	GNetVarCloneFns.Add(&NetVarClone_String);  // 0x14957CD10 (mc helper #39)
	GNetVarSerializeFns.Add(&NetVarSerialize_String); // 0x14957D5F0 (mc helper #48)
	GNetVarDeserializeFns.Add(&NetVarDeserialize_String); // 0x14957D5E0 (mc helper #52)
	GNetVarValueFns.Add(&NetVarRead_String); // 0x14957D610 (mc helper #48)
	GNetVarReadFns.Add(&NetVarRead_String);                      // 0x1447093c0
	GNetVarPropertyUpdateFns.Add(&NetVarInternalPropertyUpdate_Value); // 0x14470dd00
	GNetVarEqualFns.Add(&NetVarEqual_String); // 0x14957CD20 0x144705b50 (mc helper #56)
	GNetVarAssignFns.Add(&NetVarAssign_String); // 0x14957CD30 0x1447081f0 (mc helper #56)
	GNetVarJsonDecoders.Add(FName(TEXT("NetworkedString")), &NetVarJsonDecode_String); // key 0x149C08570
	GNetVarJsonEncoders.Add(&NetVarJsonEncode_String); // 0x14957D5D0
	GNetVarTypeHasChildren.Add(false);                                 // 0x14470fa29
	GNetVarTypeId_String = GNetVarNextTypeId++;
}

// 0x14470fe90
static void NetVarRegisterType_Array()
{
	GNetVarDestroyFns.Add(&NetVarDestroyNode_Array);
	GNetVarCloneFns.Add(&NetVarClone_Array);  // 0x14957CD10 (mc helper #39)
	GNetVarSerializeFns.Add(&NetVarSerialize_Object); // 0x14957D5F0 (mc helper #48)
	GNetVarDeserializeFns.Add(&NetVarDeserialize_Array); // 0x14957D5E0 (mc helper #52)
	GNetVarValueFns.Add(&NetVarSerializeObjectValue); // 0x14957D610 (mc helper #48)
	GNetVarReadFns.Add(&NetVarRead_Object);                      // 0x1447094e0
	GNetVarPropertyUpdateFns.Add(&NetVarInternalPropertyUpdate_Object); // 0x14470dd60
	GNetVarEqualFns.Add(&NetVarEqual_Object); // 0x14957CD20 0x144705bb0 (mc helper #56)
	GNetVarAssignFns.Add(&NetVarAssign_Object); // 0x14957CD30 0x140f9a450 (mc helper #56)
	GNetVarJsonDecoders.Add(FName(TEXT("NetworkedArray")), &NetVarJsonDecode_Array); // key 0x149C08518
	GNetVarJsonEncoders.Add(&NetVarJsonEncode_Array); // 0x14957D5D0
	GNetVarTypeHasChildren.Add(true);                                   // 0x1447102a9
	GNetVarTypeId_Array = GNetVarNextTypeId++;
}

// 0x14470f1d0
static void NetVarRegisterType_Type6()
{
	GNetVarDestroyFns.Add(&NetVarDestroyNode_Type6);
	GNetVarCloneFns.Add(&NetVarClone_Type6);  // 0x14957CD10 (mc helper #39)
	GNetVarSerializeFns.Add(&NetVarSerialize_Type6); // 0x14957D5F0 (mc helper #48)
	GNetVarDeserializeFns.Add(&NetVarDeserialize_Type6); // 0x14957D5E0 (mc helper #52)
	GNetVarValueFns.Add(&NetVarRead_Type6); // 0x14957D610 (mc helper #48)
	GNetVarReadFns.Add(&NetVarRead_Type6);                       // 0x144709360
	GNetVarPropertyUpdateFns.Add(&NetVarInternalPropertyUpdate_Value); // 0x14470dd00
	GNetVarEqualFns.Add(&NetVarEqual_Type6); // 0x14957CD20 0x144705b10 (mc helper #56)
	GNetVarAssignFns.Add(&NetVarAssign_Type6); // 0x14957CD30 0x144708170 (mc helper #56)
	GNetVarJsonDecoders.Add(FName(TEXT("NetworkedRawData")), &NetVarJsonDecode_Type6); // key 0x149C086A8
	GNetVarJsonEncoders.Add(&NetVarJsonEncode_Bytes); // 0x14957D5D0
	GNetVarTypeHasChildren.Add(false);                                 // 0x14470f5e9
	GNetVarTypeId_Type6 = GNetVarNextTypeId++;
}

// 0x144710b50
static void NetVarRegisterType_Vector3()
{
	GNetVarDestroyFns.Add(&NetVarDestroyNode_Vector3);
	GNetVarCloneFns.Add(&NetVarClone_Vector3);  // 0x14957CD10 (mc helper #39)
	GNetVarSerializeFns.Add(&NetVarSerialize_Vector); // 0x14957D5F0 (mc helper #48)
	GNetVarDeserializeFns.Add(&NetVarDeserialize_Vector3); // 0x14957D5E0 (mc helper #52)
	GNetVarValueFns.Add(&NetVarRead_Vector); // 0x14957D610 (mc helper #48)
	GNetVarReadFns.Add(&NetVarRead_Vector);                      // 0x144709770
	GNetVarPropertyUpdateFns.Add(&NetVarInternalPropertyUpdate_Value); // 0x14470dd00
	GNetVarEqualFns.Add(&NetVarEqual_Vector); // 0x14957CD20 0x144705d30 (mc helper #56)
	GNetVarAssignFns.Add(&NetVarAssign_Vector); // 0x14957CD30 0x1447082e0 (mc helper #56)
	GNetVarJsonDecoders.Add(FName(TEXT("NetworkedVector3")), &NetVarJsonDecode_Vector3); // key 0x149C08528
	GNetVarJsonEncoders.Add(&NetVarJsonEncode_Vector3); // 0x14957D5D0
	GNetVarTypeHasChildren.Add(false);                                 // 0x144710f69
	GNetVarTypeId_Vector3 = GNetVarNextTypeId++;
}

// 0x144710710
static void NetVarRegisterType_Rotation()
{
	GNetVarDestroyFns.Add(&NetVarDestroyNode_Rotation);
	GNetVarCloneFns.Add(&NetVarClone_Rotation);  // 0x14957CD10 (mc helper #39)
	GNetVarSerializeFns.Add(&NetVarSerialize_Vector); // 0x14957D5F0 (mc helper #48)
	GNetVarDeserializeFns.Add(&NetVarDeserialize_Rotation); // 0x14957D5E0 (mc helper #52)
	GNetVarValueFns.Add(&NetVarRead_Vector); // 0x14957D610 (mc helper #48)
	GNetVarReadFns.Add(&NetVarRead_Vector);                      // 0x144709770
	GNetVarPropertyUpdateFns.Add(&NetVarInternalPropertyUpdate_Value); // 0x14470dd00
	GNetVarEqualFns.Add(&NetVarEqual_Rotation); // 0x14957CD20 0x144705d30 (mc helper #56)
	GNetVarAssignFns.Add(&NetVarAssign_Rotation); // 0x14957CD30 0x1447082e0 (mc helper #56)
	GNetVarJsonDecoders.Add(FName(TEXT("NetworkedRotation")), &NetVarJsonDecode_Rotation); // key 0x149C08520
	GNetVarJsonEncoders.Add(&NetVarJsonEncode_Rotation); // 0x14957D5D0
	GNetVarTypeHasChildren.Add(false);                                 // 0x144710b29
	GNetVarTypeId_Rotation = GNetVarNextTypeId++;
}

// 0x14470e940 / 0x14470e4f0: two more registrars of the same shape (each pushes HasChildren 1: 0x14470ed67 / 0x14470e917), for the
// SandboxEngine node types "ObjectPrefab" / "ObjectMetaData". They run from USandboxEngine::Initialize 0x144724e50 behind guard byte
// 0x149C09FDC and are reconstructed there (RegisterNetworkedObjectPrefabTypes, SandboxEngine NetworkedObjectPrefab.cpp). Each first calls
// 0x144729320 when GNetVarBaseTypesRegistered (0x149C09FDB) is 0; here the static initializer below always runs first.

FName GNetVarObjectBaseTypeName;          // 0x149C08508 (set at the end of 0x144729320)
bool GNetVarBaseTypesRegistered = false; // 0x149C09FDB (tested by 0x14470e940 / 0x14470e4f0)

// Dynamic initializer 0x144729320 (called from the CRT init table). Shipping order is kept, so the ids come out as 1..8.
// Two more registrars with the same shape (0x14470e940 / 0x14470e4f0) are NOT called from here; their caller is 0x144724e50 (see above).
static struct FNetVarTypeRegistration
{
	FNetVarTypeRegistration()
	{
		// 0x140f9a450 is an empty function (`ret 0`), called first.
		NetVarRegisterType_Object();
		NetVarRegisterType_Bool();
		NetVarRegisterType_Number();
		NetVarRegisterType_String();
		NetVarRegisterType_Array();
		NetVarRegisterType_Type6();
		NetVarRegisterType_Vector3();  // call at 0x144729347
		NetVarRegisterType_Rotation(); // call at 0x14472934c
		// 0x144729351: the FName of *(const TCHAR**)0x14957CCD8 (= "NetworkedObjectBase", FNAME_Add) into 0x149C08508, then the guard byte.
		GNetVarObjectBaseTypeName = FName(TEXT("NetworkedObjectBase"));
		GNetVarBaseTypesRegistered = true; // 0x149C09FDB
	}
} GNetVarTypeRegistration;
