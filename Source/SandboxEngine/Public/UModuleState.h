// NOTE: (mc helper #45) the @reconstructed marker was removed earlier; see the NOTEs in UModuleState.cpp for what is reconstructed.
// NOTE: (mc helper #56) +0x28 RootRef and the +0x240..+0x258 watchers declared (typed).
// NOTE: (mc helper #59) InitNetVars 0x1446E89B0 + its handlers; +0x130/+0x178/+0x1C0 refs and +0x6D8/+0x6E0 listeners declared.
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "SandboxEngineTypes.h"
#include "UObject/NoExportTypes.h"
#include "UTicketHolder.h"
#include "NetVarRef.h"
#include "NetVarMapView.h" // (mc helper #56) TNetVarMapWatcher
#include "UModuleState.generated.h"

class AModuleSlot;
class ATicketManager;
class UBoolNetVar;
class UModuleStateExternalLuaAPI;
class UModuleStateLuaAPI;
class UNumberNetVar;
class UObjectNetVar;
class UStringNetVar;

// shipping size 0x790
UCLASS(Blueprintable, BlueprintType)
class SANDBOXENGINE_API UModuleState : public UObject
{
	GENERATED_BODY()

public:
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnGameStopped);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnGamemodeStarted);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FLastPlayerLeft, const FString&, SlotID);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FInitialPlayerEntered, const FString&, SlotID);
	DECLARE_DYNAMIC_DELEGATE_OneParam(FGeneralEventBool, bool, Value);
	DECLARE_DYNAMIC_DELEGATE_OneParam(FGeneralEventNumber, float, Value);
	DECLARE_DYNAMIC_DELEGATE_OneParam(FGeneralEventString, const FString&, Value);
	DECLARE_DYNAMIC_DELEGATE(FGeneralEventVoid);
	DECLARE_DYNAMIC_DELEGATE(FOnConfigChanged);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnMulticastConfigChanged);
	DECLARE_DYNAMIC_DELEGATE_OneParam(FSetupVariables, UObjectNetVar*, Variables);
	DECLARE_DYNAMIC_DELEGATE_TwoParams(FRoundsWonChangedDelegate, int32, Team, int32, Rounds);
	DECLARE_DYNAMIC_DELEGATE_TwoParams(FScoreChangedDelegate, int32, Team, int32, Score);
	DECLARE_DYNAMIC_DELEGATE_OneParam(FTeamRoundsWonChangedDelegate, int32, Rounds);
	DECLARE_DYNAMIC_DELEGATE_OneParam(FTeamScoreChangedDelegate, int32, Score);
	// (mc helper #56) non-reflected, shipping +0x28: the module state's root ref. 0x1446E89B0 copy-assigns its argument here (0x1446C2A30) and
	// derives +0xA0 "SubVariables", +0xE8 "Config", +0x130/+0x178/+0x1C0 config overrides and the four watchers below from it; ATicketManager
	// reads it (FindChild "TeamSizes" / "TeamDisplayStrings"). Name INFERRED. (mc helper #59) Set by InitNetVars 0x1446E89B0 (below).
	FNetVarRef RootRef;         // shipping +0x28
	uint8 Pad_0070[0x10] = {};
	// non-reflected, shipping +0x80 (verified non-reflected). ATicketManager AddUniqueDynamic/RemoveDynamic(OnConfigChanged) in 0x1447192c0 /
	// 0x14471f060; 0x1446CF310 broadcasts it (0x143232340) after RefreshTeamSizes.
	FOnMulticastConfigChanged OnMulticastConfigChanged;
	UPROPERTY()
	TObjectPtr<UModuleStateLuaAPI> LuaAPI; // 0x0090
	UPROPERTY()
	TObjectPtr<UModuleStateExternalLuaAPI> ReadonlyExternalState; // 0x0098
	FNetVarRef VariablesRef;    // shipping +0xA0 (Lua-set gamemode variables; see UModuleStateLuaAPI Set*Variable). Assigned by InitNetVars 0x1446E89B0 (RootRef child "SubVariables").
	FNetVarRef ConfigRef;       // shipping +0xE8 (gamemode config variables; see ModuleStateLuaAPI GetConfigVariable<T>)
	// (mc helper #59) non-reflected, written by InitNetVars 0x1446E89B0 (RootRef children "DefaultConfig" / "BasicConfigOverrides" /
	// "DashboardConfigOverrides"; each also gets a lambda subscription 0x1446B9720 there). Names INFERRED from the child names.
	FNetVarRef DefaultConfigRef;            // shipping +0x130
	FNetVarRef BasicConfigOverridesRef;     // shipping +0x178
	FNetVarRef DashboardConfigOverridesRef; // shipping +0x1C0
	UPROPERTY()
	FName SlotID; // 0x0208
	UPROPERTY()
	TObjectPtr<AModuleSlot> Slot; // 0x0210
	uint8 Pad_0218[0x8] = {};
	UPROPERTY(BlueprintAssignable, Category="A2")
	FInitialPlayerEntered InitialPlayerEntered; // 0x0220
	UPROPERTY(BlueprintAssignable, Category="A2")
	FLastPlayerLeft LastPlayerLeft; // 0x0230
	// Native (non-reflected) subscriber storage
	// +0x240/+0x248/+0x250/+0x258: owned 0xF0-byte net-var table watchers created in 0x1446E89B0 (Malloc 0xF0, ctor 0x1446BE1B0 on the
	// "Scores"/"Rounds"/"TeamSizes"/"TeamDisplayStrings" child refs; reset/delete 0x14469C9F0, 0x14469CAC0 for +0x258).
	// (mc helper #56) typed: TNetVarMapWatcher (NetVarMapView.h), owned (unique pointers: the deleters above run when a slot is replaced).
	TUniquePtr<TNetVarMapWatcher<float>> ScoresWatcher;                 // shipping +0x240 ("Scores"; handlers 0x1446CD180 / 0x1446CD1F0)
	TUniquePtr<TNetVarMapWatcher<float>> RoundsWatcher;                 // shipping +0x248 ("Rounds"; handlers 0x1446CD250 / 0x1446CD2C0)
	TUniquePtr<TNetVarMapWatcher<float>> TeamSizesWatcher;              // shipping +0x250 ("TeamSizes"; handlers 0x1446C40E0 set / 0x1446C4180 remove)
	TUniquePtr<TNetVarMapWatcher<FString>> TeamDisplayStringsWatcher;   // shipping +0x258 ("TeamDisplayStrings"; handler 0x1446C4210)
	TArray<int32> TeamSizes;                   // shipping +0x260 (written by the "TeamSizes" handlers: Sizes[wtoi(Key)] = value, -1 on remove)
	TArray<FString> TeamDisplayStringValues;   // shipping +0x270 (written by handler 0x1446C4210, then copied to +0x760 via 0x140FDA410)
	TArray<int32> MaxTeamSizes;                // shipping +0x280 (RefreshTeamSizes: config TicketManagerSettings.MaxTeamSizes)
	uint8 Pad_0290[0x10] = {};
	TArray<FScoreChangedDelegate> ScoreChangedSubscribers;                                   // shipping +0x2A0
	TMap<int32, TArray<FTeamScoreChangedDelegate>> TeamScoreChangedSubscribers;              // shipping +0x2B0
	TArray<FRoundsWonChangedDelegate> RoundsWonChangedSubscribers;                           // shipping +0x300
	TMap<int32, TArray<FTeamRoundsWonChangedDelegate>> TeamRoundsWonChangedSubscribers;      // shipping +0x310
	TMap<FName, TArray<FGeneralEventVoid>> ServerVoidEventSubscribers;                       // shipping +0x360
	TMap<FName, TArray<FGeneralEventNumber>> ServerNumberEventSubscribers;                   // shipping +0x3B0
	TMap<FName, TArray<FGeneralEventString>> ServerStringEventSubscribers;                   // shipping +0x400
	TMap<FName, TArray<FGeneralEventBool>> ServerBoolEventSubscribers;                       // shipping +0x450
	TMap<FName, TArray<FGeneralEventVoid>> MulticastVoidEventSubscribers;                    // shipping +0x4A0
	TMap<FName, TArray<FGeneralEventNumber>> MulticastNumberEventSubscribers;                // shipping +0x4F0
	TMap<FName, TArray<FGeneralEventString>> MulticastStringEventSubscribers;                // shipping +0x540
	TMap<FName, TArray<FGeneralEventBool>> MulticastBoolEventSubscribers;                    // shipping +0x590
	FSetupVariables SetupDefaultVariablesCallback;                                           // shipping +0x5E0
	FSetupVariables OnVariablesReadyCallback;                                                // shipping +0x5F0
	bool bGameStarted = false;  // shipping +0x600 (set by the IsGameRunning handler 0x1446C4470 on a true value; gates the stop broadcasts)
	uint8 Pad_0601[0x7] = {};
	FNetVarRef GameRunningRef;  // shipping +0x608 (bool node; StartGame/StopGame 0x1446FAF80/0x1446FBCC0, GetIsGameRunning 0x1446DC6E0)
	// shipping +0x650 / +0x668 (non-reflected): native multicasts broadcast by the IsGameRunning handler 0x1446C4470 right after the
	// dynamic OnGameStarted / OnGameStopped (0x140FDA4B0). Names INFERRED.
	FSimpleMulticastDelegate OnGameStartedNative;  // +0x650
	FSimpleMulticastDelegate OnGameStoppedNative;  // +0x668
	UPROPERTY(BlueprintAssignable, Category="A2")
	FOnGamemodeStarted OnGameStarted; // 0x0680
	UPROPERTY(BlueprintAssignable, Category="A2")
	FOnGameStopped OnGameStopped; // 0x0690

	UFUNCTION(BlueprintCallable, Category="A2")
	UBoolNetVar* GetGamemodeBoolVariable(FName VariableName, bool& FoundVariable); // thunk 0x14469e9b0
	UFUNCTION(BlueprintCallable, Category="A2")
	UNumberNetVar* GetGamemodeFloatVariable(FName VariableName, bool& FoundVariable); // thunk 0x14469ea90
	UFUNCTION(BlueprintCallable, Category="A2")
	UStringNetVar* GetGamemodeStringVariable(FName VariableName, bool& FoundVariable); // thunk 0x14469eb70
	UFUNCTION(BlueprintCallable, Category="A2")
	bool GetIsGameRunning(); // thunk 0x14469ec50
	UFUNCTION(BlueprintCallable, Category="A2")
	int32 GetRoundsWon(int32 Team); // thunk 0x14469edb0
	UFUNCTION(BlueprintCallable, Category="A2")
	int32 GetScore(int32 Team); // thunk 0x14469ee50
	UFUNCTION(BlueprintCallable, Category="A2")
	void OnVariablesReady(FSetupVariables Callback); // thunk 0x14469efb0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetupDefaultVariables(FSetupVariables Callback); // thunk 0x14469f070
	UFUNCTION(BlueprintCallable, Category="A2")
	void SubscribeGeneralEventMulticastBool(FName EventName, FGeneralEventBool EventDelegate); // thunk 0x14469f110
	UFUNCTION(BlueprintCallable, Category="A2")
	void SubscribeGeneralEventMulticastNumber(FName EventName, FGeneralEventNumber ScoreChangedDelegate); // thunk 0x14469f200
	UFUNCTION(BlueprintCallable, Category="A2")
	void SubscribeGeneralEventMulticastString(FName EventName, FGeneralEventString ScoreChangedDelegate); // thunk 0x14469f2f0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SubscribeGeneralEventMulticastVoid(FName EventName, FGeneralEventVoid ScoreChangedDelegate); // thunk 0x14469f3e0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SubscribeGeneralEventServerBool(FName EventName, FGeneralEventBool EventDelegate); // thunk 0x14469f4d0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SubscribeGeneralEventServerNumber(FName EventName, FGeneralEventNumber ScoreChangedDelegate); // thunk 0x14469f5c0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SubscribeGeneralEventServerString(FName EventName, FGeneralEventString ScoreChangedDelegate); // thunk 0x14469f6b0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SubscribeGeneralEventServerVoid(FName EventName, FGeneralEventVoid ScoreChangedDelegate); // thunk 0x14469f7a0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SubscribeRoundsWonChanged(FRoundsWonChangedDelegate RoundsWonChangedDelegate); // thunk 0x14469f890
	UFUNCTION(BlueprintCallable, Category="A2")
	void SubscribeScoreChanged(FScoreChangedDelegate ScoreChangedDelegate); // thunk 0x14469f930
	UFUNCTION(BlueprintCallable, Category="A2")
	void SubscribeTeamRoundsWonChanged(int32 TeamID, FTeamRoundsWonChangedDelegate TeamRoundsWonChangedDelegate); // thunk 0x14469f9d0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SubscribeTeamScoreChanged(int32 TeamID, FTeamScoreChangedDelegate TeamScoreChangedDelegate); // thunk 0x14469fab0


	DECLARE_MULTICAST_DELEGATE_OneParam(FOnVerifiedTicketHoldersChanged, const TArray<TScriptInterface<ITicketHolder>>&);
	DECLARE_MULTICAST_DELEGATE_OneParam(FOnTeamColorsChanged, const TArray<FTeamColor>&);
	// non-reflected, shipping +0x718; name reconstructed. Broadcast by ATicketManager 0x144728CB0 (ApplyTeamSizes) per team: (TeamIndex, TeamSize, MaxTeamSize).
	DECLARE_MULTICAST_DELEGATE_ThreeParams(FOnTeamSizesChangedNative, int32 /*TeamIndex*/, int32 /*TeamSize*/, int32 /*MaxTeamSize*/);
	// Native config-variable accessors used by UModuleStateExternalLuaAPI
	bool GetBoolConfigVariable(FString VariableName);    // 0x1446B9D60
	float GetNumberConfigVariable(FString VariableName); // 0x1446B98A0
	FString GetStringConfigVariable(FString VariableName); // 0x1446B9AB0
	// 0x1446F6C80 (name INFERRED): MaxTeamSizes from config, InitialPlayerEntered/LastPlayerLeft net events, then OnTeamSizesUpdated.
	void RefreshTeamSizes();
	// (mc helper #59) 0x1446E89B0 (name INFERRED). Only caller: ULoadedGameMode's load step 0x1446EE2E0 (call at 0x1446ee806), with a copy
	// (0x1446488B0) of its root ref's "moduleState" child. Root is by value (released at the end, as shipping).
	void InitNetVars(FNetVarRef Root);
	// (mc helper #59) 0x1446EE200 / 0x1446EE270: net event listeners (the payload is ignored): InitialPlayerEntered / LastPlayerLeft
	// Broadcast(SlotID.ToString()) (0x14469DDD0). Names INFERRED.
	void HandleInitialPlayerEnteredEvent(FString Payload);
	void HandleLastPlayerLeftEvent(FString Payload);
	// (mc helper #59) 0x1446CF310: ConfigRef subscription callback (RefreshTeamSizes, then both config-changed broadcasts). Name INFERRED.
	void HandleConfigChanged();
	// 0x1446FF700: Config = DefaultConfig, then BasicConfigOverrides and DashboardConfigOverrides laid over it (store replaces 0x14467D010 of
	// clones, the first one removing missing children), then a commit of ConfigRef (0x1446720F0). Run by the config-override subscriptions on
	// the server. Name INFERRED.
	void RebuildConfig();
	// 0x1446C4470: the IsGameRunning value handler (subscribed in InitNetVars).
	void HandleGameRunningChanged(bool bRunning);
	// The gamemode event handlers (InitNetVars listeners): the event's subscribers (Server*/Multicast*EventSubscribers) run with the value.
	void HandleServerVoidEvent(FName EventName);                          // 0x1446ED490
	void HandleServerNumberEvent(FName EventName, float Value);           // 0x1446ED210
	void HandleServerStringEvent(FName EventName, FString Value);         // 0x1446ED300
	void HandleServerBoolEvent(FName EventName, bool Value);              // 0x1446ED110
	void HandleMulticastVoidEvent(FName EventName);                       // 0x1446ED030
	void HandleMulticastNumberEvent(FName EventName, float Value);        // 0x1446ECDC0
	void HandleMulticastStringEvent(FName EventName, FString Value);      // 0x1446ECEB0
	void HandleMulticastBoolEvent(FName EventName, bool Value);           // 0x1446ECCD0
	// (mc helper #59) 0x1446F0050 (callers: the "Scores" watcher handlers 0x1446CD180 / 0x1446CD1F0): TeamScoreChangedSubscribers[Team],
	// then ScoreChangedSubscribers. Name INFERRED.
	void NotifyScoreChanged(int32 Team, int32 Score);
	// (mc helper #59) 0x1446EFD70 (callers: the "Rounds" watcher handlers 0x1446CD250 / 0x1446CD2C0). Name INFERRED.
	void NotifyRoundsWonChanged(int32 Team, int32 Rounds);
	// (team-value snapshot inlined in GetRoundsWon 0x1446de280 / GetScore 0x1446de4e0 / UModuleStateLuaAPI::SetTeam*): the current
	// (name -> number) entries of a number-map watcher, queued changes included. See UModuleState.cpp.
	static TMap<FName, float> ReadTeamValues(TNetVarMapWatcher<float>* Watcher);

	// non-reflected, shipping +0x748; name reconstructed. Broadcast by ATicketManager::OnRep_Whitelist (impl 0x14472C610) with (bUseWhitelist, WhitelistStrings).
	DECLARE_MULTICAST_DELEGATE_TwoParams(FOnWhitelistChanged, bool /*bUseWhitelist*/, const TArray<FString>& /*WhitelistStrings*/);
	// non-reflected, shipping +0x6A0; name reconstructed. Broadcast by RefreshTeamSizes 0x1446F6C80 with (TeamSizes +0x260, MaxTeamSizes +0x280);
	// ATicketManager AddLambda in 0x1447192c0 (-> ApplyTeamSizes 0x144728CB0), Remove in EndPlay 0x14471f060.
	DECLARE_MULTICAST_DELEGATE_TwoParams(FOnTeamSizesUpdated, const TArray<int32>& /*TeamSizes*/, const TArray<int32>& /*MaxTeamSizes*/);
	// non-reflected, shipping +0x6E8 / +0x700; names from their A2 handlers (UTeamChangeComponent::OnTicketManagerSpawned/Removed,
	// UArenaSignUpComponent AddUFunction "GetTicketManager" on +0x6E8). Broadcast by ATicketManager 0x1447192c0 / 0x14471f060.
	DECLARE_MULTICAST_DELEGATE_OneParam(FOnTicketManagerSpawned, ATicketManager* /*Manager*/);
	DECLARE_MULTICAST_DELEGATE(FOnTicketManagerRemoved);
	FOnTeamSizesUpdated OnTeamSizesUpdated;                                                  // shipping +0x6A0
	FOnTeamColorsChanged OnTeamColorsChanged;                                                // shipping +0x6B8 (broadcast by ATicketManager OnRep_TeamColors)
	bool bModuleEmpty = false;                                                               // shipping +0x6D0 (RefreshTeamSizes: set when LastPlayerLeft is sent, cleared on InitialPlayerEntered)
	uint8 Pad_06D1[0x7] = {};
	// (mc helper #59) non-reflected: the net event listeners InitNetVars 0x1446E89B0 adds (UNetEventsManager::AddListener<FString>,
	// instance 0x1446B6B00) for "<SlotID>_ModuleState_InitialPlayerEntered" / "..._LastPlayerLeft". Names INFERRED; no reader found.
	TDelegate<void(FString)>* InitialPlayerEnteredListener = nullptr;                        // shipping +0x6D8
	TDelegate<void(FString)>* LastPlayerLeftListener = nullptr;                              // shipping +0x6E0
	FOnTicketManagerSpawned OnTicketManagerSpawned;                                          // shipping +0x6E8
	FOnTicketManagerRemoved OnTicketManagerRemoved;                                          // shipping +0x700
	FOnTeamSizesChangedNative OnTeamSizesChangedNative;                                     // shipping +0x718
	FOnVerifiedTicketHoldersChanged OnVerifiedTicketHoldersChanged;                          // shipping +0x730 (broadcast by ATicketManager::OnRep_VerifiedTicketHolders)
	FOnWhitelistChanged OnWhitelistChanged;                                                  // shipping +0x748
	// (mc #55) non-reflected, shipping +0x760: native multicast; ATeamDisplay's ModuleState-ready lambda 0x14538eac0 adds a
	// (const TArray<FString>&) handler (Execute 0x14538dfd0 reads Strings[TeamIndex]) and EndPlay 0x14539eb80 removes it. Name INFERRED.
	// Broadcast (0x140FDA410 = TMulticastDelegate::Broadcast) with TeamDisplayStringValues (+0x270) by the "TeamDisplayStrings" handler
	// 0x1446C4210 (Values[wtoi(Key)] = Value, then Broadcast, then RefreshTeamSizes), also 0x1446C43C0 (changed) and 0x1446C42D0 (removed:
	// Values[i] = ""). (mc helper #59) They are bound to TeamDisplayStringsWatcher in InitNetVars 0x1446E89B0; they only run once the watcher's
	// child/value subscriptions are registered (SubscribeChildren 0x1446b8780 / 0x1446b8a10 in NetVarMapView.cpp).
	DECLARE_MULTICAST_DELEGATE_OneParam(FOnTeamDisplayStringsChanged, const TArray<FString>& /*TeamDisplayStrings*/);
	FOnTeamDisplayStringsChanged OnTeamDisplayStringsChanged;                                // shipping +0x760
	// non-reflected, shipping +0x778: native multicast (Team, Rounds), broadcast last by NotifyRoundsWonChanged 0x1446EFD70 (inlined Broadcast:
	// lock count +0x78C, ExecuteIfSafe vslot +0x60 with both ints, compaction 0x140FC1DA0). Name INFERRED.
	DECLARE_MULTICAST_DELEGATE_TwoParams(FOnRoundsWonChangedNative, int32 /*Team*/, int32 /*Rounds*/);
	FOnRoundsWonChangedNative OnRoundsWonChangedNative;                                      // shipping +0x778
};
