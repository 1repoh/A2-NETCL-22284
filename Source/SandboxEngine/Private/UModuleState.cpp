// NOTE: (mc helper #45) the @reconstructed marker was removed earlier; the NOTEs below list what is reconstructed.
// NOTE: (mc helper #45) done: RefreshTeamSizes 0x1446F6C80 except the MaxTeamSizes map snapshot; native members +0x80, +0x250..+0x28F,
// NOTE:   +0x6A0, +0x6D0, +0x6E8, +0x700 declared with asserts.
// NOTE: done: all 12 Subscribe* functions, OnVariablesReady, SetupDefaultVariables, the GetRoundsWon/GetScore lookup logic.
// NOTE: finding: subscriber storage is non-reflected (TArray/TMap of dynamic delegates at +0x2A0..+0x5FF, see header).
// NOTE: finding: team scores / rounds are float values keyed by FName(FString::FromInt(Team)) and returned truncated to int.
// NOTE: no ctor/virtual dump exists for this class.
// NOTE: (mc helper #56) RefreshTeamSizes complete (MaxTeamSizes snapshot through TNetVarMapView<float>::GetValues 0x1446DF7D0).
// NOTE: (mc helper #59) InitNetVars 0x1446E89B0 (RootRef + child refs, watchers + Bind, net event listeners), handlers 0x1446EE200 /
// NOTE:   0x1446EE270 / 0x1446CF310 / 0x1446F0050. InitNetVars now also has the config-override subscriptions (RebuildConfig 0x1446FF700),
// NOTE:   the Variables binding + server-initialized step, the IsGameRunning subscription (0x1446C4470) and the eight gamemode event listeners.
// NOTE: done (2026-12-07): Get{Bool,Float,String}Variable, GetIsGameRunning, GetRoundsWon/GetScore (ReadTeamValues), the config getters
// NOTE:   (ModuleStateConfigVariable.h), NotifyRoundsWonChanged 0x1446EFD70.
#include "UModuleState.h"
#include "UBoolNetVar.h"
#include "UNumberNetVar.h"
#include "UStringNetVar.h"
#include "UNetEventsManager.h"
#include "UObjectNetVar.h"
#include "UNetVarsManager.h"
#include "UModuleStateLuaAPI.h"
#include "Engine/World.h"
#include "NetVarStore.h"
#include "NetworkedVariable.h"
#include "UObject/Package.h"
#include "ModuleStateConfigVariable.h"

// Shared body of GetGamemode{Bool,Float,String}Variable (impls 0x1446dc050 / 0x1446dc200 / 0x1446dc3b0, same shape):
// Leaf = VariablesRef (+0xA0).FindLeaf(VariableName) (0x14463FE20); when it exists and its linked node (pool select of Leaf.Id) has the
// expected type id, a new TNetVar in the transient package (0x1412CF6A0; NewObject 0x144643000 / ...) is bound to a copy of the leaf
// (UNetVar::Ref +0x28, bIsSet +0x70) and its +0x88 word is set to this module state; FoundVariable reports whether that happened.
template<typename TNetVar>
static TNetVar* MakeGamemodeVariable(UModuleState* ModuleState, FName VariableName, uint8 ExpectedType, bool& FoundVariable)
{
	TOptional<FNetVarRef> Leaf = ModuleState->VariablesRef.FindLeaf(VariableName, false);
	if (Leaf.IsSet())
	{
		const FNetVarRef& Ref = Leaf.GetValue();
		const TArray<FNetVarRecord*>& Records = Ref.Id.Local.PoolSelect != 0 ? Ref.Id.StoreData->Records1 : Ref.Id.StoreData->Records0;
		if (Records.GetData()[Ref.Id.Local.Index]->Node->Type == ExpectedType)
		{
			TNetVar* Var = NewObject<TNetVar>(GetTransientPackage());
			Var->BindRef(Ref);
			UObject* Owner = ModuleState; // UNetVar +0x88 (declared as UNetVar::Unknown88 in NetVars)
			FMemory::Memcpy(Var->Unknown88, &Owner, sizeof(Owner));
			FoundVariable = true;
			return Var;
		}
	}
	FoundVariable = false;
	return nullptr;
}

// native thunk 0x14469e9b0
// impl 0x1446dc050
UBoolNetVar* UModuleState::GetGamemodeBoolVariable(FName VariableName, bool& FoundVariable)
{
	return MakeGamemodeVariable<UBoolNetVar>(this, VariableName, GNetVarTypeId_Bool, FoundVariable); // type byte 0x14957CD60
}

// native thunk 0x14469ea90
// impl 0x1446dc200
UNumberNetVar* UModuleState::GetGamemodeFloatVariable(FName VariableName, bool& FoundVariable)
{
	return MakeGamemodeVariable<UNumberNetVar>(this, VariableName, GNetVarTypeId_Number, FoundVariable); // 0x14957CD61
}

// native thunk 0x14469eb70
// impl 0x1446dc3b0
UStringNetVar* UModuleState::GetGamemodeStringVariable(FName VariableName, bool& FoundVariable)
{
	return MakeGamemodeVariable<UStringNetVar>(this, VariableName, GNetVarTypeId_String, FoundVariable); // 0x14957CD62
}

// native thunk 0x14469ec50
// impl 0x1446dc6e0: false while GameRunningRef (+0x608) has no holder (+0x640); otherwise the bool (+0x38) of its LINKED node (pool select
// of Id +0x628, store data +0x630). Unlike NetVarGetBool, a pending replacement is not consulted.
bool UModuleState::GetIsGameRunning()
{
	if (GameRunningRef.Holder == nullptr)
	{
		return false;
	}
	const TArray<FNetVarRecord*>& Records = GameRunningRef.Id.Local.PoolSelect != 0 ? GameRunningRef.Id.StoreData->Records1
		: GameRunningRef.Id.StoreData->Records0;
	return static_cast<const FNetworkedBool*>(Records.GetData()[GameRunningRef.Id.Local.Index]->Node)->Value;
}

// Team-value snapshot of a number-map watcher (Scores +0x240 / Rounds +0x248), inlined in GetRoundsWon 0x1446de280 / GetScore 0x1446de4e0
// and UModuleStateLuaAPI::SetTeam{RoundsWon,Score}:
//   0x1446B3480: the map's linked record (pool 1) has queued changes = HasPendingReplacement(Index) (0x144668320), or it is a State record
//                (IsObject vslot 2 and vslot 3 both true);
//   no changes -> TNetVarMapView<float>::GetValues 0x1446DF7D0;
//   changes    -> 0x1446DC560 takes the effective node (for a State record the store builds a merged copy, 0x144667D50: linked children
//                 minus the queued removals, each replaced by its queued replacement when it has one, plus the queued adds) and
//                 0x1446DF8C0 reads its (child name -> number value) pairs.
// The merged copy is only read here, so this walks the same records directly instead of cloning nodes.
TMap<FName, float> UModuleState::ReadTeamValues(TNetVarMapWatcher<float>* Watcher)
{
	TNetVarMapView<float>& View = Watcher->View;
	FNetVarStoreData* Data = View.Ref.Id.StoreData;
	const uint16 Index = View.Ref.Id.Local.Index;
	FNetVarRecord* Linked = Data->Records1.GetData()[Index];
	const bool bStateRecord = Linked->IsObject() && static_cast<FNetVarObjectRecord*>(Linked)->UnknownSlot3();
	if (!Data->HasPendingReplacement(Index) && !bStateRecord)
	{
		return View.GetValues();
	}

	auto NumberOf = [](const FNetworkedVariable* Node) { return static_cast<const FNetworkedNumber*>(Node)->Value; }; // node +0x38
	TMap<FName, float> Values;
	if (!Linked->IsObject())
	{
		// a value record with a queued replacement: the pending node stands for the map (not an object, so no entries)
		return Values;
	}
	if (!bStateRecord)
	{
		const FNetworkedObjectBase* Object = static_cast<const FNetworkedObjectBase*>(Linked->Node);
		for (const TPair<FName, int32>& Pair : Object->ChildIndices)
		{
			Values.Add(Pair.Key, NumberOf(Object->Children.GetData()[Pair.Value].Get()));
		}
		return Values;
	}
	const FNetVarStateRecord* State = static_cast<const FNetVarStateRecord*>(Linked);
	for (const uint16 ChildIndex : State->ChildIds) // +0x10, insertion order
	{
		if (Data->IsPendingRemove(ChildIndex))
		{
			continue;
		}
		const FNetworkedVariable* Child = Data->Records1.GetData()[ChildIndex]->Node;
		const FNetworkedVariable* Effective = Data->HasPendingReplacement(ChildIndex)
			? Data->Records0.GetData()[Data->GetPendingReplacement(ChildIndex).Value]->Node
			: Child;
		Values.Add(Child->Name, NumberOf(Effective));
	}
	for (const uint16 PendingIndex : State->PendingAddIds) // +0x90
	{
		const FNetworkedVariable* Added = Data->Records0.GetData()[PendingIndex]->Node;
		Values.Add(Added->Name, NumberOf(Added));
	}
	return Values;
}

// native thunk 0x14469edb0
// impl 0x1446de280: the "Rounds" snapshot (+0x248), then FindOrAdd(FName(FString::FromInt(Team))) truncated to int.
int32 UModuleState::GetRoundsWon(int32 Team)
{
	TMap<FName, float> TeamValues = ReadTeamValues(RoundsWatcher.Get());
	return (int32)TeamValues.FindOrAdd(FName(*FString::FromInt(Team)));
}

// native thunk 0x14469ee50
// impl 0x1446de4e0: same on the "Scores" watcher (+0x240).
int32 UModuleState::GetScore(int32 Team)
{
	TMap<FName, float> TeamValues = ReadTeamValues(ScoresWatcher.Get());
	return (int32)TeamValues.FindOrAdd(FName(*FString::FromInt(Team)));
}

// native thunk 0x14469efb0
// impl 0x1446f17d0
void UModuleState::OnVariablesReady(FSetupVariables Callback)
{
	OnVariablesReadyCallback = Callback;
}

// native thunk 0x14469f070
// impl 0x1446fa630
void UModuleState::SetupDefaultVariables(FSetupVariables Callback)
{
	SetupDefaultVariablesCallback = Callback;
}

// native thunk 0x14469f110
// impl 0x1446fc2f0
void UModuleState::SubscribeGeneralEventMulticastBool(FName EventName, FGeneralEventBool EventDelegate)
{
	MulticastBoolEventSubscribers.FindOrAdd(EventName).Add(EventDelegate);
}

// native thunk 0x14469f200
// impl 0x1446fc430
void UModuleState::SubscribeGeneralEventMulticastNumber(FName EventName, FGeneralEventNumber ScoreChangedDelegate)
{
	MulticastNumberEventSubscribers.FindOrAdd(EventName).Add(ScoreChangedDelegate);
}

// native thunk 0x14469f2f0
// impl 0x1446fc570
void UModuleState::SubscribeGeneralEventMulticastString(FName EventName, FGeneralEventString ScoreChangedDelegate)
{
	MulticastStringEventSubscribers.FindOrAdd(EventName).Add(ScoreChangedDelegate);
}

// native thunk 0x14469f3e0
// impl 0x1446fc6b0
void UModuleState::SubscribeGeneralEventMulticastVoid(FName EventName, FGeneralEventVoid ScoreChangedDelegate)
{
	MulticastVoidEventSubscribers.FindOrAdd(EventName).Add(ScoreChangedDelegate);
}

// native thunk 0x14469f4d0
// impl 0x1446fc7f0
void UModuleState::SubscribeGeneralEventServerBool(FName EventName, FGeneralEventBool EventDelegate)
{
	ServerBoolEventSubscribers.FindOrAdd(EventName).Add(EventDelegate);
}

// native thunk 0x14469f5c0
// impl 0x1446fc930
void UModuleState::SubscribeGeneralEventServerNumber(FName EventName, FGeneralEventNumber ScoreChangedDelegate)
{
	ServerNumberEventSubscribers.FindOrAdd(EventName).Add(ScoreChangedDelegate);
}

// native thunk 0x14469f6b0
// impl 0x1446fca70
void UModuleState::SubscribeGeneralEventServerString(FName EventName, FGeneralEventString ScoreChangedDelegate)
{
	ServerStringEventSubscribers.FindOrAdd(EventName).Add(ScoreChangedDelegate);
}

// native thunk 0x14469f7a0
// impl 0x1446fcbb0
void UModuleState::SubscribeGeneralEventServerVoid(FName EventName, FGeneralEventVoid ScoreChangedDelegate)
{
	ServerVoidEventSubscribers.FindOrAdd(EventName).Add(ScoreChangedDelegate);
}

// native thunk 0x14469f890
// impl 0x1446fccf0
void UModuleState::SubscribeRoundsWonChanged(FRoundsWonChangedDelegate RoundsWonChangedDelegate)
{
	RoundsWonChangedSubscribers.Add(RoundsWonChangedDelegate);
}

// native thunk 0x14469f930
// impl 0x1446fcd60
void UModuleState::SubscribeScoreChanged(FScoreChangedDelegate ScoreChangedDelegate)
{
	ScoreChangedSubscribers.Add(ScoreChangedDelegate);
}

// native thunk 0x14469f9d0
// impl 0x1446fcdd0
void UModuleState::SubscribeTeamRoundsWonChanged(int32 TeamID, FTeamRoundsWonChangedDelegate TeamRoundsWonChangedDelegate)
{
	TeamRoundsWonChangedSubscribers.FindOrAdd(TeamID).Add(TeamRoundsWonChangedDelegate);
}

// native thunk 0x14469fab0
// impl 0x1446fce50
void UModuleState::SubscribeTeamScoreChanged(int32 TeamID, FTeamScoreChangedDelegate TeamScoreChangedDelegate)
{
	TeamScoreChangedSubscribers.FindOrAdd(TeamID).Add(TeamScoreChangedDelegate);
}

// 0x1446B9D60 (ModuleStateExternalLuaAPI.cpp:18 instance of the config template, see ModuleStateConfigVariable.h)
bool UModuleState::GetBoolConfigVariable(FString VariableName)
{
	return ModuleStateConfig::GetConfigVariable<bool>(this, VariableName);
}

// 0x1446B98A0
float UModuleState::GetNumberConfigVariable(FString VariableName)
{
	return ModuleStateConfig::GetConfigVariable<float>(this, VariableName);
}

// 0x1446B9AB0
FString UModuleState::GetStringConfigVariable(FString VariableName)
{
	return ModuleStateConfig::GetConfigVariable<FString>(this, VariableName);
}

// (mc helper #45) 0x1446F6C80. Name INFERRED. Callers: the "TeamSizes" table handlers 0x1446C40E0 / 0x1446C4180 / 0x1446C4210
// (registered in 0x1446E89B0), 0x1446CF310, and ATicketManager's ModuleState-ready lambda 0x1447192c0 (when TeamSizesWatcher is set).
void UModuleState::RefreshTeamSizes()
{
	if (ConfigRef.Holder == nullptr) // +0x120
	{
		return;
	}
	TOptional<FNetVarRef> Settings = ConfigRef.FindChild(FName("TicketManagerSettings")); // 0x1446401D0
	if (Settings.IsSet())
	{
		TOptional<FNetVarRef> MaxSizesRef = Settings.GetValue().FindChild(FName("MaxTeamSizes"));
		if (MaxSizesRef.IsSet())
		{
			// (mc helper #56) number map view (FNetVarRef() 0x14469A700, empty map), Ref moved in (0x1446C2950), snapshot 0x1446DF7D0.
			TNetVarMapView<float> View;
			View.Ref = MoveTemp(MaxSizesRef.GetValue());
			TMap<FName, float> Values = View.GetValues();
			MaxTeamSizes.Empty(); // +0x280
			for (const TPair<FName, float>& Pair : Values)
			{
				const int32 Index = FCString::Atoi(*Pair.Key.ToString()); // wtoi
				if (Index >= MaxTeamSizes.Num())
				{
					MaxTeamSizes.SetNumZeroed(Index + 1, EAllowShrinking::No); // 0x141302910
				}
				MaxTeamSizes[Index] = (int32)Pair.Value;
			}
		}
	}

	UWorld* World = GetWorld(); // virtual (UObject slot 49)
	if (World == nullptr || World->GetNetMode() != NM_Client)
	{
		bool bAllTeamsEmpty = true;
		for (int32 Size : TeamSizes) // +0x260
		{
			if (Size > 0)
			{
				bAllTeamsEmpty = false;
			}
		}
		if (bModuleEmpty) // +0x6D0
		{
			if (!bAllTeamsEmpty)
			{
				UNetEventsManager* NetEvents = nullptr;
				if (UWorld* EventWorld = GetWorld())
				{
					NetEvents = EventWorld->GetSubsystem<UNetEventsManager>();
				}
				NetEvents->SendEvent(SlotID.ToString() + FString("_ModuleState_InitialPlayerEntered"), SlotID.ToString()); // <FString> 0x1446BD990
				bModuleEmpty = false;
			}
		}
		else if (bAllTeamsEmpty)
		{
			UNetEventsManager* NetEvents = nullptr;
			if (UWorld* EventWorld = GetWorld())
			{
				NetEvents = EventWorld->GetSubsystem<UNetEventsManager>();
			}
			NetEvents->SendEvent(SlotID.ToString() + FString("_ModuleState_LastPlayerLeft"), SlotID.ToString());
			bModuleEmpty = true;
		}
	}
	OnTeamSizesUpdated.Broadcast(TeamSizes, MaxTeamSizes); // +0x6A0
}

// (mc helper #59) file-static byte_149C09AC8: InitNetVars skips its config block when it is set. Only this reader is known; no writer was found,
// so it keeps its .bss zero. Name INFERRED.
static bool GModuleStateSkipConfigInit = false;


// The two-value server listener the InitNetVars listeners 0x1446B80C0 / 0x1446B8300 / 0x1446B8540 build (UNetEventsManager has the
// typed-listener form only as AddListener<T1, T2>): the same bookkeeping as that template (the event created on first use, the
// heap delegate recorded in ObjectListeners), added to TypedServerListeners (+0x28) so it runs on the authority only.
template<typename TValue>
static void AddServerListener2(UNetEventsManager* Manager, UModuleState* Object, void (UModuleState::*Method)(FName, TValue), FString EventID)
{
	using FEvent = TNetEvent2<FName, TValue>;
	TDelegate<void(FName, TValue)>* Listener = new TDelegate<void(FName, TValue)>(TDelegate<void(FName, TValue)>::CreateUObject(Object, Method));
	FEvent* Event = nullptr;
	if (!Manager->Events.Contains(EventID))
	{
		Event = new FEvent();
		Manager->Events.Add(EventID, Event);
	}
	else
	{
		Event = static_cast<FEvent*>(Manager->Events[EventID]);
	}
	Manager->ObjectListeners.FindOrAdd(Object).Add(TPair<FNetEvent*, FNetEventDelegateBase*>(Event, Listener));
	Event->TypedServerListeners.Add(Listener);
}
// (mc helper #59) 0x1446E89B0. Name INFERRED. Only caller: ULoadedGameMode's load step 0x1446EE2E0 (0x1446ee806), after
// ModuleState.Get() (ULoadedGameMode +0x28C), with FNetVarRef(RootRef.FindChild("moduleState").GetValue()) (copy 0x1446488B0, no IsSet test).
// The module state's children; shipping reads them unchecked (its levels always carry them). Older levels can miss some, which leaves the ref empty.
static FNetVarRef ModuleStateChild(const FNetVarRef& Root, const TCHAR* Name)
{
	if (Root.Holder == nullptr || Root.Id.Store == nullptr)
	{
		return FNetVarRef();
	}
	TOptional<FNetVarRef> Child = Root.FindChild(FName(Name));
	return Child.IsSet() ? FNetVarRef(Child.GetValue()) : FNetVarRef();
}

static FNetVarRef ModuleStateLeaf(const FNetVarRef& Root, const TCHAR* Name)
{
	if (Root.Holder == nullptr || Root.Id.Store == nullptr)
	{
		return FNetVarRef();
	}
	TOptional<FNetVarRef> Child = Root.FindLeaf(FName(Name));
	return Child.IsSet() ? FNetVarRef(Child.GetValue()) : FNetVarRef();
}

void UModuleState::InitNetVars(FNetVarRef Root)
{
	RootRef = MoveTemp(Root); // 0x1446C2A30 (Root stays registered; released at the end)
	// FindChild 0x1446401D0 + assign 0x1446C2A30, no IsSet test; each optional is destroyed right after
	VariablesRef = ModuleStateChild(RootRef, TEXT("SubVariables"));
	ConfigRef = ModuleStateChild(RootRef, TEXT("Config"));
	DefaultConfigRef = ModuleStateChild(RootRef, TEXT("DefaultConfig"));
	BasicConfigOverridesRef = ModuleStateChild(RootRef, TEXT("BasicConfigOverrides"));
	DashboardConfigOverridesRef = ModuleStateChild(RootRef, TEXT("DashboardConfigOverrides"));

	UNetEventsManager* NetEvents = UWorld::GetSubsystem<UNetEventsManager>(GetWorld()); // GetWorld vslot 49
	InitialPlayerEnteredListener = NetEvents->AddListener<FString>(this, &UModuleState::HandleInitialPlayerEnteredEvent,
		SlotID.ToString() + FString("_ModuleState_InitialPlayerEntered")); // 0x1446B6B00, +0x6D8
	LastPlayerLeftListener = NetEvents->AddListener<FString>(this, &UModuleState::HandleLastPlayerLeftEvent,
		SlotID.ToString() + FString("_ModuleState_LastPlayerLeft")); // +0x6E0

	if (!GModuleStateSkipConfigInit) // byte_149C09AC8
	{
		// 0x1446B9720(&Handle, &Ref, this, &Lambda) on DefaultConfigRef (+0x130), BasicConfigOverridesRef (+0x178) and
		// DashboardConfigOverridesRef (+0x1C0), handles discarded: a lambda TDelegate<void()> [this] (functor vtable 0x14804F1F8, Execute
		// 0x1446D2EC0) in an FNetVarSubscription (0x14464B870) registered on the ref's node with this as listener (0x144652BB0). The lambda
		// rebuilds the config (RebuildConfig 0x1446FF700) only where DefaultConfigRef's holder is the server (U_Interface_NetVarSystem +0x38).
		for (FNetVarRef* OverrideRef : { &DefaultConfigRef, &BasicConfigOverridesRef, &DashboardConfigOverridesRef })
		{
			if (OverrideRef->Holder == nullptr)
			{
				continue; // guard: shipping levels always carry the three config nodes
			}
			TUniquePtr<TDelegate<void()>> Delegate = MakeUnique<TDelegate<void()>>();
			Delegate->BindLambda([this]()
			{
				if (DefaultConfigRef.Holder->bIsServer)
				{
					RebuildConfig();
				}
			});
			OverrideRef->Holder->SubscriptionManager->Context->SubscriptionRegistry->Register(this, OverrideRef->Id,
				new FNetVarSubscription(MoveTemp(Delegate), true, true));
		}
		ConfigRef.Holder->SubscriptionManager->Subscribe(ConfigRef, this, &UModuleState::HandleConfigChanged); // 0x1446B9240, handle discarded
		RefreshTeamSizes();                  // 0x1446F6C80
		OnMulticastConfigChanged.Broadcast(); // 0x143232340
		if (LuaAPI != nullptr)
		{
			LuaAPI->OnConfigChanged.Broadcast(); // LuaAPI +0x30
		}
	}

	UObjectNetVar* Variables = NewObject<UObjectNetVar>(this); // 0x14463A780 StaticClass, 0x141385620
	// Variables +0x88 = this, Variables +0x28 (TOptional<FNetVarRef>, bIsSet +0x70) = a copy of VariablesRef.
	Variables->BindRef(VariablesRef);
	UObject* VariablesOwner = this;
	FMemory::Memcpy(Variables->Unknown88, &VariablesOwner, sizeof(VariablesOwner)); // UNetVar +0x88
	// Only once the authority's NetVars are initialized (UNetVarsManager::Get(GetWorld()) 0x144664960, bServerInitialized +0x50; friend
	// access, deviation D-CODE-2): the default-variables callback (+0x5E0, 0x1446D3240) fills Variables, then the manager commits
	// (0x144671850(Manager, copy of VariablesRef, false) -> netVarSystem (+0x58)->Commit 0x1446716C0, which ignores both arguments).
	if (UNetVarsManager* NetVarsManager = UNetVarsManager::Get(GetWorld()); NetVarsManager->bServerInitialized)
	{
		SetupDefaultVariablesCallback.ExecuteIfBound(Variables);
		UNetVarsManager::Get(GetWorld())->netVarSystem->Commit();
	}
	OnVariablesReadyCallback.ExecuteIfBound(Variables); // inlined IsBound (name, weak object, FindFunction), then 0x14469DEF0

	// The four map watchers: Malloc 0xF0 + ctor 0x1446BE1B0 on a copy (0x1446488B0) of the child (FindChild, no IsSet test); the previous
	// watcher is deleted (0x14469C9F0 / 0x14469CAC0); then Bind 0x1446FBD10 / 0x1446FC000 with [this] functors (functor vtable 0x14733D608).
	{
		ScoresWatcher = TUniquePtr<TNetVarMapWatcher<float>>(new TNetVarMapWatcher<float>(ModuleStateChild(RootRef, TEXT("Scores"))));
		auto OnScore = [this](const FName& Key, const float& Value) // 0x1446CD180
		{
			const int32 Score = (int32)Value;
			NotifyScoreChanged(FCString::Atoi(*Key.ToString()), Score); // wtoi
		};
		ScoresWatcher->Bind(OnScore, [this](const FName& Key) // 0x1446CD1F0
		{
			NotifyScoreChanged(FCString::Atoi(*Key.ToString()), 0);
		}, OnScore);
	}
	{
		RoundsWatcher = TUniquePtr<TNetVarMapWatcher<float>>(new TNetVarMapWatcher<float>(ModuleStateChild(RootRef, TEXT("Rounds"))));
		auto OnRounds = [this](const FName& Key, const float& Value) // 0x1446CD250
		{
			const int32 Rounds = (int32)Value;
			NotifyRoundsWonChanged(FCString::Atoi(*Key.ToString()), Rounds);
		};
		RoundsWatcher->Bind(OnRounds, [this](const FName& Key) // 0x1446CD2C0
		{
			NotifyRoundsWonChanged(FCString::Atoi(*Key.ToString()), 0);
		}, OnRounds);
	}
	{
		TeamSizesWatcher = TUniquePtr<TNetVarMapWatcher<float>>(new TNetVarMapWatcher<float>(ModuleStateChild(RootRef, TEXT("TeamSizes"))));
		auto OnTeamSize = [this](const FName& Key, const float& Value) // 0x1446CD020 -> 0x1446C40E0
		{
			const int32 Index = FCString::Atoi(*Key.ToString()); // wtoi
			if (Index >= TeamSizes.Num()) // +0x260
			{
				TeamSizes.SetNumZeroed(Index + 1, EAllowShrinking::No); // 0x141302910
			}
			TeamSizes[Index] = (int32)Value;
			RefreshTeamSizes();
		};
		TeamSizesWatcher->Bind(OnTeamSize, [this](const FName& Key) // 0x1446CD030 -> 0x1446C4180
		{
			const int32 Index = FCString::Atoi(*Key.ToString());
			if (Index >= TeamSizes.Num())
			{
				TeamSizes.SetNumZeroed(Index + 1, EAllowShrinking::No);
			}
			TeamSizes[Index] = -1;
			RefreshTeamSizes();
		}, OnTeamSize);
	}
	TeamDisplayStringsWatcher = TUniquePtr<TNetVarMapWatcher<FString>>(
		new TNetVarMapWatcher<FString>(ModuleStateChild(RootRef, TEXT("TeamDisplayStrings"))));
	TeamDisplayStringsWatcher->Bind([this](const FName& Key, const FString& Value) // 0x1446CD040 -> 0x1446C4210
	{
		const int32 Index = FCString::Atoi(*Key.ToString());
		if (Index >= TeamDisplayStringValues.Num()) // +0x270
		{
			TeamDisplayStringValues.SetNum(Index + 1, EAllowShrinking::No); // 0x141302990
		}
		TeamDisplayStringValues[Index] = Value;
		OnTeamDisplayStringsChanged.Broadcast(TeamDisplayStringValues); // +0x760, 0x140FDA410
		RefreshTeamSizes();
	}, [this](const FName& Key) // 0x1446CD050 -> 0x1446C42D0
	{
		const int32 Index = FCString::Atoi(*Key.ToString());
		if (Index >= TeamDisplayStringValues.Num())
		{
			TeamDisplayStringValues.SetNum(Index + 1, EAllowShrinking::No);
		}
		TeamDisplayStringValues[Index] = FString(""); // ANSI "" temp, move-assigned
		OnTeamDisplayStringsChanged.Broadcast(TeamDisplayStringValues);
	}, [this](const FName& Key, const FString& Value) // 0x1446CD060 -> 0x1446C43C0
	{
		const int32 Index = FCString::Atoi(*Key.ToString());
		if (Index >= TeamDisplayStringValues.Num())
		{
			TeamDisplayStringValues.SetNum(Index + 1, EAllowShrinking::No);
		}
		TeamDisplayStringValues[Index] = Value;
		OnTeamDisplayStringsChanged.Broadcast(TeamDisplayStringValues);
	});

	GameRunningRef = ModuleStateLeaf(RootRef, TEXT("IsGameRunning")); // 0x14463FE20, assign inlined, no IsSet test
	// 0x1446B9570(&Handle, &GameRunningRef, this, &Lambda, bSkipInitial = false): the handler first runs with the node's current value
	// (+0x38), then a bool value subscription (0x1446BE100, listener this) runs it on every change. Handle discarded.
	if (GameRunningRef.Holder != nullptr) // guard: shipping levels always carry "IsGameRunning"
	{
		HandleGameRunningChanged(GetIsGameRunning());
		GameRunningRef.Holder->SubscriptionManager->SubscribeValue<FNetworkedBool, bool>(GameRunningRef, this, GNetVarTypeId_Bool,
			[this](const bool& bRunning) { HandleGameRunningChanged(bRunning); });
	}

	// The gamemode event listeners on the same UNetEventsManager, for FString::Printf(L"GamemodeEvent_%s_<Kind>", *SlotID.ToString())
	// (the payloads UModuleStateLuaAPI::BroadcastEvent* send: the event name, then the value). Server-only listeners first
	// (0x1446B7E80 / 0x1446B80C0 / 0x1446B8300 / 0x1446B8540 -> TypedServerListeners), then the ones run everywhere (0x1446B6200 /
	// 0x1446B6440 / 0x1446B6680 / 0x1446B68C0 -> TypedListeners).
	const FString Slot = SlotID.ToString();
	NetEvents->AddServerListener<FName>(this, &UModuleState::HandleServerVoidEvent, FString::Printf(TEXT("GamemodeEvent_%s_Void"), *Slot));
	AddServerListener2<float>(NetEvents, this, &UModuleState::HandleServerNumberEvent, FString::Printf(TEXT("GamemodeEvent_%s_Number"), *Slot));
	AddServerListener2<FString>(NetEvents, this, &UModuleState::HandleServerStringEvent, FString::Printf(TEXT("GamemodeEvent_%s_String"), *Slot));
	AddServerListener2<bool>(NetEvents, this, &UModuleState::HandleServerBoolEvent, FString::Printf(TEXT("GamemodeEvent_%s_Bool"), *Slot));
	NetEvents->AddListener<FName>(this, &UModuleState::HandleMulticastVoidEvent, FString::Printf(TEXT("GamemodeEvent_%s_Void"), *Slot));
	NetEvents->AddListener<FName, float>(this, &UModuleState::HandleMulticastNumberEvent, FString::Printf(TEXT("GamemodeEvent_%s_Number"), *Slot));
	NetEvents->AddListener<FName, FString>(this, &UModuleState::HandleMulticastStringEvent, FString::Printf(TEXT("GamemodeEvent_%s_String"), *Slot));
	NetEvents->AddListener<FName, bool>(this, &UModuleState::HandleMulticastBoolEvent, FString::Printf(TEXT("GamemodeEvent_%s_Bool"), *Slot));
	// Root (by value) is released here (0x144675A60).
}

// 0x1446FF700
void UModuleState::RebuildConfig()
{
	auto LinkedNodeOf = [](const FNetVarRef& Ref)
	{
		const TArray<FNetVarRecord*>& Records = Ref.Id.Local.PoolSelect != 0 ? Ref.Id.StoreData->Records1 : Ref.Id.StoreData->Records0;
		return Records.GetData()[Ref.Id.Local.Index]->Node;
	};
	FNetVarStoreData* ConfigData = ConfigRef.Id.StoreData; // +0x110
	const uint16 ConfigIndex = ConfigRef.Id.Local.Index;   // +0x10A
	ConfigData->ReplaceNode(NetVarCloneNode(LinkedNodeOf(DefaultConfigRef)), ConfigIndex, true, TSet<FName>());          // 0x1446AE570 clone
	ConfigData->ReplaceNode(NetVarCloneNode(LinkedNodeOf(BasicConfigOverridesRef)), ConfigIndex, false, TSet<FName>());
	ConfigData->ReplaceNode(NetVarCloneNode(LinkedNodeOf(DashboardConfigOverridesRef)), ConfigIndex, false, TSet<FName>());
	UNetVarsManager::Get(GetWorld())->netVarSystem->CommitRef(FNetVarRef(ConfigRef)); // GetWorld vslot 49, 0x144664960, manager +0x58
}

// 0x1446C4470
void UModuleState::HandleGameRunningChanged(bool bRunning)
{
	if (bRunning)
	{
		OnGameStarted.Broadcast();       // +0x680 (0x143232340)
		OnGameStartedNative.Broadcast(); // +0x650 (0x140FDA4B0)
		bGameStarted = true;             // +0x600
	}
	else if (bGameStarted)
	{
		OnGameStopped.Broadcast();       // +0x690
		OnGameStoppedNative.Broadcast(); // +0x668
	}
}

// The handlers' shared body: Subscribers[EventName], each delegate copied and run with the value (0x143232350 / 0x1446FDD20 / ...).
// Shipping runs them without a bound check; ExecuteIfBound keeps a stale subscriber from asserting in the editor.
template<typename TDelegateType, typename... TArgs>
static void RunGeneralEventSubscribers(TMap<FName, TArray<TDelegateType>>& Subscribers, FName EventName, const TArgs&... Args)
{
	if (TArray<TDelegateType>* Found = Subscribers.Find(EventName))
	{
		for (const TDelegateType& Subscriber : *Found)
		{
			TDelegateType Delegate = Subscriber;
			Delegate.ExecuteIfBound(Args...);
		}
	}
}

void UModuleState::HandleServerVoidEvent(FName EventName) { RunGeneralEventSubscribers(ServerVoidEventSubscribers, EventName); }                        // +0x360
void UModuleState::HandleServerNumberEvent(FName EventName, float Value) { RunGeneralEventSubscribers(ServerNumberEventSubscribers, EventName, Value); } // +0x3B0
void UModuleState::HandleServerStringEvent(FName EventName, FString Value) { RunGeneralEventSubscribers(ServerStringEventSubscribers, EventName, Value); } // +0x400
void UModuleState::HandleServerBoolEvent(FName EventName, bool Value) { RunGeneralEventSubscribers(ServerBoolEventSubscribers, EventName, Value); }       // +0x450
void UModuleState::HandleMulticastVoidEvent(FName EventName) { RunGeneralEventSubscribers(MulticastVoidEventSubscribers, EventName); }                  // +0x4A0
void UModuleState::HandleMulticastNumberEvent(FName EventName, float Value) { RunGeneralEventSubscribers(MulticastNumberEventSubscribers, EventName, Value); } // +0x4F0
void UModuleState::HandleMulticastStringEvent(FName EventName, FString Value) { RunGeneralEventSubscribers(MulticastStringEventSubscribers, EventName, Value); } // +0x540
void UModuleState::HandleMulticastBoolEvent(FName EventName, bool Value) { RunGeneralEventSubscribers(MulticastBoolEventSubscribers, EventName, Value); }  // +0x590

// (mc helper #59) 0x1446EE200
void UModuleState::HandleInitialPlayerEnteredEvent(FString Payload)
{
	InitialPlayerEntered.Broadcast(SlotID.ToString()); // +0x220, 0x14469DDD0
}

// (mc helper #59) 0x1446EE270
void UModuleState::HandleLastPlayerLeftEvent(FString Payload)
{
	LastPlayerLeft.Broadcast(SlotID.ToString()); // +0x230
}

// (mc helper #59) 0x1446CF310
void UModuleState::HandleConfigChanged()
{
	RefreshTeamSizes();
	OnMulticastConfigChanged.Broadcast(); // +0x80, 0x143232340
	if (LuaAPI != nullptr)                // +0x90
	{
		LuaAPI->OnConfigChanged.Broadcast(); // LuaAPI +0x30
	}
}

// (mc helper #59) 0x1446F0050
void UModuleState::NotifyScoreChanged(int32 Team, int32 Score)
{
	if (TArray<FTeamScoreChangedDelegate>* TeamSubscribers = TeamScoreChangedSubscribers.Find(Team)) // +0x2B0
	{
		for (const FTeamScoreChangedDelegate& Subscriber : *TeamSubscribers)
		{
			FTeamScoreChangedDelegate Delegate = Subscriber; // 16-byte copy
			Delegate.Execute(Score);                         // 0x14469DF40 (no bound check)
		}
	}
	for (const FScoreChangedDelegate& Subscriber : ScoreChangedSubscribers) // +0x2A0
	{
		FScoreChangedDelegate Delegate = Subscriber;
		Delegate.Execute(Team, Score); // 0x14469DEA0
	}
}

// (mc helper #59) 0x1446EFD70
void UModuleState::NotifyRoundsWonChanged(int32 Team, int32 Rounds)
{
	if (TArray<FTeamRoundsWonChangedDelegate>* TeamSubscribers = TeamRoundsWonChangedSubscribers.Find(Team)) // +0x310
	{
		for (const FTeamRoundsWonChangedDelegate& Subscriber : *TeamSubscribers)
		{
			FTeamRoundsWonChangedDelegate Delegate = Subscriber; // 16-byte copy
			Delegate.Execute(Rounds);                            // 0x14469DF40 (no bound check)
		}
	}
	for (const FRoundsWonChangedDelegate& Subscriber : RoundsWonChangedSubscribers) // +0x300
	{
		FRoundsWonChangedDelegate Delegate = Subscriber;
		Delegate.Execute(Team, Rounds); // 0x14469DEA0
	}
	OnRoundsWonChangedNative.Broadcast(Team, Rounds); // +0x778, inlined Broadcast
}

// (mc helper #1, X_UModuleStateRefs) native refs: 0x14463FE20 / 0x1446443B0 callers
#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(STRUCT_OFFSET(UModuleState, VariablesRef) == 0xA0 && STRUCT_OFFSET(UModuleState, ConfigRef) == 0xE8
	&& STRUCT_OFFSET(UModuleState, SlotID) == 0x208 && STRUCT_OFFSET(UModuleState, GameRunningRef) == 0x608
	&& STRUCT_OFFSET(UModuleState, OnGameStarted) == 0x680, "UModuleState native refs (0x14463FE20 / 0x1446443B0 callers)");
// (mc helper #45) ATicketManager cluster members
static_assert(STRUCT_OFFSET(UModuleState, DefaultConfigRef) == 0x130 && STRUCT_OFFSET(UModuleState, BasicConfigOverridesRef) == 0x178
	&& STRUCT_OFFSET(UModuleState, DashboardConfigOverridesRef) == 0x1C0 && STRUCT_OFFSET(UModuleState, InitialPlayerEnteredListener) == 0x6D8
	&& STRUCT_OFFSET(UModuleState, LastPlayerLeftListener) == 0x6E0, "UModuleState InitNetVars members (0x1446E89B0; mc helper #59)");
static_assert(STRUCT_OFFSET(UModuleState, RootRef) == 0x28 && STRUCT_OFFSET(UModuleState, ScoresWatcher) == 0x240
	&& STRUCT_OFFSET(UModuleState, RoundsWatcher) == 0x248 && STRUCT_OFFSET(UModuleState, TeamDisplayStringsWatcher) == 0x258,
	"UModuleState root ref and map watchers (0x1446E89B0; mc helper #56)");
static_assert(STRUCT_OFFSET(UModuleState, OnMulticastConfigChanged) == 0x80 && STRUCT_OFFSET(UModuleState, TeamSizesWatcher) == 0x250
	&& STRUCT_OFFSET(UModuleState, TeamSizes) == 0x260 && STRUCT_OFFSET(UModuleState, MaxTeamSizes) == 0x280
	&& STRUCT_OFFSET(UModuleState, OnTeamSizesUpdated) == 0x6A0 && STRUCT_OFFSET(UModuleState, bModuleEmpty) == 0x6D0
	&& STRUCT_OFFSET(UModuleState, OnTicketManagerSpawned) == 0x6E8 && STRUCT_OFFSET(UModuleState, OnTicketManagerRemoved) == 0x700
	&& STRUCT_OFFSET(UModuleState, OnTeamSizesChangedNative) == 0x718 && sizeof(UModuleState) == 0x790,
	"UModuleState ATicketManager members (0x1446F6C80 / 0x1447192c0 / 0x14471f060)");
// (mc #55) ATeamDisplay lambda 0x14538eac0 / EndPlay 0x14539eb80
static_assert(STRUCT_OFFSET(UModuleState, OnTeamDisplayStringsChanged) == 0x760, "UModuleState +0x760 (ATeamDisplay 0x14538eac0)");
#endif
