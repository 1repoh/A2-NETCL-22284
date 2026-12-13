// NOTE: [mc helper #1] 21/21 bodies written. Real: EmitStatEventForAllPlayers(+OnTeam), SetQuestCompletedForAllPlayers(+OnTeam), ShuffleTeams,
// NOTE:   LUA_GenerateDeclaration, GetIsGameRunning, Get{Bool,Number,String}ConfigVariable (shared template ModuleStateConfigVariable.h),
// NOTE:   StartGame, StopGame, Set{Bool,Number,String}Variable (a missing variable is added under VariablesRef through FNetVarRef::AddChild;
// NOTE:   shipping uses the store's typed pending-insert adds 0x14463BF00 / 0x14463BBC0 / inline string add), SetTeamRoundsWon/SetTeamScore
// NOTE:   (UModuleState::ReadTeamValues snapshot, write-back TNetVarMapView<float>::SetValues 0x1446FA370).
// NOTE: (mc helper #38) BroadcastEvent{,Bool,Number,String} are real: UNetEventsManager::SendEvent<...> header template (shipping
// NOTE:   instantiations 0x1446BCCC0 / 0x1446BD660 / 0x1446BCFF0 / 0x1446BD330 -> BroadcastEvent(EventID, Data) 0x14465D5D0 / bridge 0x14467A230).
// NOTE: finding: shipping source is SandboxEngine\Private\Module\State\ModuleStateLuaAPI.cpp. The config getters go through ONE template (instanced in
// NOTE:   this file: 0x1446BA400 bool / 0x1446B9F40 float / 0x1446BA150 FString, all log line 181), not through UModuleState members.
// NOTE: finding: shipping impls take their FString params BY VALUE (the thunks copy them); the reflected decls are const FString& (kept).
// NOTE: finding: SetStringVariable's type-mismatch log says "as a Number" in shipping (copy-paste in the original, kept).
// NOTE: ctor: InternalConstructor 0x1417710D0 inlines the implicit default ctor (vtable 0x1474611F8, zeroes OnConfigChanged +0x30/+0x38);
// NOTE:   the only override (slot 0, 0x1417715E0) is the implicit destructor. Neither is declared.
#include "UModuleStateLuaAPI.h"
#include "ATicketManager.h"
#include "Engine/World.h"
#include "ULoadedGameMode.h"
#include "UModuleState.h"
#include "UNetEventsManager.h"
#include "NetVarRef.h"
#include "NetVarStore.h"
#include "NetworkedVariable.h"
#include "ModuleStateConfigVariable.h"

// Layout (shipping size 0x40, no non-reflected members). UObject is 0x30 with case-preserving FNames (editor), so shipping layout only.
#if !WITH_CASE_PRESERVING_NAME
static_assert(STRUCT_OFFSET(UModuleStateLuaAPI, TargetGamemode) == 0x28, "UModuleStateLuaAPI::TargetGamemode +0x28 (impls read this+0x28)");
static_assert(STRUCT_OFFSET(UModuleStateLuaAPI, OnConfigChanged) == 0x30, "UModuleStateLuaAPI::OnConfigChanged +0x30 (ctor 0x1417710D0 zeroes +0x30/+0x38)");
static_assert(sizeof(UModuleStateLuaAPI) == 0x40, "UModuleStateLuaAPI shipping size 0x40");
#endif

// (The config template 0x1446BA400 / 0x1446B9F40 / 0x1446BA150 lives in ModuleStateConfigVariable.h.)

// Inlined everywhere in this file: the node of a ref = (PoolSelect ? StoreData+0x198 Records1 : StoreData+0x1B0 Records0)[Index]->Node.
static FNetworkedVariable* NetVarNodeOf(const FNetVarRef& Ref)
{
	const TArray<FNetVarRecord*>& Records = Ref.Id.Local.PoolSelect != 0 ? Ref.Id.StoreData->Records1 : Ref.Id.StoreData->Records0;
	return Records.GetData()[Ref.Id.Local.Index]->Node;
}


// native thunk 0x1446a57a0
// impl 0x1446cc150 (EventName by value in shipping)
void UModuleStateLuaAPI::BroadcastEvent(const FString& EventName)
{
	UNetEventsManager* NetEventsManager = GetWorld()->GetSubsystem<UNetEventsManager>();
	const FName EventFName(EventName); // 0x141139F60 (Len, Data, FNAME_Add)
	const FString EventID = FString::Printf(TEXT("GamemodeEvent_%s_Void"), *TargetGamemode->ModuleState->SlotID.ToString());
	NetEventsManager->SendEvent(EventID, EventFName); // typed send <FName> 0x1446BCCC0
}

// native thunk 0x1446a5890
// impl 0x1446cc240
void UModuleStateLuaAPI::BroadcastEventBool(const FString& EventName, bool Value)
{
	UNetEventsManager* NetEventsManager = GetWorld()->GetSubsystem<UNetEventsManager>();
	const FName EventFName(EventName);
	const FString EventID = FString::Printf(TEXT("GamemodeEvent_%s_Bool"), *TargetGamemode->ModuleState->SlotID.ToString());
	NetEventsManager->SendEvent(EventID, EventFName, Value); // typed send <FName, bool> 0x1446BD660
}

// native thunk 0x1446a59c0
// impl 0x1446cc330
void UModuleStateLuaAPI::BroadcastEventNumber(const FString& EventName, float Value)
{
	UNetEventsManager* NetEventsManager = GetWorld()->GetSubsystem<UNetEventsManager>();
	const FName EventFName(EventName);
	const FString EventID = FString::Printf(TEXT("GamemodeEvent_%s_Number"), *TargetGamemode->ModuleState->SlotID.ToString());
	NetEventsManager->SendEvent(EventID, EventFName, Value); // typed send <FName, float> 0x1446BCFF0
}

// native thunk 0x1446a5b00
// impl 0x1446cc430
void UModuleStateLuaAPI::BroadcastEventString(const FString& EventName, const FString& String)
{
	UNetEventsManager* NetEventsManager = GetWorld()->GetSubsystem<UNetEventsManager>();
	FString Value = String; // the send's by-value argument: shipping copies it (0x140fbd730) before building the FName
	const FName EventFName(EventName);
	const FString EventID = FString::Printf(TEXT("GamemodeEvent_%s_String"), *TargetGamemode->ModuleState->SlotID.ToString());
	NetEventsManager->SendEvent(EventID, EventFName, MoveTemp(Value)); // typed send <FName, FString> 0x1446BD330 (frees the argument)
}

// native thunk 0x1446a5c80
// impl 0x1446d1480 (tail jump to ATicketManager impl 0x14471D020)
void UModuleStateLuaAPI::EmitStatEventForAllPlayers(const FString& String, int32 I)
{
	if (TargetGamemode != nullptr && TargetGamemode->SpawnedTicketManager != nullptr)
	{
		TargetGamemode->SpawnedTicketManager->EmitStatEventForAllPlayers(String, I);
	}
}

// native thunk 0x1446a5d60
// impl 0x1446d14a0 (tail jump to ATicketManager impl 0x14471D0C0)
void UModuleStateLuaAPI::EmitStatEventForAllPlayersOnTeam(int32 TeamIndex, const FString& String, int32 I)
{
	if (TargetGamemode != nullptr && TargetGamemode->SpawnedTicketManager != nullptr)
	{
		TargetGamemode->SpawnedTicketManager->EmitStatEventForAllPlayersOnTeam(TeamIndex, String, I);
	}
}

// native thunk 0x1446a6080
// impl 0x1446da020 (copies EventName, then ModuleState.Get(); no null checks)
bool UModuleStateLuaAPI::GetBoolConfigVariable(const FString& EventName)
{
	return ModuleStateConfig::GetConfigVariable<bool>(TargetGamemode->ModuleState.Get(), EventName);
}

// native thunk 0x1446a6180
// impl 0x1446dc730
void UModuleStateLuaAPI::GetIsGameRunning()
{
	// Shipping only validates and then calls FWeakObjectPtr::Get (tail call 0x14138C000) with the result unused: most likely an
	// inlined UModuleState::GetIsGameRunning() whose bool is discarded (the reflected function returns void).
	if (TargetGamemode != nullptr && TargetGamemode->ModuleState.IsValid())
	{
		TargetGamemode->ModuleState.Get();
	}
}

// native thunk 0x1446a62a0
// impl 0x1446ddb20
float UModuleStateLuaAPI::GetNumberConfigVariable(const FString& EventName)
{
	return ModuleStateConfig::GetConfigVariable<float>(TargetGamemode->ModuleState.Get(), EventName);
}

// native thunk 0x1446a64e0
// impl 0x1446de7b0
FString UModuleStateLuaAPI::GetStringConfigVariable(const FString& EventName)
{
	return ModuleStateConfig::GetConfigVariable<FString>(TargetGamemode->ModuleState.Get(), EventName);
}

// native thunk 0x1446a6750
// impl 0x1446e3280
FString UModuleStateLuaAPI::LUA_GenerateDeclaration()
{
	return FString("declare Gamemode: GamemodeState"); // FString_Ansi
}

// native thunk 0x1446a6900
// impl 0x1446f8460 (EventName by value in shipping)
void UModuleStateLuaAPI::SetBoolVariable(const FString& EventName, bool Value)
{
	TOptional<FNetVarRef> Ref = TargetGamemode->ModuleState->VariablesRef.FindLeaf(FName(EventName)); // 0x14463FE20, no null checks
	if (!Ref.IsSet())
	{
		// 0x1446F84D0: a new bool node FName(EventName) = Value (Malloc 0x40, NetVarTrackBoolAllocation 0x144647ED0) linked under VariablesRef
		// (shipping: typed add 0x14463BF00 through the store's pending-insert path; FNetVarRef::AddChild 0x14463ba30 here), then released.
		FNetworkedBool* Node = new FNetworkedBool(FName(EventName), Value);
		NetVarTrackBoolAllocation(Node);
		FNetVarRef::AddChild(TargetGamemode->ModuleState.Get()->VariablesRef, FNetVarNodePtr(Node));
		return;
	}
	if (NetVarNodeOf(Ref.GetValue())->Type == GNetVarTypeId_Bool)
	{
		NetVarSetBool(Ref.GetValue(), Value); // 0x1446443B0
		return;
	}
	UE_LOG(LogTemp, Error, TEXT("Tried to access the variable %s as a NetworkedBoolean when its already a different type"), *EventName); // :164
}

// native thunk 0x1446a6b70
// impl 0x1446f8fe0
void UModuleStateLuaAPI::SetNumberVariable(const FString& EventName, float Value)
{
	TOptional<FNetVarRef> Ref = TargetGamemode->ModuleState->VariablesRef.FindLeaf(FName(EventName)); // 0x14463FE20
	if (!Ref.IsSet())
	{
		// 0x1446F9050: a new number node (Malloc 0x48, NetVarTrackNumberAllocation 0x144647DB0) linked under VariablesRef (shipping typed add
		// 0x14463BBC0; FNetVarRef::AddChild here), then released.
		FNetworkedNumber* Node = new FNetworkedNumber(FName(EventName), Value);
		NetVarTrackNumberAllocation(Node);
		FNetVarRef::AddChild(TargetGamemode->ModuleState.Get()->VariablesRef, FNetVarNodePtr(Node));
		return;
	}
	if (NetVarNodeOf(Ref.GetValue())->Type == GNetVarTypeId_Number)
	{
		NetVarSetNumber(Ref.GetValue(), Value); // 0x144643F30
		return;
	}
	UE_LOG(LogTemp, Error, TEXT("Tried to access the variable %s as a Number when its already a different type"), *EventName); // :132
}

// native thunk 0x1446a6cb0
// impl 0x1446f91e0 (tail jump to ATicketManager impl 0x144729860)
void UModuleStateLuaAPI::SetQuestCompletedForAllPlayers(const FString& String)
{
	if (TargetGamemode != nullptr && TargetGamemode->SpawnedTicketManager != nullptr)
	{
		TargetGamemode->SpawnedTicketManager->SetQuestCompletedForAllPlayers(String);
	}
}

// native thunk 0x1446a6d50
// impl 0x1446f9200 (tail jump to ATicketManager impl 0x1447298F0)
void UModuleStateLuaAPI::SetQuestCompletedForAllPlayersOnTeam(int32 TeamIndex, const FString& String)
{
	if (TargetGamemode != nullptr && TargetGamemode->SpawnedTicketManager != nullptr)
	{
		TargetGamemode->SpawnedTicketManager->SetQuestCompletedForAllPlayersOnTeam(TeamIndex, String);
	}
}

// native thunk 0x1446a6fb0
// impl 0x1446f9c50 (EventName and String by value in shipping)
void UModuleStateLuaAPI::SetStringVariable(const FString& EventName, const FString& String)
{
	TOptional<FNetVarRef> Ref = TargetGamemode->ModuleState->VariablesRef.FindLeaf(FName(EventName)); // 0x14463FE20
	if (!Ref.IsSet())
	{
		// 0x1446F9CB0: a new string node (Malloc 0x50, NetVarTrackStringAllocation 0x144647E40) linked under VariablesRef. Shipping inlines
		// the add (child lookup 0x1446B1B40: same-typed existing child -> replace 0x14467D010; else AddPendingNode 0x144672D60 + link
		// 0x14467CCA0); FNetVarRef::AddChild 0x14463ba30 performs the same add here.
		FNetworkedString* Node = new FNetworkedString(FName(EventName), String);
		NetVarTrackStringAllocation(Node);
		FNetVarRef::AddChild(TargetGamemode->ModuleState.Get()->VariablesRef, FNetVarNodePtr(Node));
		return;
	}
	if (NetVarNodeOf(Ref.GetValue())->Type == GNetVarTypeId_String)
	{
		NetVarSetString(Ref.GetValue(), String); // 0x144644120
		return;
	}
	// Shipping text says "as a Number" here (copy-paste in the original).
	UE_LOG(LogTemp, Error, TEXT("Tried to access the variable %s as a Number when its already a different type"), *EventName); // :148
}

// native thunk 0x1446a7130
// impl 0x1446f9f70
void UModuleStateLuaAPI::SetTeamRoundsWon(int32 TeamNum, int32 Rounds)
{
	if (TargetGamemode != nullptr && TargetGamemode->ModuleState.IsValid())
	{
		TWeakObjectPtr<UModuleState> ModuleState = TargetGamemode->ModuleState;
		// Snapshot of the "Rounds" map (+0x248) with queued changes (0x1446B3480 / 0x1446DC560 / 0x1446DF8C0, else GetValues 0x1446DF7D0),
		// the team's entry set, then written back through the second ModuleState.Get(): TNetVarMapView<float>::SetValues (0x1446FA370).
		TMap<FName, float> TeamValues = UModuleState::ReadTeamValues(ModuleState.Get()->RoundsWatcher.Get());
		TeamValues.FindOrAdd(FName(FString::FromInt(TeamNum))) = (float)Rounds;
		ModuleState.Get()->RoundsWatcher->View.SetValues(TeamValues);
	}
}

// native thunk 0x1446a7200
// impl 0x1446fa170
void UModuleStateLuaAPI::SetTeamScore(int32 TeamNum, int32 Score)
{
	if (TargetGamemode != nullptr && TargetGamemode->ModuleState.IsValid())
	{
		TWeakObjectPtr<UModuleState> ModuleState = TargetGamemode->ModuleState;
		// Same on the "Scores" map (+0x240).
		TMap<FName, float> TeamValues = UModuleState::ReadTeamValues(ModuleState.Get()->ScoresWatcher.Get());
		TeamValues.FindOrAdd(FName(FString::FromInt(TeamNum))) = (float)Score;
		ModuleState.Get()->ScoresWatcher->View.SetValues(TeamValues);
	}
}

// native thunk 0x1446a72d0
// impl 0x1446fab10 (tail jump to ATicketManager impl 0x14472A1F0)
void UModuleStateLuaAPI::ShuffleTeams()
{
	if (TargetGamemode != nullptr && TargetGamemode->SpawnedTicketManager != nullptr)
	{
		TargetGamemode->SpawnedTicketManager->ShuffleTeams();
	}
}

// native thunk 0x1446a72f0
// impl 0x1446faf80
void UModuleStateLuaAPI::StartGame()
{
	if (TargetGamemode != nullptr && TargetGamemode->ModuleState.IsValid())
	{
		const bool bRunning = true;
		NetVarSetBool(TargetGamemode->ModuleState->GameRunningRef, bRunning); // 0x1446443B0 (+0x608)
	}
}

// native thunk 0x1446a7310
// impl 0x1446fbcc0
void UModuleStateLuaAPI::StopGame()
{
	if (TargetGamemode != nullptr && TargetGamemode->ModuleState.IsValid())
	{
		const bool bRunning = false;
		NetVarSetBool(TargetGamemode->ModuleState->GameRunningRef, bRunning); // 0x1446443B0 (+0x608)
	}
}
