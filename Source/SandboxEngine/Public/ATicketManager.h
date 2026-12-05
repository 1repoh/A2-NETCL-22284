// NOTE: (mc helper #45) NOT marked: ATicketManager.cpp still has TODO(ida) items. Non-reflected members are placed at their shipping
// NOTE:   offsets (asserts at the end of ATicketManager.cpp); +0x330, +0x401..+0x417, +0x420 and the set at +0x428 are opaque.
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AVRPawn.h"
#include "GameFramework/Actor.h"
#include "SandboxEngineTypes.h"
#include "UImGuiDebuggable.h"
#include "ULuauPlugin.h"
#include "UTeamChangeActorInterface.h"
#include "ATicketManager.generated.h"

class AActor;
class AModuleSlot;
class ATeamDisplay;
class ATicketDispenser;
class ULuauScriptComponent;
class UPrefabComponent;
class USceneComponent;
class UTicketHolder;
class UModuleState;

// shipping size 0x490
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class SANDBOXENGINE_API ATicketManager : public AActor, public ILuauPlugin, public IImGuiDebuggable
{
	GENERATED_BODY()

public:
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FTicketAction, TScriptInterface<ITicketHolder>, Pawn);
	FDelegateHandle TeamSizesChangedHandle;  // shipping +0x2C0 (UModuleState::OnTeamSizesUpdated AddLambda in 0x1447192c0; Remove in EndPlay)
	FDelegateHandle TeamColorsChangedHandle; // shipping +0x2C8 (UModuleState::OnTeamColorsChanged AddLambda in 0x1447192c0; Remove in EndPlay)
	UPROPERTY()
	bool bHasInitialized = false; // 0x02D0
	UPROPERTY()
	bool bHasBegunPlay = false; // 0x02D1
	UPROPERTY(ReplicatedUsing=OnRep_Whitelist)
	bool bUseWhitelist = false; // 0x02D2
	UPROPERTY(ReplicatedUsing=OnRep_Whitelist)
	TArray<FString> WhitelistStrings; // 0x02D8
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, ReplicatedUsing=OnRep_TeamColors, Category="A2")
	TArray<FTeamColor> TeamColors; // 0x02E8
	const char* LuauClassName = "ticketManager"; // shipping +0x2F8 (ctor 0x144716a10)
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	bool bUsingArenaSignUp = false; // 0x0300
	UPROPERTY(Instanced)
	TObjectPtr<USceneComponent> DefaultScene; // 0x0308
	UPROPERTY()
	bool bFirstUpdate = false; // 0x0310
	UPROPERTY(BlueprintReadWrite, Category="A2")
	FString SlotID; // 0x0318
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing=OnRep_ModuleSlot, Category="A2")
	TObjectPtr<AModuleSlot> ModuleSlot; // 0x0328
	uint8 Pad_0330[0x10] = {}; // shipping +0x330..+0x33F: no user found in ATicketManager code
	UPROPERTY(Instanced)
	TObjectPtr<UPrefabComponent> ObjectPrefabComponent; // 0x0340
	UPROPERTY(BlueprintAssignable, Category="A2")
	FTicketAction TicketSuccess; // 0x0348
	UPROPERTY(BlueprintAssignable, Category="A2")
	FTicketAction TicketFailure; // 0x0358
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool bOverrideTicketManagerLimits = false; // 0x0368
	UPROPERTY(BlueprintReadWrite, Replicated, Category="A2")
	float CurrentTicket = 0.f; // 0x036C
	UPROPERTY(BlueprintReadWrite, Replicated, Category="A2")
	float RequiredTicket = 0.f; // 0x0370
	UPROPERTY(BlueprintReadWrite, Replicated, Category="A2")
	TArray<TScriptInterface<ITicketHolder>> TicketHolders; // 0x0378
	UPROPERTY(BlueprintReadWrite, ReplicatedUsing=OnRep_VerifiedTicketHolders, Category="A2")
	TArray<TScriptInterface<ITicketHolder>> VerifiedTicketHolders; // 0x0388
	UPROPERTY()
	bool bBallSimulationNeedsRebuild = false; // 0x0398
	UPROPERTY(BlueprintReadOnly, Replicated, Category="A2")
	TArray<FText> TeamDisplayStrings; // 0x03A0
	TArray<ATeamDisplay*> TeamDisplays;                                   // shipping +0x3B0 (A2 ATeamDisplay AddUnique(this) on its manager; EndPlay Empty 0x140FB5740)
	TArray<ATicketDispenser*> TicketDispensers;                           // shipping +0x3C0 (SetTicketVisuals hides each one's TicketVisual +0x2D0; element type INFERRED from that use)
	TArray<TScriptInterface<ITeamChangeActorInterface>> TeamChangers;     // shipping +0x3D0 (16-byte elements; CheckOverlappingPawnTickets uses interface slot 2)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TArray<int32> TeamSizes; // 0x03E0
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TArray<int32> MaxTeamSizes; // 0x03F0
	bool bTicketGiven = false; // shipping +0x400 (set when a ticket is handed out)
	uint8 Pad_0401[0x17] = {}; // shipping +0x404 qword zeroed by the ctor; no other user found
	UPROPERTY()
	TObjectPtr<AActor> TicketManager; // 0x0418
	uint8 Pad_0420[0x8] = {};  // shipping +0x420 qword zeroed by the ctor; no other user found
	// TODO(ida 0x1446AA490): TSet/TMap at +0x428 (Data +0x428, AllocationFlags +0x438, FirstFreeIndex +0x458, Hash +0x468, HashSize +0x470).
	// Sparse element stride 0x30, so the value is 0x28 bytes; the dtor frees only a heap pointer at value +0 (e.g. TMap<FString, FVector>).
	// No user outside the ctor 0x144716a10 and the dtor, so the type is unknown and the storage is opaque (not freed here).
	uint8 Pad_0428[0x50] = {};
	bool Unknown478 = false;   // shipping +0x478 byte zeroed by the ctor; no other user found
	uint8 Pad_0479[0x7] = {};
	UPROPERTY(Instanced)
	TObjectPtr<ULuauScriptComponent> LuauComp; // 0x0480
	UPROPERTY(EditAnywhere, Category="A2")
	int32 DebugDrawColor = 0; // 0x0488

	// 0x144716a10 (default ctor: AActor::AActor() 0x1434ee930)
	ATicketManager();
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	virtual void BeginPlay() override;                                       // slot 114, 0x14471a5c0
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override; // slot 115, 0x14471f060

	// (mc helper #35) Per-world ticket-manager registry: shipping global TMap 0x14957EDD0 (not a member; static init/atexit 0x1472b1200).
	// Written by the ModuleState-ready lambda of OnRep_ModuleSlot (0x1447192c0, add at 0x144719382) and by EndPlay (0x14471f060,
	// remove at 0x14471f352). Read by GetTicketManagers (0x144723380). Key = GetWorldRegistryKey(World).
	static TMap<int32, TArray<ATicketManager*>> TicketManagersByWorld;
	// 0x144723380 (7 callers): copy of the registry entry for World, empty when there is none.
	static TArray<ATicketManager*> GetTicketManagers(const UWorld* World);
	// Inlined at 0x1447192c0 / 0x14471f060 / 0x144723380: -10 for no world or an Editor world, -11 for EditorPreview, otherwise
	// from the game instance's world context: Game -2, Editor -1, PIE its PIEInstance, anything else -10.
	static int32 GetWorldRegistryKey(const UWorld* World);
	// (mc helper #45) shipping global 0x149C09EF8 (atexit 0x1472B17D0): RunTicketManagerTests executes it. Bound by the A2 module
	// (UTicketManagerSpawnerComponent ctor 0x14538C7C0). Name INFERRED.
	static TDelegate<bool(ATicketManager*)> TicketManagerTestsDelegate;
	// (mc #55) 0x14471B130 (not a UFUNCTION; 5 callers, among them the A2 ticket-manager test 0x1453BBE90). Verifies a holder that
	// already has a ticket (CurrentTicket <= RequiredTicket and != -1) on TeamIndex, or moves an already-verified holder to TeamIndex.
	// Name INFERRED.
	bool CheckTicket(TScriptInterface<ITicketHolder> Pawn, int32 TeamIndex, bool bCheckOverlapping, bool bSilent);

	UFUNCTION()
	void AddToTicketHolders(TScriptInterface<ITicketHolder> Pawn); // thunk 0x1446ac310
	UFUNCTION()
	void AddToVerifiedTicketHolders(TScriptInterface<ITicketHolder> Pawn); // thunk 0x1446ac3c0
	UFUNCTION()
	void AlertAllTicketHolders(); // thunk 0x1446ac470
	UFUNCTION()
	void CheckOverlappingPawnTickets(TScriptInterface<ITicketHolder> PawnToIgnore); // thunk 0x1446ac490
	UFUNCTION()
	void CheckTicketSuccess(TScriptInterface<ITicketHolder> Pawn, int32 TeamIndex, AModuleSlot* Slot, bool bSilent); // thunk 0x1446ac540
	UFUNCTION()
	bool CheckWhitelist(int32 TeamIndex, const FString& PlayerName); // thunk 0x1446ac6e0
	UFUNCTION()
	void CompareAndAdjustTeamColors(const FTeamColor& CompareColor, FTeamColor& AdjustColor); // thunk 0x1446ac7d0
	UFUNCTION()
	void EmitStatEventForAllPlayers(const FString& String, int32 I); // thunk 0x1446ac990
	UFUNCTION()
	void EmitStatEventForAllPlayersOnTeam(int32 TeamIndex, const FString& String, int32 I); // thunk 0x1446aca70
	UFUNCTION()
	void GenerateTeamDisplayStrings(); // thunk 0x1446acbd0
	UFUNCTION(BlueprintCallable, Category="A2")
	uint8 GetMaxPlayerCount(int32 TeamIndex); // thunk 0x1446acbf0
	UFUNCTION(BlueprintCallable, Category="A2")
	uint8 GetTeamPlayerCount(int32 TeamIndex); // thunk 0x1446acd60
	UFUNCTION(BlueprintCallable, Category="A2")
	bool GiveAndCheckTicket(TScriptInterface<ITicketHolder> Pawn, int32 TeamIndex, bool bIsSilent, bool bCheckOverlapping); // thunk 0x1446ace00
	UFUNCTION(BlueprintCallable, Category="A2")
	bool GiveTicket(TScriptInterface<ITicketHolder> Pawn, bool bSilent); // thunk 0x1446acfc0
	UFUNCTION(BlueprintCallable, Category="A2")
	bool HandleClearTeam(TScriptInterface<ITicketHolder> Pawn, bool bResetCurrentTicket, bool bSilent, bool bPawnBeingDestroyed, bool bResetPawnCollision); // thunk 0x1446ad0d0
	UFUNCTION()
	void OnConfigChanged(); // thunk 0x1446ad2b0
	UFUNCTION()
	void OnRep_ModuleSlot(); // thunk 0x1446ad2d0
	UFUNCTION()
	void OnRep_TeamColors(); // thunk 0x1446ad2f0
	UFUNCTION()
	void OnRep_VerifiedTicketHolders(); // thunk 0x1446ad310
	UFUNCTION()
	void OnRep_Whitelist(); // thunk 0x1446ad330
	UFUNCTION()
	bool RemoveFromTicketHolders(TScriptInterface<ITicketHolder> Pawn); // thunk 0x1446ad4c0
	UFUNCTION()
	bool RemovePawnFromVerifiedTicketHolders(TScriptInterface<ITicketHolder> Pawn); // thunk 0x1446ad580
	UFUNCTION()
	bool RunTicketManagerTests(); // thunk 0x1446ad640
	UFUNCTION()
	void SetQuestCompletedForAllPlayers(const FString& String); // thunk 0x1446ad670
	UFUNCTION()
	void SetQuestCompletedForAllPlayersOnTeam(int32 TeamIndex, const FString& String); // thunk 0x1446ad710
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetTeamColors(const FTeamColor& HomeTeam, const FTeamColor& AwayTeam, uint8 TeamColorToPrioritize); // thunk 0x1446ad7f0
	UFUNCTION()
	void SetTicketVisuals(bool bNewBool); // thunk 0x1446ada00
	UFUNCTION()
	void ShuffleTeams(); // thunk 0x1446ada90
	UFUNCTION(BlueprintCallable, Category="A2")
	void UpdateTeamSizes(); // thunk 0x1446adb80
	UFUNCTION(BlueprintCallable, Category="A2")
	void UpdateTicketSettings(const TArray<int32>& NewMaxTeamSizes); // thunk 0x1446adba0

private:
	// 0x144724ee0: called by BeginPlay, the OnRep_ModuleSlot thunk and OnRep_TeamColors. Name INFERRED.
	void InitializeFromModuleSlot();
	// Body of the ModuleState-ready lambda 0x1447192c0. Name INFERRED.
	void OnModuleStateReady(UModuleState* State);
	// 0x14472C610: OnRep_Whitelist's target. Name INFERRED.
	void BroadcastWhitelistChanged();
	// 0x144726DB0: called at the end of BroadcastWhitelistChanged. Name INFERRED.
	void CheckLocalPawnWhitelist();
	// 0x144728CB0: UpdateTeamSizes and the UModuleState::OnTeamSizesUpdated handler (0x144719140). Name INFERRED.
	void ApplyTeamSizes(const TArray<int32>& NewTeamSizes, TArray<int32> NewMaxTeamSizes);
	// 0x14472BC10: called by ApplyTeamSizes. Name INFERRED.
	void UpdateTeamColorPriority(const TArray<int32>& OldTeamSizes);
};
