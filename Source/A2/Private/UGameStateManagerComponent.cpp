// NOTE: mc helper #8 + mc helper #38 + mc helper #44. Class NOT marked done yet: TODOs remain (see "Left").
// NOTE: (mc helper #44) blocker (P) resolved: slot 199 and BallHitEvent_Server now build the event name from the prefab node's Idx
// NOTE:   (FNetworkedObjectPrefab, SandboxEngine NetworkedObjectPrefab.h: GetPrefabNode(RootRef.Id)->GetData() 0x1447236c0, data +0x10).
// NOTE: Done: BallHitEvent_Multicast (0x145391030), SkipGameStateTimer (0x1453c1a10), CallBallHitsStartTrigger (inlined in thunk 0x145322890),
// NOTE:   ctor 0x14538b5a0 (default form: ictor 0x1453217a0 -> ULuauBehavior() 0x1446c0250; ComponentName "gameStateManager"), OnRegister (slot 102,
// NOTE:   0x1436a56e0 = Super thunk, ICF-shared), BeginPlay (slot 118, 0x145395300 = jmp ULuauBehavior::BeginPlay 0x1446cc040), EndPlay (slot 119,
// NOTE:   0x14539ee20 = jmp ULuauBehavior::EndPlay 0x142f74ce0), layout asserts (own members relative to the base; absolute shipping offsets when the
// NOTE:   base is 0x450). (mc helper #38) slot 195 0x1453aa9e0, slot 200 0x1453982d0 (UNetEventsManager::RemoveObjectListeners 0x14467c440),
// NOTE:   slot 203 0x1453a7290, UpdateGameState 0x1453cb6d0 (NetVarSetNumber 0x144643f30).
// NOTE: (mc helper #44) slot 199 0x145392520 and BallHitEvent_Server 0x145391040 are real (AddListener<int32> 0x145381ec0 /
// NOTE:   SendEvent<int32> 0x145383720 on <prefab Idx> + suffix).
// NOTE: Left:
// NOTE:   (F) slot 202 0x1453a4460 needs the NetVars find-child helper 0x1446bdcc0 (not declared by NetVars; same blocker as ULuauBehavior slot 192),
// NOTE:       so it is not overridden yet (the base 0x1446e4b00 runs instead).
// NOTE:   (C) Luau binding layer (lua_State at ULuauVM +0x458; 0x144627770/0x145386da0/...): BindLuauClasses 0x145396550.
// NOTE: Findings: CurrentState's shipping default is -1 (ctor), not 0. +0x4C8 is a non-reflected qword zeroed by the ctor (use unknown).
// NOTE:   0x145322030 = FDelegateGameStateChanged wrapper (byte currentState, byte StateNames); 0x143457ed0 = int-param dynamic multicast
// NOTE:   wrapper (ICF-shared); 0x14134dc20 = ProcessMulticastDelegate.
#include "UGameStateManagerComponent.h"
#include "NetVarRef.h"
#include "NetVarStore.h"
#include "NetworkedVariable.h"
#include "NetworkedObjectPrefab.h"
#include "UNetEventsManager.h"
#include "Engine/World.h"

// The node behind a FindLeaf result, read straight through its id as shipping does (PoolSelect 0 -> Records0 +0x1B0, else Records1 +0x198;
// record +0x08 = node), without an IsSet check.
static FORCEINLINE FNetworkedVariable* GameStateLeafNode(const TOptional<FNetVarRef>& Ref)
{
	const FNetVarId& Id = Ref.GetValue().Id;
	return (Id.Local.PoolSelect == 0 ? Id.StoreData->Records0 : Id.StoreData->Records1).GetData()[Id.Local.Index]->Node;
}

// Own members laid out after ULuauBehavior + the ILuauPlugin vptr (shipping: ULuauBehavior 0x450, vptr +0x450, SkipGameState +0x458).
// ULuauBehavior's model is not shipping-sized yet, so the own layout is asserted relative to the base, and the absolute shipping offsets
// are asserted whenever the base has its shipping size.
#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
#define A2_GSM_REL(Member, Shipping) static_assert(STRUCT_OFFSET(UGameStateManagerComponent, Member) - sizeof(ULuauBehavior) == (Shipping) - 0x450, \
	"UGameStateManagerComponent::" #Member " shipping +" #Shipping " (relative to ULuauBehavior 0x450)"); \
	static_assert(sizeof(ULuauBehavior) != 0x450 || STRUCT_OFFSET(UGameStateManagerComponent, Member) == (Shipping), \
	"UGameStateManagerComponent::" #Member " shipping +" #Shipping);
A2_GSM_REL(SkipGameState, 0x458)
A2_GSM_REL(ForceBallHitStartTrigger, 0x468)
A2_GSM_REL(OnGameStateChanged, 0x478)
A2_GSM_REL(GetArenaWalls, 0x488)
A2_GSM_REL(BallHitEvent, 0x498)
A2_GSM_REL(GetScoreboards, 0x4A8)
A2_GSM_REL(bClientGotScoreboards, 0x4B8)
A2_GSM_REL(CurrentState, 0x4BC)
A2_GSM_REL(GameStateManager, 0x4C0)
A2_GSM_REL(Unknown4C8, 0x4C8)
#undef A2_GSM_REL
static_assert(sizeof(UGameStateManagerComponent) - sizeof(ULuauBehavior) == 0x4D0 - 0x450, "UGameStateManagerComponent shipping size 0x4D0");
static_assert(sizeof(ULuauBehavior) != 0x450 || sizeof(UGameStateManagerComponent) == 0x4D0, "UGameStateManagerComponent shipping size 0x4D0");
#endif

// 0x14538b5a0 (ictor 0x1453217a0 passes only the object: default-ctor form; Super is ULuauBehavior() 0x1446c0250)
UGameStateManagerComponent::UGameStateManagerComponent()
{
	// Member init in shipping: delegates +0x458..+0x4B0 and bClientGotScoreboards / GameStateManager / +0x4C8 zeroed, CurrentState = -1.
	CurrentState = -1; // the UPROPERTY's in-class initializer (0) is generated; shipping's member init stores -1
	ComponentName = FString("gameStateManager"); // +0x360: ANSI ctor 0x140fbd9e0 (string 0x148556758), move-assigned (old buffer freed 0x1410153a0)
}

// slot 102, 0x1436a56e0 (jmp USceneComponent::OnRegister 0x1437e6b70; ICF-shared with e.g. UCameraComponent / UGameTimeComponent)
void UGameStateManagerComponent::OnRegister()
{
	Super::OnRegister();
}

// slot 118, 0x145395300 (jmp ULuauBehavior::BeginPlay 0x1446cc040; ICF-shared)
void UGameStateManagerComponent::BeginPlay()
{
	Super::BeginPlay();
}

// slot 119, 0x14539ee20 (jmp ULuauBehavior::EndPlay 0x142f74ce0; ICF-shared)
void UGameStateManagerComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
}

// slot 195, 0x1453aa9e0 (base: empty). The leaf is read without an IsSet check (cvttss2si on the number node's +0x38).
void UGameStateManagerComponent::LuauSlot195_OnGameDataChanged()
{
	TOptional<FNetVarRef> StateRef = GameDataRef.FindLeaf(FName("currentState"), false); // 0x14463fe20
	const int32 NewState = (int32)static_cast<FNetworkedNumber*>(GameStateLeafNode(StateRef))->Value;
	StateRef.Reset(); // 0x144675a60 if set
	if (!bClientGotScoreboards)
	{
		GetScoreboards.Broadcast(); // 0x143232340
	}
	if (NewState != CurrentState)
	{
		CurrentState = NewState;
		OnGameStateChanged.Broadcast((uint8)NewState, (EStateNames)0); // 0x145322030
	}
}

// slot 199, 0x145392520
void UGameStateManagerComponent::LuauSlot199_BindGameData()
{
	Super::LuauSlot199_BindGameData(); // 0x1446cb640
	GetArenaWalls.Broadcast();          // 0x143232340
	UNetEventsManager* NetEventsManager = GetWorld()->GetSubsystem<UNetEventsManager>(); // 0x1446b2e20
	const FString EventSuffix = FString("_GameStateManager_BallHitEvent_Server");
	// <prefab Idx> (GetData 0x1447236c0, data +0x10) + suffix (operator+ 0x140fc2c10), passed by value to AddListener<int32> 0x145381ec0.
	NetEventsManager->AddListener<int32>(this, &UGameStateManagerComponent::BallHitEvent_Multicast, GetPrefabNode(RootRef.Id)->GetData()->Idx + EventSuffix);
}

// slot 200, 0x1453982d0. The manager is fetched first; the listeners are removed unless the world is a client (no world counts as not a client).
void UGameStateManagerComponent::LuauSlot200_UnbindNetVars()
{
	Super::LuauSlot200_UnbindNetVars(); // 0x1446cd5e0
	UNetEventsManager* NetEventsManager = GetWorld()->GetSubsystem<UNetEventsManager>();
	UWorld* World = GetWorld();
	if (World == nullptr || World->GetNetMode() != NM_Client) // UWorld::InternalGetNetMode 0x144040990, cmp 3
	{
		NetEventsManager->RemoveObjectListeners(this); // 0x14467c440 (tail call)
	}
}

// TODO(ida 0x1446bdcc0): slot 202 0x1453a4460 (parent 0x1446e4b00; no Super call) is not overridden yet: blocker (F) in the NOTE. Args (Defaults, Props):
//     Default = (FNetworkedNumber*)0x1446bdcc0(Defaults, FName("default__currentState"));
//     Node = new FNetworkedNumber(FName("currentState"), Default->Value) (Malloc 0x48 0x145361530, ctor 0x14464c150 type 3), NetVarTrackNumberAllocation;
//     Index = Props->Children.Add(Node); Props->ChildIndices.Add(Node->Name, Index) (0x141031ca0).

// slot 203, 0x1453a7290 (no Super call).
void UGameStateManagerComponent::LuauSlot203_BuildDefaults(FNetworkedObject* Defaults)
{
	// Malloc 0x48: 0x14464c150 type 3, vtable 0x148021310, +0x38 = 0.0f, +0x3C = 0.
	FNetworkedNumber* Node = new FNetworkedNumber(FName("default__currentState"), 0.0f);
	NetVarTrackNumberAllocation(Node); // 0x144647db0
	const int32 Index = Defaults->Children.Add(FNetVarNodePtr(Node)); // +0x88
	Defaults->ChildIndices.Add(Node->Name, Index);                    // +0x38, 0x141031ca0
}

// native thunk 0x145322560, impl 0x145391030
void UGameStateManagerComponent::BallHitEvent_Multicast(int32 I)
{
	BallHitEvent.Broadcast(I); // 0x143457ed0
}

// native thunk 0x1453225f0, impl 0x145391040
void UGameStateManagerComponent::BallHitEvent_Server(int32 I)
{
	UNetEventsManager* NetEventsManager = GetWorld()->GetSubsystem<UNetEventsManager>();
	const FString EventSuffix = FString("_GameStateManager_BallHitEvent_Server"); // FString_Ansi
	// <prefab Idx> (GetData 0x1447236c0, data +0x10) + suffix (operator+ 0x140fc2c10); SendEvent<int32> 0x145383720.
	NetEventsManager->SendEvent(GetPrefabNode(RootRef.Id)->GetData()->Idx + EventSuffix, I);
}

// native thunk 0x145322710, impl 0x145396550
void UGameStateManagerComponent::BindLuauClasses(ULuauVM* luauVM)
{
	// TODO(ida 0x145396550): Luau binding layer not reconstructed. On L = luauVM's lua_State (+0x458):
	//   lua_getfield(L, LUA_GLOBALSINDEX, "_G") (0x144627770); class table "gameStateManager" under it (0x145386da0, returns a scoped
	//   state {L, top, base}); on that state: 0x144627ad0(-3), 0x144627ad0(-2), 0x144627ad0(-1), 0x144627880(0x14537ee10, 0),
	//   0x144627830(0x145385960, &Source, 1, 0), 0x144627ad0(-3), Ref = 0x1446276f0(-3), 0x1446278c0("getGameStateManager"),
	//   0x1446277c0(-2), 0x144627990(Ref), 0x144627a50(-4); then both scoped states restore their stack tops (0x1446277b0 + 0x144627a50).
}

// native thunk 0x145322890 (impl inlined in the thunk)
void UGameStateManagerComponent::CallBallHitsStartTrigger()
{
	ForceBallHitStartTrigger.Broadcast(); // 0x143232340
}

// native thunk 0x145323d50, impl 0x1453c1a10
void UGameStateManagerComponent::SkipGameStateTimer()
{
	SkipGameState.Broadcast(); // 0x143232340
}

// native thunk 0x145323f60, impl 0x1453cb6d0
void UGameStateManagerComponent::UpdateGameState(uint8 NewState)
{
	// The temporary optional is destroyed right after the set (no IsSet check in shipping).
	NetVarSetNumber(GameDataRef.FindLeaf(FName("currentState"), false).GetValue(), (float)NewState); // 0x14463fe20 + 0x144643f30
}
