// @reconstructed
// NOTE: done: ctor (incl. the non-reflected block +0x230..+0x42F), IsNetworkReady, BeginPlay/EndPlay (plain Super tail calls in shipping).
// NOTE: (mc helper #12) the 19 game virtuals (vtable slots 190..208) are declared and defined. Fully real: 190, 191, 194, 195, 197, 198, 201,
// NOTE:   204..208. Partly real (TODO(ida) for callees not declared by their owners): 192 (0x1446bdcc0 / 0x1446ade50 / 0x1447244c0), 193
// NOTE:   (prefab native delegates + prefab ref + lookup 0x1446b1b40), 196 (0x1447236f0), 199 (0x1446b1b40), 200 (0x14467be90),
// NOTE:   202 (node clone table 0x14957cd10), 203 (0x1447244c0).
// NOTE: Slot roles come from the callers: 0x14472a980 (SandboxEngine.cpp prefab spawn: 190 on every component, then reads ComponentName,
// NOTE:   then 193 and sets LoadedGameMode/ModuleSlot), 0x14472c6f0 ("SandboxMigrations.json": 191 on every ULuauBehavior CDO), 0x144700210
// NOTE:   (project load: 192 per version step, 203 into "TemporaryVariableHolder" for the "missing some default netvars" fixup), 0x1446e2080
// NOTE:   (202 with module data +0x228/+0x230), 0x1446ee2e0 (201 over every prefab's CComponentsIDTable after "objects" is bound), the vcall
// NOTE:   thunks 0x1446c8c40..0x1446c8c7c (195/196 = net var subscription callbacks, 197..200 = prefab native delegates bound by 193), and the
// NOTE:   overrides (206 ImGui panels, 207/208 quest show/hide, 204 Luau declarations).
// NOTE: left: shipping dtor 0x14469bab0 not compared against the implicit one; native helper type at +0x230 (0x1447244c0 / 0x1447236f0).
#include "ULuauBehavior.h"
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

// 0x1446572a0 (5 callers; an out-of-line NetVars helper that NetVars does not declare yet, reconstructed file-local here):
// the handle is passed by value to the registry (FString_Copy, then Unregister 0x14467c280), then its Registry is cleared.
// TODO(ida 0x1446572a0): move to FNetVarSubscriptionHandle (NetVars owner) and call that instead.
static void ReleaseNetVarSubscription(FNetVarSubscriptionHandle& Handle, UObject* Listener)
{
	Handle.Registry->Unregister(Listener, Handle);
	Handle.Registry = nullptr;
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
	// TODO(ida 0x1446eb170): not expressible yet; 0x1446bdcc0 and 0x1446ade50 are not declared by NetVars, 0x1447244c0 is not reconstructed.
	//   PropertiesNode = 0x1446bdcc0(ObjectData, FName("Properties"));        // find child (ChildIndices probe, then FindChildByName 0x1446fe400)
	//   if (0x1446bdcc0(ObjectData, FName("Properties")) == nullptr)          // looked up a second time
	//   {
	//       FNetVarNodePtr Node(new FNetworkedObject(FName("Properties"))); // Malloc 0xA0 + 0x14464b970, null-checked new
	//       NetVarTrackObjectAllocation(Node.Get());                         // 0x144648020
	//       PropertiesNode = 0x1446ade50(ObjectData, MoveTemp(Node));        // add child (Children.Add + ChildIndices.Add), returns the node
	//   }
	//   for (const TPair<FName, FProperty*>& Property : NetworkedProperties)
	//   {
	//       if (PropertiesNode->ChildIndices.Find(Property.Key) != nullptr && PropertiesNode->FindChildByName(Property.Key) != nullptr) continue;
	//       0x1447244c0(&PropertyOwner, PropertiesNode, Property.Value, Property.Key); // write the property value as a net var node
	//   }
	return true;
}

// slot 193, 0x1446dff80. Called by the prefab spawn 0x14472a980 on every ULuauBehavior (after 190 and the component tables).
void ULuauBehavior::LuauSlot193_BindPrefab()
{
	// Owner +0x98 read directly; FindComponentByClass is AActor vtable +0x6F0, no Cast (FindComponentByClass<T> is a C-style cast).
	LuauComp = GetOwner()->FindComponentByClass<ULuauScriptComponent>();
	ObjectPrefabComponent = GetOwner()->FindComponentByClass<UPrefabComponent>();
	// TODO(ida 0x141fc0530): AddUObject on four native multicast delegates of ObjectPrefabComponent that UPrefabComponent.h does not declare:
	//   +0x290 -> LuauSlot198_OnPrefabEvent, +0x2A8 -> LuauSlot199_BindGameData, +0x2C0 -> LuauSlot200_UnbindNetVars,
	//   +0x2D8 -> LuauSlot197_BindServerData (member pointers = the vcall thunks 0x1446c8c64 / 0x1446c8c70 / 0x1446c8c7c / 0x1446c8c58).
	// TODO(ida 0x1446dff80): RootRef = ObjectPrefabComponent's native FNetVarRef (+0x3A0, not declared): the inlined FNetVarRef::operator=
	//   (release the old registration, copy, RegisterRef 0x144651ef0), skipped when it is the same object.
	// TODO(ida 0x1446b1b40): ServerDataRef = RootRef.<child lookup 0x1446b1b40>(FName "serverData" (global 0x149C09020), false). The result is a
	//   TOptional<FNetVarRef>; shipping moves its value into ServerDataRef without an IsSet check. 0x1446b1b40 is not declared by NetVars.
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
			// TODO(ida 0x1447236f0): 0x1447236f0(&PropertyOwner, Property.Value, Property.Key): reads ServerDataRef's "Properties" child
			//   (FindChild 0x1446401d0, then 0x1446b1ee0 for Property.Key) back into the property. Not reconstructed.
		}
	}
}

// slot 197, 0x1446fa440. Bound to the prefab native delegate +0x2D8 by slot 193.
void ULuauBehavior::LuauSlot197_BindServerData()
{
	// 0x1446b90a0 = FNetVarSubscriptionManager::Subscribe<ULuauBehavior> on ServerDataRef.Holder +0x30, no null checks.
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
	// TODO(ida 0x1446b1b40): GameDataRef = RootRef.<child lookup 0x1446b1b40>(FName "gameData" (global 0x149C09028), false); the TOptional's
	//   value is moved into GameDataRef without an IsSet check (inlined FNetVarRef::operator=). 0x1446b1b40 is not declared by NetVars.
	GameDataRef.Unknown41 = 1; // +0x2C9
	if (RootRef.Holder != nullptr) // +0x278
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
		ReleaseNetVarSubscription(GameDataSubscription, this);   // 0x1446572a0
		ReleaseNetVarSubscription(ServerDataSubscription, this); // 0x1446572a0
	}
	if (bServerDataBound)
	{
		if (GetWorld() != nullptr) // UObject vtable +0x188, called twice
		{
			UNetVarSystem* NetVarSystem = UNetVarsManager::Get(GetWorld())->netVarSystem; // 0x144664960, +0x58
			if (NetVarSystem != nullptr)
			{
				// TODO(ida 0x14467be90): 0x14467be90(NetVarSystem->SubscriptionRegistry, this): releases every subscription this listener holds
				//   (ListenerHandles lookup, Unregister 0x14467c280 per handle). Not declared on FNetVarSubscriptionRegistry.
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
				// TODO(ida 0x1446e4b00): not expressible yet; the per-type clone table 0x14957cd10 is not declared by NetVars:
				//   Clone = Child->Type < (count 0x14957cd18) ? 0x14957cd10[Child->Type](Child) : nullptr;  (no null check after)
				//   Clone->bFlag1A = Child->bFlag1A; Clone->NameString = Name; Clone->Name = FName(Name.Len(), *Name);
				//   const int32 Index = Properties->Children.Add(FNetVarNodePtr(Clone)); Properties->ChildIndices.Add(Clone->Name, Index);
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
		// TODO(ida 0x1447244c0): 0x1447244c0(&PropertyOwner, PropertiesNode, Property.Value, Property.Key): writes the property's current
		//   value as a child node of PropertiesNode. Not reconstructed.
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
