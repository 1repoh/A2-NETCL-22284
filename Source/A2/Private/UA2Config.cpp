// @reconstructed
// NOTE: done: all 9 UFUNCTIONs, GetConfigValues (0x1452dda20), Initialize (0x14542e2a0, partial).
// NOTE: (mc helper #46) done: GetConfigValuePtr 0x1453703d0.
// NOTE: finding: decomp/virtuals is wrong for this class (shows UWorldSubsystem). Real vtable 0x148471608 (ictor 0x1452db490);
// NOTE:   only Initialize (slot 88) is overridden. The ictor calls 0x1452db510(&ConfigBlock, schema) = FA2ConfigValueBlock ctor (A2ConfigSchema.cpp): zeroes the block
// NOTE:   (flag byte + two 0x55F-byte value copies at +1 and +0x560) and writes schema defaults (done).
// NOTE: InitParameterTables (0x1454301d0): config.json load + merge 0x145413260 (MergeJsonIntoConfigSchema) and the name/offset
// NOTE:   tables are done (no null checks, as in shipping).
// NOTE: finding: config values are read as raw memory at ConfigValues + offset + 1 (bool: uint8, float: 4 bytes, string: FString).
// NOTE:   Other classes keep raw pointers into this block (e.g. ABallSimManager ctor). Subscriptions share one map keyed by offset;
// NOTE:   the stored delegate wraps the dynamic BP delegate (instance vtables off_148471A78/off_148471A10/off_148471AE0).
#include "UA2Config.h"
#include "Engine/World.h"
#include "Misc/Paths.h"
#include "NetworkedVariable.h"
#include "NetVarJsonEncoder.h"

TArray<FString> UA2Config::FloatValueNames;
TArray<FString> UA2Config::BoolValueNames;
TArray<FString> UA2Config::StringValueNames;
TMap<FName, int32> UA2Config::FloatValueOffsets;
TMap<FName, int32> UA2Config::BoolValueOffsets;
TMap<FName, int32> UA2Config::StringValueOffsets;

uint8* UA2Config::GetConfigValues(const UObject* Context)
{
	UWorld* World = Context->GetWorld();
	if (World == nullptr)
	{
		return reinterpret_cast<uint8*>(&GA2ConfigDefaultValues); // unk_149C55080
	}
	if (UA2Config* Config = World->GetSubsystem<UA2Config>())
	{
		return reinterpret_cast<uint8*>(&Config->ConfigBlock);
	}
	return reinterpret_cast<uint8*>(&GA2ConfigDefaultValues);
}

// shipping 0x14542e2a0 (from disassembly)
void UA2Config::Initialize(FSubsystemCollectionBase& Collection)
{
	InitParameterTables();
	UWorld* World = GetWorld();
	if (World)
	{
		// TODO(ida 0x14542e2a0): looks up a per-world NetVars instance (World member +0x1D8 via 0x14470dc80, or a static
		// TMap<UWorld*, ...> fallback) and binds this->(0x1454379c0) to its update delegate with AddUObject.
	}
}

// 0x145407760 (float) / 0x1454078a0 (bool) / 0x145407800 (string): depth-first collection of the leaves of one value type.
static void CollectConfigLeaves(const FA2ConfigSchemaGroup* Group, EA2ConfigValueType Type, TArray<FA2ConfigSchemaNode*>& Out)
{
	for (FA2ConfigSchemaNode* Child : Group->Children)
	{
		if (Child->bIsGroup != 0)
		{
			CollectConfigLeaves(static_cast<const FA2ConfigSchemaGroup*>(Child), Type, Out);
		}
		else if (Child->Type == Type)
		{
			Out.Add(Child);
		}
	}
}

// 0x145413260: merges a NetVars JSON object into a schema group. JSON keys missing from the group become new leaves placed
// after the compiled layout (Offset = Cursor; Cursor += Size; Layout() is NOT called, so End stays 0). Existing keys recurse.
static void MergeJsonIntoConfigSchema(int32& Cursor, FA2ConfigSchemaGroup* Group, FNetworkedVariable* JsonNode)
{
	if (JsonNode->Type != GNetVarTypeId_Object) // byte_14957C9E8
	{
		return;
	}
	for (const FNetVarNodePtr& Child : static_cast<FNetworkedObjectBase*>(JsonNode)->Children) // +0x88 / +0x90
	{
		const FName ChildName = Child->Name; // +0x30
		if (Group->ChildMap.Contains(ChildName)) // inlined hash probe of ChildMap (+0x40)
		{
			// Second inlined probe, result used unchecked (no type check: a leaf is treated as a group, as in shipping).
			MergeJsonIntoConfigSchema(Cursor, static_cast<FA2ConfigSchemaGroup*>(Group->ChildMap.FindChecked(ChildName)), Child.Get());
			continue;
		}

		// Three independent type tests in shipping order (not else-if); each re-reads the child's type byte.
		FA2ConfigSchemaNode* Leaf = nullptr; // v14 / v35
		if (Child->Type == GNetVarTypeId_Number) // byte_14957CD61
		{
			Leaf = new FA2ConfigSchemaFloat(Child->Name, static_cast<FNetworkedNumber*>(Child.Get())->Value); // Malloc 48, vt off_148466E50
			Leaf->Type = static_cast<EA2ConfigValueType>(GNetVarTypeId_Number);
		}
		if (Child->Type == GNetVarTypeId_Bool) // byte_14957CD60
		{
			Leaf = new FA2ConfigSchemaBool(Child->Name, static_cast<FNetworkedBool*>(Child.Get())->Value); // Malloc 48, vt off_148466E20
			Leaf->Type = static_cast<EA2ConfigValueType>(GNetVarTypeId_Bool);
		}
		if (Child->Type == GNetVarTypeId_String) // byte_14957CD62
		{
			Leaf = new FA2ConfigSchemaString(Child->Name, FString(static_cast<FNetworkedString*>(Child.Get())->Value)); // Malloc 56, vt off_148466E38
			Leaf->Type = static_cast<EA2ConfigValueType>(GNetVarTypeId_String);
		}
		// Shipping dereferences the leaf unchecked here (a JSON object/other type under an unknown key crashes it).
		Leaf->Offset = Cursor;   // +0x0C
		Cursor += Leaf->Size;    // +0x08
		Group->Children.Add(Leaf);           // +0x30
		Group->ChildMap.Add(ChildName, Leaf); // +0x40, 0x1410a7360
	}
}

// shipping 0x1454301d0
void UA2Config::InitParameterTables()
{
	static bool bInitialized = false; // byte_149C5CB04
	if (bInitialized)
	{
		return;
	}
	// Shipping builds three ANSI FStrings and joins them with FPaths::Combine (0x141101310, 3 views).
	const FString JsonPath = FPaths::Combine(FPaths::ProjectContentDir(), FString("NetVars"), FString("config.json"));
	bool bSuccess;          // v66 (left uninitialised in shipping; the loader always writes it)
	FString InfoMessage;    // v78
	// v77: owning node pointer; shipping's `if (v77) 0x14465c730(v77)` at the end is FNetVarNodeDeleter.
	FNetVarNodePtr Root = NetVarLoadJsonRootObject(JsonPath, bSuccess, InfoMessage, FString("root")); // 0x14466a830
	// No null checks in shipping: a missing/unparsable config.json or a missing "config" key crashes here.
	FNetworkedVariable* ConfigNode = static_cast<FNetworkedObjectBase*>(Root.Get())->FindChildByName(FName("config")); // 0x1446fe400
	int32 Cursor = GA2ConfigSchema->End; // v75 = *(Root + 0x10)
	MergeJsonIntoConfigSchema(Cursor, GA2ConfigSchema, ConfigNode); // 0x145413260

	FloatValueNames.Empty();
	FloatValueOffsets.Empty();
	BoolValueNames.Empty();
	BoolValueOffsets.Empty();
	StringValueNames.Empty();
	StringValueOffsets.Empty();

	struct FTable
	{
		EA2ConfigValueType Type;
		TArray<FString>& Names;
		TMap<FName, int32>& Offsets;
	};
	const FTable Tables[] = {
		{ EA2ConfigValueType::Float, FloatValueNames, FloatValueOffsets },
		{ EA2ConfigValueType::Bool, BoolValueNames, BoolValueOffsets },
		{ EA2ConfigValueType::String, StringValueNames, StringValueOffsets },
	};
	// Shipping unrolls this loop: float, then bool, then string (same body each time).
	for (const FTable& Table : Tables)
	{
		TArray<FA2ConfigSchemaNode*> Leaves;
		for (FA2ConfigSchemaNode* Child : GA2ConfigSchema->Children)
		{
			if (Child->bIsGroup != 0)
			{
				CollectConfigLeaves(static_cast<const FA2ConfigSchemaGroup*>(Child), Table.Type, Leaves);
			}
			else if (Child->Type == Table.Type)
			{
				Leaves.Add(Child);
			}
		}
		for (const FA2ConfigSchemaNode* Leaf : Leaves)
		{
			Table.Names.Add(Leaf->Name.ToString());
			Table.Offsets.Add(Leaf->Name, Leaf->Offset); // 0x141630890
		}
	}
	bInitialized = true;
}

// native thunk 0x1452de1f0
bool UA2Config::BlueprintGetConfigBool(const UObject* Context, FName VariableName)
{
	uint8* Values = GetConfigValues(Context);
	if (const int32* Offset = BoolValueOffsets.Find(VariableName))
	{
		return *(Values + *Offset + 1) != 0;
	}
	return false;
}

// native thunk 0x1452de350
float UA2Config::BlueprintGetConfigFloat(const UObject* Context, FName VariableName)
{
	uint8* Values = GetConfigValues(Context);
	if (const int32* Offset = FloatValueOffsets.Find(VariableName))
	{
		return *reinterpret_cast<const float*>(Values + *Offset + 1);
	}
	return 0.f;
}

// native thunk 0x1452de4b0
FString UA2Config::BlueprintGetConfigString(const UObject* Context, FName VariableName)
{
	uint8* Values = GetConfigValues(Context);
	if (const int32* Offset = StringValueOffsets.Find(VariableName))
	{
		return *reinterpret_cast<const FString*>(Values + *Offset + 1);
	}
	return FString("");
}

static TArray<TDelegate<void(const uint8*)>>* FindSubscriberList(const UObject* Context, const TMap<FName, int32>& Offsets, FName VariableName, int32& OutOffset)
{
	uint8* Values = UA2Config::GetConfigValues(Context);
	const int32* Offset = Offsets.Find(VariableName);
	if (Offset == nullptr)
	{
		return nullptr;
	}
	OutOffset = *Offset;
	// The subscriber map is part of the value block (+0xAC0), so this also works for the static default block.
	return &reinterpret_cast<FA2ConfigValueBlock*>(Values)->Subscribers.FindOrAdd(*Offset);
}

// native thunk 0x1452de6a0, impl 0x1452dcd70
void UA2Config::BlueprintSubscribeConfigBool(const UObject* Context, FName VariableName, FBoolUpdateEvent Event)
{
	int32 Offset = 0;
	if (TArray<TDelegate<void(const uint8*)>>* List = FindSubscriberList(Context, BoolValueOffsets, VariableName, Offset))
	{
		// TODO(ida off_148471A78): exact lambda body of the delegate instance
		List->Add(TDelegate<void(const uint8*)>::CreateLambda([Event](const uint8* Value) { Event.ExecuteIfBound(*Value != 0); }));
	}
}

// native thunk 0x1452de7c0, impl 0x1452dcf20
void UA2Config::BlueprintSubscribeConfigFloat(const UObject* Context, FName VariableName, FFloatUpdateEvent Event)
{
	int32 Offset = 0;
	if (TArray<TDelegate<void(const uint8*)>>* List = FindSubscriberList(Context, FloatValueOffsets, VariableName, Offset))
	{
		// TODO(ida off_148471A10): exact lambda body of the delegate instance
		List->Add(TDelegate<void(const uint8*)>::CreateLambda([Event](const uint8* Value) { Event.ExecuteIfBound(*reinterpret_cast<const float*>(Value)); }));
	}
}

// native thunk 0x1452de8e0, impl 0x1452dd0d0
void UA2Config::BlueprintSubscribeConfigString(const UObject* Context, FName VariableName, FStringUpdateEvent Event)
{
	int32 Offset = 0;
	if (TArray<TDelegate<void(const uint8*)>>* List = FindSubscriberList(Context, StringValueOffsets, VariableName, Offset))
	{
		// TODO(ida off_148471AE0): exact lambda body of the delegate instance
		List->Add(TDelegate<void(const uint8*)>::CreateLambda([Event](const uint8* Value) { Event.ExecuteIfBound(*reinterpret_cast<const FString*>(Value)); }));
	}
}

// native thunk 0x1452deae0
TArray<FString> UA2Config::GetBoolValueParameterNames()
{
	InitParameterTables();
	return BoolValueNames;
}

// native thunk 0x1452decb0
TArray<FString> UA2Config::GetFloatValueParameterNames()
{
	InitParameterTables();
	return FloatValueNames;
}

// native thunk 0x1452df010
TArray<FString> UA2Config::GetStringValueParameterNames()
{
	InitParameterTables();
	return StringValueNames;
}

// 0x1453703d0 (mc helper #46; 14 callers, e.g. APlayerRenderer::BeginPlay 0x145417795). Same lookup as GetConfigValues but out of line and
// returning the value address directly: World (vtable +0x188) -> GetSubsystem<UA2Config> (World +0x838, StaticClass 0x1452d8d00) -> +0x31
// (= ConfigBlock.Values) + Key.Offset, else unk_149C55081 (the default block's Values) + Key.Offset.
uint8* UA2Config::GetConfigValuePtr(const UObject* Context, const FA2ConfigKey& Key)
{
	uint8* Values = GA2ConfigDefaultValues.Values;
	if (UWorld* World = Context->GetWorld())
	{
		if (UA2Config* Config = World->GetSubsystem<UA2Config>())
		{
			Values = Config->ConfigBlock.Values;
		}
	}
	return Values + Key.Offset;
}
