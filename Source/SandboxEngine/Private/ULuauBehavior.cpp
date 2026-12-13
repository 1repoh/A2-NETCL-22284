// @reconstructed
// NOTE: done: ctor (incl. the non-reflected block +0x230..+0x42F), IsNetworkReady, BeginPlay/EndPlay (plain Super tail calls in shipping).
// NOTE: (mc helper #12) the 19 game virtuals (vtable slots 190..208) are declared and defined. Fully real: 190, 191, 194, 195, 197, 198, 201,
// NOTE:   204..208, 193 (prefab delegates bound, prefab ref + lookup). Partly real: 192 (Properties node found/created; the per-property
// NOTE:   default write 0x1447244c0 is not), 196 (the read-back 0x1447236f0 is not), 203 (Properties node only): those two helpers go through
// NOTE:   the unreconstructed Luau value serialization. 199 / 200 / 202 are complete as far as the NetVars API reaches (0x1446b1b40 lookup,
// NOTE:   0x14467be90 UnregisterAll, node clone table 0x14957cd10).
// NOTE: Slot roles come from the callers: 0x14472a980 (SandboxEngine.cpp prefab spawn: 190 on every component, then reads ComponentName,
// NOTE:   then 193 and sets LoadedGameMode/ModuleSlot), 0x14472c6f0 ("SandboxMigrations.json": 191 on every ULuauBehavior CDO), 0x144700210
// NOTE:   (project load: 192 per version step, 203 into "TemporaryVariableHolder" for the "missing some default netvars" fixup), 0x1446e2080
// NOTE:   (202 with module data +0x228/+0x230), 0x1446ee2e0 (201 over every prefab's CComponentsIDTable after "objects" is bound), the vcall
// NOTE:   thunks 0x1446c8c40..0x1446c8c7c (195/196 = net var subscription callbacks, 197..200 = prefab native delegates bound by 193), and the
// NOTE:   overrides (206 ImGui panels, 207/208 quest show/hide, 204 Luau declarations).
// NOTE: left: shipping dtor 0x14469bab0 not compared against the implicit one; native helper type at +0x230 (0x1447244c0 / 0x1447236f0).
#include "ULuauBehavior.h"
#include "NetVarStore.h"
#include "GameFramework/Actor.h"
#include "NetVarSubscriptionRegistry.h"
#include "NetworkedVariable.h"
#include "ULuauScriptComponent.h"
#include "UNetVarSystem.h"
#include "UNetVarsManager.h"
#include "UPrefabComponent.h"
#include "U_Interface_NetVarSystem.h"
#include "Engine/World.h"

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(sizeof(USceneComponent) == 0x230, "USceneComponent shipping size 0x230");
static_assert(STRUCT_OFFSET(ULuauBehavior, PropertyOwner) == 0x230, "shipping +0x230");
static_assert(STRUCT_OFFSET(ULuauBehavior, Unknown238) == 0x238, "shipping +0x238");
static_assert(STRUCT_OFFSET(ULuauBehavior, RootRef) == 0x240, "shipping +0x240");
static_assert(STRUCT_OFFSET(ULuauBehavior, RootRef) + STRUCT_OFFSET(FNetVarRef, Holder) == 0x278, "IsNetworkReady 0x1446e2c50 reads +0x278");
static_assert(STRUCT_OFFSET(ULuauBehavior, GameDataRef) == 0x288, "shipping +0x288");
static_assert(STRUCT_OFFSET(ULuauBehavior, ServerDataRef) == 0x2D0, "shipping +0x2D0");
static_assert(STRUCT_OFFSET(ULuauBehavior, GameDataSubscription) == 0x318, "shipping +0x318");
static_assert(STRUCT_OFFSET(ULuauBehavior, ServerDataSubscription) == 0x338, "shipping +0x338");
static_assert(STRUCT_OFFSET(ULuauBehavior, bServerDataBound) == 0x358, "shipping +0x358");
static_assert(STRUCT_OFFSET(ULuauBehavior, Unknown359) == 0x359, "shipping +0x359");
static_assert(STRUCT_OFFSET(ULuauBehavior, ComponentName) == 0x360, "shipping +0x360");
static_assert(STRUCT_OFFSET(ULuauBehavior, DefaultNetVarNames) == 0x370, "shipping +0x370");
static_assert(STRUCT_OFFSET(ULuauBehavior, NetworkedProperties) == 0x3C0, "shipping +0x3C0");
static_assert(STRUCT_OFFSET(ULuauBehavior, Unknown3D0) == 0x3D0, "shipping +0x3D0");
static_assert(STRUCT_OFFSET(ULuauBehavior, Unknown3D8) == 0x3D8, "shipping +0x3D8");
static_assert(STRUCT_OFFSET(ULuauBehavior, Unknown428) == 0x428, "shipping +0x428");
static_assert(STRUCT_OFFSET(ULuauBehavior, LuauComp) == 0x430, "shipping 0x430");
static_assert(STRUCT_OFFSET(ULuauBehavior, ObjectPrefabComponent) == 0x438, "shipping 0x438");
static_assert(STRUCT_OFFSET(ULuauBehavior, LoadedGameMode) == 0x440, "shipping 0x440");
static_assert(STRUCT_OFFSET(ULuauBehavior, ModuleSlot) == 0x448, "shipping 0x448");
static_assert(sizeof(ULuauBehavior) == 0x450, "ULuauBehavior shipping size 0x450");
static_assert(sizeof(FLuauBehaviorMigrations) == 0x58, "slot 191 return, shipping sizeof 0x58");
static_assert(sizeof(FLuauBehaviorTypeDefinitions) == 0x90, "slot 204 return, shipping sizeof 0x90");
#endif

// 0x14472a150 (moved here from the file-local copies in UTextComponent.cpp / UProgressionKioskComponent.cpp, mc #37).
void ULuauBehavior::AddNetworkedProperty(ULuauBehavior* const& PropertyOwnerRef, UClass* Class, const char* PropertyName, const char* NetVarName)
{
	ULuauBehavior* Owner = PropertyOwnerRef;
	const FName Key(NetVarName);
	FProperty* Property = Class->FindPropertyByName(FName(PropertyName));
	Owner->NetworkedProperties.Emplace(Key, Property);
}

// ctor 0x1446c0250: default constructor (FObjectInitializer::Get()). +0x230 = this, the three refs (FNetVarRef() 0x14469a700), the two
// subscription handles' FStrings (FString("")), word +0x358 = 0, and the containers are all member initializers (see the header).
ULuauBehavior::ULuauBehavior()
{
}

// native thunk 0x14469ef10
// impl 0x1446e2c50: cmp qword [this+0x278], 0
bool ULuauBehavior::IsNetworkReady()
{
	return RootRef.Holder != nullptr;
}

// slot 118 (0x1446cc040, shared jump thunk with UPrefabComponent)
void ULuauBehavior::BeginPlay()
{
	Super::BeginPlay();
}

// slot 119 (0x142f74ce0, jump thunk)
void ULuauBehavior::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
}

// slot 190, shared empty body 0x140f9a450. Called on every ULuauBehavior of a spawned prefab right before ComponentName (+0x360) is read
// (0x14472a980); ULuauBlueprintComponent 0x1446f21a0 copies CustomComponentName into ComponentName here.
void ULuauBehavior::LuauSlot190_InitComponentName()
{
}

// slot 191, 0x1446dd8b0: {Version = 1, empty set}. Called on every ULuauBehavior CDO by the migrations pass 0x14472c6f0.
FLuauBehaviorMigrations ULuauBehavior::LuauSlot191_GetMigrations()
{
	return FLuauBehaviorMigrations();
}

// slot 192, 0x1446eb170. Called by the project loader 0x144700210 for every ULuauBehavior of an object's prefab, once per file-version step
// (NewVersion = old version + 1), with the object's net var data node.
bool ULuauBehavior::LuauSlot192_UpgradeObjectData(int32 NewVersion, FNetworkedObject* ObjectData)
{
	if (NewVersion != 8 || NetworkedProperties.Num() == 0)
	{
		return true;
	}
	// PropertiesNode = ObjectData's "Properties" child (0x1446bdcc0: ChildIndices probe, then FindChildByName 0x1446fe400; shipping looks it up
	// twice), created when missing (Malloc 0xA0 + 0x14464b970, NetVarTrackObjectAllocation 0x144648020, added by 0x1446ade50 =
	// Children.Add + ChildIndices.Add).
	const FName PropertiesName(TEXT("Properties"));
	FNetworkedObject* PropertiesNode = nullptr;
	if (const int32* Index = ObjectData->ChildIndices.Find(PropertiesName))
	{
		PropertiesNode = static_cast<FNetworkedObject*>(ObjectData->Children[*Index].Get());
	}
	if (PropertiesNode == nullptr)
	{
		PropertiesNode = new FNetworkedObject(PropertiesName);
		NetVarTrackObjectAllocation(PropertiesNode);
		const int32 NewIndex = ObjectData->Children.Add(FNetVarNodePtr(PropertiesNode));
		ObjectData->ChildIndices.Add(PropertiesName, NewIndex);
	}
	for (const TPair<FName, FProperty*>& Property : NetworkedProperties)
	{
		if (PropertiesNode->ChildIndices.Find(Property.Key) != nullptr && PropertiesNode->FindChildByName(Property.Key) != nullptr)
		{
			continue;
		}
		// NOTE: shipping writes the missing property here with 0x1447244c0 (PropertyOwner, PropertiesNode, Property.Value, Property.Key):
		// a typed default Luau value (by the property's cast flags: string / int / bool / float / array / ULuauBehavior object) is
		// serialized into a FMemoryWriter and stored as a bytes node (type 6, vtable 0x14804BDA0) named Property.Key. That Luau value
		// serialization family (value vtables 0x14804FB70..0x14804FBF0, factory 0x144722660) is not reconstructed, so no child is written.
	}
	return true;
}

// slot 193, 0x1446dff80. Called by the prefab spawn 0x14472a980 on every ULuauBehavior (after 190 and the component tables).
void ULuauBehavior::LuauSlot193_BindPrefab()
{
	// Owner +0x98 read directly; FindComponentByClass is AActor vtable +0x6F0, no Cast (FindComponentByClass<T> is a C-style cast).
	LuauComp = GetOwner()->FindComponentByClass<ULuauScriptComponent>();
	ObjectPrefabComponent = GetOwner()->FindComponentByClass<UPrefabComponent>();
	// AddUObject (0x141fc0530) on the prefab's four native delegates; the member pointers are the vcall thunks 0x1446c8c64 / 0x1446c8c70 /
	// 0x1446c8c7c / 0x1446c8c58, i.e. the virtual slots (overrides included).
	if (ObjectPrefabComponent != nullptr)
	{
		ObjectPrefabComponent->OnPrefabEvent.AddUObject(this, &ULuauBehavior::LuauSlot198_OnPrefabEvent);       // +0x290
		ObjectPrefabComponent->OnBindGameData.AddUObject(this, &ULuauBehavior::LuauSlot199_BindGameData);       // +0x2A8
		ObjectPrefabComponent->OnUnbindNetVars.AddUObject(this, &ULuauBehavior::LuauSlot200_UnbindNetVars);     // +0x2C0
		ObjectPrefabComponent->OnBindServerData.AddUObject(this, &ULuauBehavior::LuauSlot197_BindServerData);   // +0x2D8
	}
	// RootRef = the prefab's RootRef (+0x3A0): inlined FNetVarRef::operator= (release the old registration, copy, RegisterRef 0x144651ef0).
	// ServerDataRef = RootRef.FindChild("serverData") (0x1446b1b40 is the cached child lookup; shipping moves the value without an IsSet check).
	if (ObjectPrefabComponent != nullptr)
	{
		RootRef = FNetVarRef(ObjectPrefabComponent->RootRef);
	}
	if (RootRef.Holder != nullptr)
	{
		if (TOptional<FNetVarRef> ServerData = RootRef.FindChild(FName(TEXT("serverData")), false))
		{
			ServerDataRef = MoveTemp(ServerData.GetValue());
		}
	}
	ServerDataRef.Unknown41 = 1; // +0x311, written unconditionally
}

// slot 194, 0x1446d1160
void ULuauBehavior::LuauSlot194_ReleaseGameData()
{
	if (GameDataRef.Holder != nullptr)
	{
		if (GameDataRef.Holder != nullptr)
		{
			GameDataRef.Holder->ReleaseRef(GameDataRef.ParentId, GameDataRef); // 0x144675a60
		}
		GameDataRef.Holder = nullptr;
	}
}

// slot 195, shared empty body 0x140f9a450. GameDataRef change callback (subscribed by slot 199 through the vcall thunk 0x1446c8c40).
void ULuauBehavior::LuauSlot195_OnGameDataChanged()
{
}

// slot 196, 0x1446f05e0. ServerDataRef change callback (subscribed by slot 197 through the vcall thunk 0x1446c8c4c).
void ULuauBehavior::LuauSlot196_OnServerDataChanged()
{
	if (NetworkedProperties.Num() != 0)
	{
		for (const TPair<FName, FProperty*>& Property : NetworkedProperties)
		{
			// NOTE: shipping runs 0x1447236f0(&PropertyOwner, Property.Value, Property.Key) here: when ServerDataRef has a holder, the
			// "Properties" child (0x1446401d0) and its Property.Key leaf (0x1446b1ee0) are read; the leaf's bytes (type-6 node +0x38) go through
			// a FMemoryReader into a Luau value (factory 0x144722660 by the leading type tag) that is applied to the property (0x144726750).
			// That Luau value serialization is not reconstructed (see slot 192), so the property is not updated.
			(void)Property;
		}
	}
}

// slot 197, 0x1446fa440. Bound to the prefab native delegate +0x2D8 by slot 193.
void ULuauBehavior::LuauSlot197_BindServerData()
{
	// 0x1446b90a0 = FNetVarSubscriptionManager::Subscribe<ULuauBehavior> on ServerDataRef.Holder +0x30, no null checks.
	if (ServerDataRef.Holder == nullptr)
	{
		return; // guard: the prefab node always has "serverData" in shipping
	}
	FNetVarSubscriptionHandle Handle = ServerDataRef.Holder->SubscriptionManager->Subscribe(ServerDataRef, this, &ULuauBehavior::LuauSlot196_OnServerDataChanged);
	LuauSlot196_OnServerDataChanged(); // vcall thunk 0x1446c8c4c
	ServerDataSubscription = MoveTemp(Handle);
	bServerDataBound = true;
}

// slot 198, shared empty body 0x140f9a450. Bound to the prefab native delegate +0x290 by slot 193 (role INFERRED from that only;
// UArenaSignUpComponent 0x1453b3ec0 / UTeamChangeComponent 0x1453b3fa0 override it).
void ULuauBehavior::LuauSlot198_OnPrefabEvent()
{
}

// slot 199, 0x1446cb640. Bound to the prefab native delegate +0x2A8 by slot 193.
void ULuauBehavior::LuauSlot199_BindGameData()
{
	// GameDataRef = RootRef.FindChild("gameData") (0x1446b1b40; shipping moves the value without an IsSet check)
	if (RootRef.Holder != nullptr)
	{
		if (TOptional<FNetVarRef> GameData = RootRef.FindChild(FName(TEXT("gameData")), false))
		{
			GameDataRef = MoveTemp(GameData.GetValue());
		}
	}
	UE_CLOG(GameDataRef.Holder == nullptr, LogTemp, Warning, TEXT("%s (%s): gameData not bound (root %s)"), *ComponentName, *GetNameSafe(GetOwner()), RootRef.Holder ? TEXT("set") : TEXT("unset"));
	GameDataRef.Unknown41 = 1; // +0x2C9
	if (RootRef.Holder != nullptr && GameDataRef.Holder != nullptr) // +0x278
	{
		FNetVarSubscriptionHandle Handle = GameDataRef.Holder->SubscriptionManager->Subscribe(GameDataRef, this, &ULuauBehavior::LuauSlot195_OnGameDataChanged); // 0x1446b90a0
		LuauSlot195_OnGameDataChanged(); // vcall thunk 0x1446c8c40
		GameDataSubscription = MoveTemp(Handle); // 0x1446c3b90
	}
}

// slot 200, 0x1446cd5e0. Bound to the prefab native delegate +0x2C0 by slot 193.
void ULuauBehavior::LuauSlot200_UnbindNetVars()
{
	if (GameDataSubscription.Registry != nullptr)
	{
		if (GameDataRef.Holder != nullptr)
		{
			GameDataRef.Holder->ReleaseRef(GameDataRef.ParentId, GameDataRef); // 0x144675a60
		}
		GameDataRef.Holder = nullptr;
		NetVarReleaseSubscription(GameDataSubscription, this);   // 0x1446572a0
		NetVarReleaseSubscription(ServerDataSubscription, this); // 0x1446572a0
	}
	if (bServerDataBound)
	{
		if (GetWorld() != nullptr) // UObject vtable +0x188, called twice
		{
			UNetVarSystem* NetVarSystem = UNetVarsManager::Get(GetWorld())->netVarSystem; // 0x144664960, +0x58
			if (NetVarSystem != nullptr)
			{
				NetVarSystem->SubscriptionRegistry->UnregisterAll(this); // 0x14467be90 (+0x80)
			}
		}
		bServerDataBound = false;
	}
}

// slot 201, shared empty body 0x140f9a450. Called by 0x1446ee2e0 on every component of every prefab's CComponentsIDTable, after the gamemode's
// "objects" net var was bound (+0x328 = 1 there).
void ULuauBehavior::LuauSlot201_OnGamemodeObjectsBound()
{
}

// slot 202, 0x1446e4b00. Called by 0x1446e2080 with the module data's two net var objects (+0x228 / +0x230). For every "default__X" child of
// Defaults that Properties lacks as "X", a clone named X is added to Properties.
void ULuauBehavior::LuauSlot202_ApplyDefaults(FNetworkedObject* Defaults, FNetworkedObject* Properties)
{
	for (const FNetVarNodePtr& Child : Defaults->Children)
	{
		FString Name = Child->Name.ToString();
		if (Name.Find(*FString("default__")) != INDEX_NONE) // 0x140fc4be0 (strlen inlined: the TCHAR* overload)
		{
			Name.RemoveFromStart(FString("default__")); // 0x140fca980
			const FName PropertyName(Name.Len(), *Name); // 0x141139f60 (Len, Str, FNAME_Add)
			if (Properties->ChildIndices.Find(PropertyName) == nullptr)
			{
				// the per-type clone table 0x14957cd10 (shipping has no null check of the clone)
				FNetVarNodePtr Clone = Child->Type < GNetVarCloneFns.Num() && GNetVarCloneFns[Child->Type] != nullptr ? GNetVarCloneFns[Child->Type](Child.Get()) : FNetVarNodePtr();
				if (Clone.IsValid())
				{
					Clone->bFlag1A = Child->bFlag1A;
					Clone->NameString = Name;
					Clone->Name = PropertyName;
					const int32 Index = Properties->Children.Add(MoveTemp(Clone));
					Properties->ChildIndices.Add(PropertyName, Index);
				}
			}
		}
	}
}

// slot 203, 0x1446e56d0. Called by the project loader 0x144700210 with a "TemporaryVariableHolder" object.
void ULuauBehavior::LuauSlot203_BuildDefaults(FNetworkedObject* Defaults)
{
	FNetworkedObject* PropertiesNode = new FNetworkedObject(FName("Properties")); // Malloc 0xA0 + 0x14464b970, null-checked new
	NetVarTrackObjectAllocation(PropertiesNode); // 0x144648020
	const int32 Index = Defaults->Children.Add(FNetVarNodePtr(PropertiesNode)); // inlined add child (as 0x1446ade50)
	Defaults->ChildIndices.Add(PropertiesNode->Name, Index); // 0x141031ca0
	for (const TPair<FName, FProperty*>& Property : NetworkedProperties)
	{
		// NOTE: shipping writes each property's default here with 0x1447244c0 (see slot 192); not reconstructed, so Properties stays empty.
		(void)Property;
	}
}

// slot 204, 0x14469dfa0: zeroes the 0x90-byte return value.
FLuauBehaviorTypeDefinitions ULuauBehavior::LuauSlot204_GetLuauTypeDefinitions()
{
	return FLuauBehaviorTypeDefinitions();
}

// slot 205, 0x14469df90: returns the empty wide literal. No overrides and no callers found (role unknown).
const TCHAR* ULuauBehavior::LuauSlot205_GetUnknownText()
{
	return TEXT("");
}

// slot 206, shared empty body 0x140f9a450. Overrides draw ImGui debug panels (UBasicButtonComponent 0x1453b5430: "Press", "Text", ...).
void ULuauBehavior::LuauSlot206_DrawImGuiDebug()
{
}

// slot 207, shared empty body 0x140f9a450. Quest overrides (URedCoinTimedQuestComponent 0x145471e00, URockWallQuestComponent 0x145471e70)
// show their quest objects (flag +0x2A1 = 1, unhide).
void ULuauBehavior::LuauSlot207_ShowQuestObjects()
{
}

// slot 208, shared empty body 0x140f9a450. Quest overrides (0x14546ff70 / 0x14546ffe0) hide them again (flag = 0, hide).
void ULuauBehavior::LuauSlot208_HideQuestObjects()
{
}

void ULuauBehavior::SetGameDataBool(FName Field, bool Value)
{
	if (GameDataRef.Holder == nullptr)
	{
		return;
	}
	const TOptional<FNetVarRef> Leaf = GameDataRef.FindLeaf(Field, false); // 0x14463fe20
	if (Leaf.IsSet())
	{
		NetVarSetBool(Leaf.GetValue(), Value); // 0x1446443b0
	}
}

void ULuauBehavior::SetGameDataNumber(FName Field, float Value)
{
	if (GameDataRef.Holder == nullptr)
	{
		return;
	}
	const TOptional<FNetVarRef> Leaf = GameDataRef.FindLeaf(Field, false);
	if (Leaf.IsSet())
	{
		NetVarSetNumber(Leaf.GetValue(), Value); // 0x144643f30
	}
}

void ULuauBehavior::SetGameDataString(FName Field, const FString& Value)
{
	if (GameDataRef.Holder == nullptr)
	{
		return;
	}
	const TOptional<FNetVarRef> Leaf = GameDataRef.FindLeaf(Field, false);
	if (Leaf.IsSet())
	{
		NetVarSetString(Leaf.GetValue(), Value); // 0x144644120
	}
}
