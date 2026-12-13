// @reconstructed
// NOTE: done: all 9 UFUNCTIONs, GetConfigValues (0x1452dda20), Initialize (0x14542e2a0) with the live NetVars binding 0x145437BC0 / 0x145437C10 / 0x145428FE0 (leaf subscriptions reconstructed from the call
// NOTE:   shapes; 0x145428FE0 itself was not decompiled, so only existing live leaves are bound).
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
#include "A2NetVarUtils.h"
#include "NetVarStore.h"
#include "A2ConfigSchema.h"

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
		// Deviation: the block is first seeded from Content/NetVars/config.json (the file the server loads into the live tree), so values
		// are right before the NetVars system is ready.
		ApplyConfigJsonValues();
		// 0x14542e2a0: UNetVarsManager (World +0x1D8 via 0x14470dc80, or the override instance); while its netVarSystem (+0x58) does not exist
		// yet, 0x145437BC0 is queued on the manager (+0x38); it binds 0x145437C10 to the system's ready event (+0x48).
		// Deviation: the first standalone world is initialized before it has a game instance (UGameInstance::InitializeStandalone), and
		// UNetVarsManager::Get does not null-check it; that world skips the live binding (the map world binds normally).
		UNetVarsManager* Manager = World->GetGameInstance() != nullptr ? UNetVarsManager::Get(World) : nullptr;
		if (Manager != nullptr)
		{
			if (Manager->netVarSystem == nullptr)
			{
				Manager->OnNetVarSystemCreated.AddUObject(this, &UA2Config::OnNetVarSystemCreated);
			}
			else
			{
				OnNetVarSystemCreated();
			}
		}
	}
}

// File seeding (deviation, see Initialize; the live path is BindLiveConfigNode): groups recurse into the JSON child of the same
// name; leaves take the JSON node's value when its type matches (number -> float, bool, string) and leave the schema default otherwise.
static void CopyConfigJsonValues(uint8* Block, const FA2ConfigSchemaNode* Node, const FNetworkedVariable* JsonNode)
{
	if (JsonNode == nullptr)
	{
		return;
	}
	const FNetworkedVariable* JsonChild = static_cast<const FNetworkedObjectBase*>(JsonNode)->FindChildByName(Node->Name);
	if (JsonChild == nullptr)
	{
		return;
	}
	if (Node->bIsGroup != 0)
	{
		if (JsonChild->Type != GNetVarTypeId_Object)
		{
			return;
		}
		for (const FA2ConfigSchemaNode* Child : static_cast<const FA2ConfigSchemaGroup*>(Node)->Children)
		{
			CopyConfigJsonValues(Block, Child, JsonChild);
		}
		return;
	}
	uint8* Value = Block + Node->Offset + 1;
	if (Node->Type == EA2ConfigValueType::Float && JsonChild->Type == GNetVarTypeId_Number)
	{
		*reinterpret_cast<float*>(Value) = static_cast<const FNetworkedNumber*>(JsonChild)->Value;
	}
	else if (Node->Type == EA2ConfigValueType::Bool && JsonChild->Type == GNetVarTypeId_Bool)
	{
		*reinterpret_cast<bool*>(Value) = static_cast<const FNetworkedBool*>(JsonChild)->Value;
	}
	else if (Node->Type == EA2ConfigValueType::String && JsonChild->Type == GNetVarTypeId_String)
	{
		*reinterpret_cast<FString*>(Value) = static_cast<const FNetworkedString*>(JsonChild)->Value;
	}
}

void UA2Config::ApplyConfigJsonValues()
{
	const FString JsonPath = FPaths::Combine(FPaths::ProjectContentDir(), FString("NetVars"), FString("config.json"));
	bool bSuccess = false;
	FString InfoMessage;
	FNetVarNodePtr Root = NetVarLoadJsonRootObject(JsonPath, bSuccess, InfoMessage, FString("root"));
	if (!bSuccess || !Root.IsValid())
	{
		UE_LOG(LogTemp, Warning, TEXT("UA2Config: could not load %s (%s); keeping schema defaults"), *JsonPath, *InfoMessage);
		return;
	}
	const FNetworkedVariable* ConfigNode = static_cast<FNetworkedObjectBase*>(Root.Get())->FindChildByName(FName("config"));
	if (ConfigNode == nullptr || ConfigNode->Type != GNetVarTypeId_Object)
	{
		return;
	}
	uint8* Block = reinterpret_cast<uint8*>(&ConfigBlock);
	for (const FA2ConfigSchemaNode* Group : GA2ConfigSchema->Children) // qword_149C54D10 +0x30, as 0x145437C10 iterates
	{
		if (Group->bIsGroup != 0)
		{
			CopyConfigJsonValues(Block, Group, ConfigNode);
		}
	}
	UE_LOG(LogTemp, Log, TEXT("UA2Config: applied %s"), *JsonPath);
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
		// delegate instance vtable 0x148471A78, Execute 0x14533d810: Event.ProcessDelegate({*Value != 0})
		List->Add(TDelegate<void(const uint8*)>::CreateLambda([Event](const uint8* Value) { Event.ExecuteIfBound(*Value != 0); }));
	}
}

// native thunk 0x1452de7c0, impl 0x1452dcf20
void UA2Config::BlueprintSubscribeConfigFloat(const UObject* Context, FName VariableName, FFloatUpdateEvent Event)
{
	int32 Offset = 0;
	if (TArray<TDelegate<void(const uint8*)>>* List = FindSubscriberList(Context, FloatValueOffsets, VariableName, Offset))
	{
		// delegate instance vtable 0x148471A10, Execute 0x14533d860: Event.ProcessDelegate({*(float*)Value})
		List->Add(TDelegate<void(const uint8*)>::CreateLambda([Event](const uint8* Value) { Event.ExecuteIfBound(*reinterpret_cast<const float*>(Value)); }));
	}
}

// native thunk 0x1452de8e0, impl 0x1452dd0d0
void UA2Config::BlueprintSubscribeConfigString(const UObject* Context, FName VariableName, FStringUpdateEvent Event)
{
	int32 Offset = 0;
	if (TArray<TDelegate<void(const uint8*)>>* List = FindSubscriberList(Context, StringValueOffsets, VariableName, Offset))
	{
		// delegate instance vtable 0x148471AE0, Execute 0x14533d8b0 -> 0x14533c510: Event.ProcessDelegate({*(FString*)Value})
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

// 0x145437BC0
void UA2Config::OnNetVarSystemCreated()
{
	UNetVarSystem* NetVarSystem = UNetVarsManager::Get(GetWorld())->netVarSystem;
	if (NetVarSystem == nullptr)
	{
		return;
	}
	NetVarSystem->Unknown48.AddUObject(this, &UA2Config::BindLiveConfig); // system +0x48 (broadcast by InitNetVarSystem / SetReady)
	if (NetVarSystem->bIsReady)
	{
		// Deviation: when the system is already ready (no further +0x48 broadcast), bind right away.
		BindLiveConfig();
	}
}

// 0x145437C10
void UA2Config::BindLiveConfig()
{
	UNetVarSystem* NetVarSystem = UNetVarsManager::Get(GetWorld())->netVarSystem; // override instance (byte_14BC68590) or 0x14470dc80
	if (NetVarSystem == nullptr)
	{
		return;
	}
	TOptional<FNetVarRef> Config = NetVarSystem->GetRootRef().FindChild(FName(TEXT("config"))); // 0x1446a01d0
	if (!Config.IsSet())
	{
		return;
	}
	for (const FA2ConfigSchemaNode* Group : GA2ConfigSchema->Children) // qword_149C54D10 +0x30
	{
		BindLiveConfigNode(Group, Config.GetValue()); // 0x145428FE0
	}
}

// 0x145428FE0. Only nodes that already exist in the live tree are bound (no nodes are created on this side).
void UA2Config::BindLiveConfigNode(const FA2ConfigSchemaNode* Node, const FNetVarRef& Parent)
{
	if (Node->bIsGroup != 0)
	{
		TOptional<FNetVarRef> Child = Parent.FindChild(Node->Name);
		if (Child.IsSet())
		{
			for (const FA2ConfigSchemaNode* SubNode : static_cast<const FA2ConfigSchemaGroup*>(Node)->Children)
			{
				BindLiveConfigNode(SubNode, Child.GetValue());
			}
		}
		return;
	}
	TOptional<FNetVarRef> Leaf = Parent.FindLeaf(Node->Name);
	if (!Leaf.IsSet())
	{
		return;
	}
	const FNetVarRef& LeafRef = Leaf.GetValue();
	const int32 Offset = Node->Offset;
	uint8* Value = reinterpret_cast<uint8*>(&ConfigBlock) + Offset + 1;
	const FNetVarId& Id = LeafRef.Id;
	FNetworkedVariable* Current = (Id.Local.PoolSelect == 0 ? Id.StoreData->Records0 : Id.StoreData->Records1).GetData()[Id.Local.Index]->Node;
	UNetVarSystem* NetVarSystem = UNetVarsManager::Get(GetWorld())->netVarSystem;
	auto Notify = [this, Offset, Value]()
	{
		if (TArray<TDelegate<void(const uint8*)>>* List = ConfigBlock.Subscribers.Find(Offset))
		{
			for (const TDelegate<void(const uint8*)>& Subscriber : *List)
			{
				Subscriber.ExecuteIfBound(Value);
			}
		}
	};
	switch (Node->Type)
	{
	case EA2ConfigValueType::Float:
		if (Current != nullptr && Current->Type == GNetVarTypeId_Number)
		{
			*reinterpret_cast<float*>(Value) = static_cast<FNetworkedNumber*>(Current)->Value;
		}
		NetVarSystem->SubscriptionManager->SubscribeValue<FNetworkedNumber, float>(LeafRef, this, GNetVarTypeId_Number,
			[Value, Notify](const float& NewValue) { *reinterpret_cast<float*>(Value) = NewValue; Notify(); });
		break;
	case EA2ConfigValueType::Bool:
		if (Current != nullptr && Current->Type == GNetVarTypeId_Bool)
		{
			*reinterpret_cast<bool*>(Value) = static_cast<FNetworkedBool*>(Current)->Value;
		}
		NetVarSystem->SubscriptionManager->SubscribeValue<FNetworkedBool, bool>(LeafRef, this, GNetVarTypeId_Bool,
			[Value, Notify](const bool& NewValue) { *reinterpret_cast<bool*>(Value) = NewValue; Notify(); });
		break;
	case EA2ConfigValueType::String:
		if (Current != nullptr && Current->Type == GNetVarTypeId_String)
		{
			*reinterpret_cast<FString*>(Value) = static_cast<FNetworkedString*>(Current)->Value;
		}
		NetVarSystem->SubscriptionManager->SubscribeValue<FNetworkedString, FString>(LeafRef, this, GNetVarTypeId_String,
			[Value, Notify](const FString& NewValue) { *reinterpret_cast<FString*>(Value) = NewValue; Notify(); });
		break;
	default:
		break;
	}
}
