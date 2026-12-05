// NOTE: NOT marked: TODO(ida) items remain (mc helper #45 removed the premature @reconstructed marker).
// NOTE: (mc helper #45) done: RefreshTeamSizes 0x1446F6C80 except the MaxTeamSizes map snapshot; native members +0x80, +0x250..+0x28F,
// NOTE:   +0x6A0, +0x6D0, +0x6E8, +0x700 declared with asserts.
// NOTE: done: all 12 Subscribe* functions, OnVariablesReady, SetupDefaultVariables, the GetRoundsWon/GetScore lookup logic.
// NOTE: left: GetGamemode{Bool,Float,String}Variable, GetIsGameRunning, and the native team-value snapshots in GetRoundsWon/GetScore
// NOTE:   all read native Luau-backed variable tables (shipping +0xA0, +0x240, +0x248, ref at +0x610) that aren't reconstructed yet.
// NOTE: finding: subscriber storage is non-reflected (TArray/TMap of dynamic delegates at +0x2A0..+0x5FF, see header).
// NOTE: finding: team scores / rounds are float values keyed by FName(FString::FromInt(Team)) and returned truncated to int.
// NOTE: no ctor/virtual dump exists for this class.
// NOTE: (mc helper #56) RefreshTeamSizes complete (MaxTeamSizes snapshot through TNetVarMapView<float>::GetValues 0x1446DF7D0).
// NOTE: (mc helper #59) InitNetVars 0x1446E89B0 (RootRef + child refs, watchers + Bind, net event listeners), handlers 0x1446EE200 /
// NOTE:   0x1446EE270 / 0x1446CF310 / 0x1446F0050; see the TODOs in InitNetVars for the parts left.
// NOTE: left: native config-variable accessors (Get{Bool,Number,String}ConfigVariable) are stubs; they read the native Luau config table.
#include "UModuleState.h"
#include "UBoolNetVar.h"
#include "UNumberNetVar.h"
#include "UStringNetVar.h"
#include "UNetEventsManager.h"
#include "UObjectNetVar.h"
#include "UNetVarsManager.h"
#include "UModuleStateLuaAPI.h"
#include "Engine/World.h"

// native thunk 0x14469e9b0
// impl 0x1446dc050
UBoolNetVar* UModuleState::GetGamemodeBoolVariable(FName VariableName, bool& FoundVariable)
{
	// TODO(ida 0x14463FE20): look up VariableName in the native gamemode variable table (shipping +0xA0). If found and the
	// variable's type tag equals the Bool tag (byte_14957CD60):
	//   UBoolNetVar* Var = UBoolNetVar::MakeBool(VariableName, <value, 0x1412CF6A0>);
	//   Var binds a copy of the variable's Luau ref (Var +0x28, 0x1446BE270) and its owner (Var +0x88) = this;
	//   FoundVariable = true; return Var;
	FoundVariable = false;
	return nullptr;
}

// native thunk 0x14469ea90
// impl 0x1446dc200
UNumberNetVar* UModuleState::GetGamemodeFloatVariable(FName VariableName, bool& FoundVariable)
{
	// TODO(ida 0x14463FE20): same as GetGamemodeBoolVariable with the Number type tag and UNumberNetVar::MakeNumber.
	FoundVariable = false;
	return nullptr;
}

// native thunk 0x14469eb70
// impl 0x1446dc3b0
UStringNetVar* UModuleState::GetGamemodeStringVariable(FName VariableName, bool& FoundVariable)
{
	// TODO(ida 0x14463FE20): same as GetGamemodeBoolVariable with the String type tag and UStringNetVar::MakeString.
	FoundVariable = false;
	return nullptr;
}

// native thunk 0x14469ec50
// impl 0x1446dc6e0
bool UModuleState::GetIsGameRunning()
{
	// Shipping: if the native game-state Luau ref (+0x610, state ptr at +0x628) is unset return false; otherwise return the
	// bool at +0x38 of the userdata object the ref points to.
	// TODO(ida 0x1446dc6e0): native Luau ref / userdata type not reconstructed yet.
	return false;
}

// native thunk 0x14469edb0
// impl 0x1446de280
int32 UModuleState::GetRoundsWon(int32 Team)
{
	// TODO(ida 0x1446B3480/0x1446DC560/0x1446DF8C0/0x1446DF7D0): snapshot TMap<FName, float> from the native
	// rounds-won table object (shipping +0x248).
	TMap<FName, float> TeamValues;
	return (int32)TeamValues.FindOrAdd(FName(*FString::FromInt(Team)));
}

// native thunk 0x14469ee50
// impl 0x1446de4e0
int32 UModuleState::GetScore(int32 Team)
{
	// TODO(ida 0x1446B3480/0x1446DC560/0x1446DF8C0/0x1446DF7D0): snapshot TMap<FName, float> from the native
	// score table object (shipping +0x240).
	TMap<FName, float> TeamValues;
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

// 0x1446B9D60
bool UModuleState::GetBoolConfigVariable(FString VariableName)
{
	// TODO(ida 0x1446B9D60): read bool config variable from the native Luau config table.
	return false;
}

// 0x1446B98A0
float UModuleState::GetNumberConfigVariable(FString VariableName)
{
	// TODO(ida 0x1446B98A0): read number config variable from the native Luau config table.
	return 0.0f;
}

// 0x1446B9AB0
FString UModuleState::GetStringConfigVariable(FString VariableName)
{
	// TODO(ida 0x1446B9AB0): read string config variable from the native Luau config table.
	return FString();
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

// (mc helper #59) 0x1446E89B0. Name INFERRED. Only caller: ULoadedGameMode's load step 0x1446EE2E0 (0x1446ee806), after
// ModuleState.Get() (ULoadedGameMode +0x28C), with FNetVarRef(RootRef.FindChild("moduleState").GetValue()) (copy 0x1446488B0, no IsSet test).
void UModuleState::InitNetVars(FNetVarRef Root)
{
	RootRef = MoveTemp(Root); // 0x1446C2A30 (Root stays registered; released at the end)
	// FindChild 0x1446401D0 + assign 0x1446C2A30, no IsSet test; each optional is destroyed right after
	VariablesRef = MoveTemp(RootRef.FindChild(FName("SubVariables")).GetValue());
	ConfigRef = MoveTemp(RootRef.FindChild(FName("Config")).GetValue());
	DefaultConfigRef = MoveTemp(RootRef.FindChild(FName("DefaultConfig")).GetValue());
	BasicConfigOverridesRef = MoveTemp(RootRef.FindChild(FName("BasicConfigOverrides")).GetValue());
	DashboardConfigOverridesRef = MoveTemp(RootRef.FindChild(FName("DashboardConfigOverrides")).GetValue());

	UNetEventsManager* NetEvents = UWorld::GetSubsystem<UNetEventsManager>(GetWorld()); // GetWorld vslot 49
	InitialPlayerEnteredListener = NetEvents->AddListener<FString>(this, &UModuleState::HandleInitialPlayerEnteredEvent,
		SlotID.ToString() + FString("_ModuleState_InitialPlayerEntered")); // 0x1446B6B00, +0x6D8
	LastPlayerLeftListener = NetEvents->AddListener<FString>(this, &UModuleState::HandleLastPlayerLeftEvent,
		SlotID.ToString() + FString("_ModuleState_LastPlayerLeft")); // +0x6E0

	if (!GModuleStateSkipConfigInit) // byte_149C09AC8
	{
		// TODO(ida 0x1446B9720): three lambda subscriptions [this] on DefaultConfigRef, BasicConfigOverridesRef and DashboardConfigOverridesRef
		// (0x1446B9720(&Handle, &Ref, this, &Lambda), handles discarded); the lambda body is not decompiled.
		ConfigRef.Holder->SubscriptionManager->Subscribe(ConfigRef, this, &UModuleState::HandleConfigChanged); // 0x1446B9240, handle discarded
		RefreshTeamSizes();                  // 0x1446F6C80
		OnMulticastConfigChanged.Broadcast(); // 0x143232340
		if (LuaAPI != nullptr)
		{
			LuaAPI->OnConfigChanged.Broadcast(); // LuaAPI +0x30
		}
	}

	UObjectNetVar* Variables = NewObject<UObjectNetVar>(this); // 0x14463A780 StaticClass, 0x141385620
	// TODO(ida 0x1446E89B0): shipping then sets Variables +0x88 = this and Variables +0x28 (TOptional<FNetVarRef>, bIsSet +0x70) = a copy of
	// VariablesRef; those UNetVar members are not declared (UNetVar.h).
	// TODO(ida 0x1446E89B0): shipping runs the next two steps only when UNetVarsManager::Get(GetWorld()) (0x144664960)->bServerInitialized
	// (+0x50) is set; that member is private in UNetVarsManager.h (not this file's owner; access request sent to Theo), so they are not run:
	// SetupDefaultVariablesCallback.ExecuteIfBound(Variables) (0x1446D3240), then 0x144671850(NetVarsManager, copy of VariablesRef, 0)
	// (-> 0x1446716C0 on manager +0x58; TODO(ida 0x144671850), not reconstructed).
	OnVariablesReadyCallback.ExecuteIfBound(Variables); // inlined IsBound (name, weak object, FindFunction), then 0x14469DEF0

	// The four map watchers: Malloc 0xF0 + ctor 0x1446BE1B0 on a copy (0x1446488B0) of the child (FindChild, no IsSet test); the previous
	// watcher is deleted (0x14469C9F0 / 0x14469CAC0); then Bind 0x1446FBD10 / 0x1446FC000 with [this] functors (functor vtable 0x14733D608).
	{
		ScoresWatcher = TUniquePtr<TNetVarMapWatcher<float>>(new TNetVarMapWatcher<float>(FNetVarRef(RootRef.FindChild(FName("Scores")).GetValue())));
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
		RoundsWatcher = TUniquePtr<TNetVarMapWatcher<float>>(new TNetVarMapWatcher<float>(FNetVarRef(RootRef.FindChild(FName("Rounds")).GetValue())));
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
		TeamSizesWatcher = TUniquePtr<TNetVarMapWatcher<float>>(new TNetVarMapWatcher<float>(FNetVarRef(RootRef.FindChild(FName("TeamSizes")).GetValue())));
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
		new TNetVarMapWatcher<FString>(FNetVarRef(RootRef.FindChild(FName("TeamDisplayStrings")).GetValue())));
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

	GameRunningRef = MoveTemp(RootRef.FindLeaf(FName("IsGameRunning")).GetValue()); // 0x14463FE20, assign inlined, no IsSet test
	// TODO(ida 0x1446B9570): a lambda subscription [this] on GameRunningRef (0x1446B9570(&Handle, &GameRunningRef, this, &Lambda, false),
	// lambda invoker 0x1446C4470); not decompiled.
	// TODO(ida 0x1446B7E80 / 0x1446B80C0 / 0x1446B8300 / 0x1446B8540 / 0x1446B6200 / 0x1446B6440 / 0x1446B6680 / 0x1446B68C0): eight net
	// event listeners on UNetEventsManager (same manager as above) for FString::Printf(L"GamemodeEvent_%s_Void|Number|String|Bool",
	// *SlotID.ToString()), twice each (server set 0x1446ED490 / 0x1446ED210 / 0x1446ED300 / 0x1446ED110, multicast set 0x1446ED030 /
	// 0x1446ECDC0 / 0x1446ECEB0 / 0x1446ECCD0); handlers and listener kinds not decompiled.
	// Root (by value) is released here (0x144675A60).
}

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
	// TODO(ida 0x1446EFD70): body not decompiled (expected counterpart of NotifyScoreChanged 0x1446F0050 over TeamRoundsWonChangedSubscribers
	// +0x310 / RoundsWonChangedSubscribers +0x300, unverified).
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
