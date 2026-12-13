// @reconstructed
// NOTE: done: GetSpawnedTicketManager. KillTicketManager and SpawnTicketManager are virtual in shipping (the exec thunks
// NOTE: dispatch through vtable slot 210 / 209, passing both maps by value); (mc #55) their slot bodies 0x1453a40e0 / 0x1453c3c80 are in.
// NOTE: (mc #55) done: ctor 0x14538C7C0 (default form: ULuauBehavior() 0x1446c0250; ComponentName "ticketManagerSpawner"; binds
// NOTE:   ATicketManager::TicketManagerTestsDelegate) and the test body 0x1453BBE90 (TicketManagerSpawnerComponent.cpp:408..777).
// NOTE:   Primary vtable 0x148546318 overrides ULuauBehavior slots
// NOTE:   195 0x1453ae0c0, 199 0x145392fc0, 200 (empty 0x140f9a450), 202 0x1453a5ac0, 203 0x1453a83c0, 204 0x1453a0e80, 206 0x1453b98a0,
// NOTE:   and adds 209 0x1453c3c80 (SpawnTicketManager) / 210 0x1453a40e0 (KillTicketManager). All slot overrides are reconstructed
// NOTE:   below (195, 199, 200, 202, 203, 204, 206). +0x450 / +0x4A8 have no reader or writer besides the ctor (checked in every slot body).
// NOTE:   No cooked Blueprint derives from this class (not in cdo_subobjects.json); the ctor creates no default subobjects.
#include "UTicketManagerSpawnerComponent.h"
#include "ATicketManager.h"
#include "AModuleSlot.h"
#include "UTicketHolder.h"
#include "AVRPawn.h"
#include "AVRAIController.h"
#include "AA2GameModeBase.h"
#include "Engine/World.h"
#include "UPrefabComponent.h"
#include "ULoadedGameMode.h"
#include "NetVarRef.h"
#include "NetVarStore.h"
#include "NetVarMapView.h"
#include "NetworkedVariable.h"
#include "imgui.h"

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(STRUCT_OFFSET(UTicketManagerSpawnerComponent, Unknown450) == 0x450, "shipping +0x450 (ctor 0x14538C7C0)");
static_assert(STRUCT_OFFSET(UTicketManagerSpawnerComponent, DefaultTeamColor) == 0x458, "shipping 0x458");
static_assert(STRUCT_OFFSET(UTicketManagerSpawnerComponent, TicketManagerClass) == 0x478, "shipping 0x478");
static_assert(STRUCT_OFFSET(UTicketManagerSpawnerComponent, SpawnedTicketManager) == 0x480, "shipping 0x480");
static_assert(STRUCT_OFFSET(UTicketManagerSpawnerComponent, AttachedSlotID) == 0x488, "shipping +0x488 (FString, slot 199)");
static_assert(STRUCT_OFFSET(UTicketManagerSpawnerComponent, TicketManagerSpawned) == 0x498, "shipping 0x498");
static_assert(STRUCT_OFFSET(UTicketManagerSpawnerComponent, Unknown4A8) == 0x4A8, "shipping +0x4A8");
static_assert(sizeof(UTicketManagerSpawnerComponent) == 0x4B0, "shipping size 0x4B0");
#endif

// 0x1453BBE90 (0x1CB0 bytes; reached through the lambda bound below: delegate instance vtable 0x148556C78, Execute 0x14539f410 is
// `jmp 0x1453BBE90` with the manager). Spawns AI controller + AI pawn pairs on the manager, runs ticket give/check/clear checks and logs
// a summary (LogTemp; original file A2\Private\GameModeComponents\TicketManagerSpawnerComponent.cpp). Name INFERRED.
bool UTicketManagerSpawnerComponent::RunTicketManagerTests(ATicketManager* Manager)
{
	int32 TestsPassed = 0;
	int32 TestsFailed = 0;
	const float StartTime = Manager->GetWorld()->TimeSeconds; // UWorld +0x6D0 (double), narrowed to float
	FActorSpawnParameters SpawnParams; // built and destroyed, never passed on (the spawns below use SpawnActorDeferred)
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	bool bAllPassed = true;

	int32 NumPlayers = 0;
	for (int32 MaxTeamSize : Manager->MaxTeamSizes)
	{
		NumPlayers += MaxTeamSize;
	}

	TArray<AVRAIController*> AIControllers;
	TArray<AVRPawn*> AIPawns;
	// MSVC evaluates the arguments right to left: the first GetActorRotation() call feeds Roll, the last one Pitch.
	const FTransform SpawnTransform(
		FRotator(Manager->GetActorRotation().Pitch + 180.0, Manager->GetActorRotation().Yaw, Manager->GetActorRotation().Roll + 180.0),
		Manager->GetActorLocation() + Manager->GetActorForwardVector() * 1000.0);

	for (int32 Index = 1; Index <= NumPlayers; ++Index)
	{
		AA2GameModeBase* GameMode = Manager->GetWorld()->GetAuthGameMode<AA2GameModeBase>(); // 0x1453EA580
		AVRAIController* Controller = Manager->GetWorld()->SpawnActorDeferred<AVRAIController>(GameMode->AIControllerClass, SpawnTransform, Manager,
			nullptr, ESpawnActorCollisionHandlingMethod::AlwaysSpawn); // 0x143abb120
		AVRPawn* Pawn = Manager->GetWorld()->SpawnActorDeferred<AVRPawn>(GameMode->AIPlayerClass, SpawnTransform, Manager,
			nullptr, ESpawnActorCollisionHandlingMethod::AlwaysSpawn);
		// No null checks in shipping on Pawn or (for FinishSpawning) Controller.
		Pawn->bSkipNetVarsSubscriptions = true;                   // +0x1280
		Pawn->AutoPossessPlayer = EAutoReceiveInput::Disabled;   // word store +0x2A8 = 0
		Pawn->AutoPossessAI = EAutoPossessAI::Disabled;
		Pawn->PlayerIndex = GameMode->GetNextFreePlayerIndex(); // 0x1453EB5C0
		Pawn->OwningController = Controller;
		Controller->FinishSpawning(SpawnTransform);
		Pawn->FinishSpawning(SpawnTransform);
		if (Controller != nullptr)
		{
			AIControllers.Add(Controller);
			AIPawns.Add(Pawn);
			Controller->bRandomMovement = false; // word store +0x860 = 0
			Controller->bPatrolMovement = false;
			Controller->HomePos = Manager->GetActorLocation() + Manager->GetActorForwardVector() * 1000.0;
			Controller->Possess(Pawn); // 0x1438303d0
			const bool bFirstHalf = (double)Index <= (double)NumPlayers * 0.5 || NumPlayers == 1;
			if (Manager->bUsingArenaSignUp)
			{
				if (bFirstHalf)
				{
					if (Manager->GiveTicket(Pawn, false))
					{
						Manager->CheckTicket(Pawn, 0, false, false);
					}
				}
				else
				{
					if (Manager->GiveTicket(Pawn, false))
					{
						Manager->CheckTicket(Pawn, 1, false, false);
					}
				}
			}
			else
			{
				Manager->GiveAndCheckTicket(Pawn, bFirstHalf ? 0 : 1, true, false);
			}
		}
	}

	if (AIPawns.Num() < NumPlayers)
	{
		UE_LOG(LogTemp, Warning, TEXT("- TicketManager Test Failed: Wrong # of Pawns in AIPawns"));
		++TestsFailed;
		bAllPassed = false;
	}
	int32 NumWithTicketAndTeam = 0;
	for (AVRPawn* AIPawn : AIPawns)
	{
		ITicketHolder* Holder = AIPawn; // null-checked upcast (+0x348)
		if (Holder->GetCurrentTicket() != -1 && Holder->GetTicketTeamIndex() != -1) // interface slots 12 / 10
		{
			++NumWithTicketAndTeam;
		}
	}
	if (NumWithTicketAndTeam == NumPlayers)
	{
		++TestsPassed;
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("- TicketManager Test Failed: PawnCurrentTicket == -1 or PawnTeamIndex == -1"));
		++TestsFailed;
		bAllPassed = false;
	}
	if (Manager->VerifiedTicketHolders.Num() >= NumPlayers)
	{
		++TestsPassed;
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("- TicketManager Test Failed: Wrong # of Pawns in TicketHolders"));
		++TestsFailed;
		bAllPassed = false;
	}
	// Shipping walks TicketHolders copying each element (only the GC reachability barrier survives); no other effect.
	for (TScriptInterface<ITicketHolder> TicketHolder : Manager->TicketHolders)
	{
	}

	int32 NumOverflow = 0;
	for (int32 MaxTeamSize : Manager->MaxTeamSizes)
	{
		NumOverflow += MaxTeamSize;
	}
	TArray<AVRAIController*> OverflowAIControllers;
	TArray<ITicketHolder*> OverflowTicketHolders; // filled, never read
	int32 NumOverflowVerified = 0;
	for (int32 Index = 1; Index <= NumOverflow; ++Index)
	{
		AA2GameModeBase* GameMode = Manager->GetWorld()->GetAuthGameMode<AA2GameModeBase>();
		AVRAIController* Controller = Manager->GetWorld()->SpawnActorDeferred<AVRAIController>(GameMode->AIControllerClass, SpawnTransform, Manager,
			nullptr, ESpawnActorCollisionHandlingMethod::AlwaysSpawn);
		AVRPawn* Pawn = Manager->GetWorld()->SpawnActorDeferred<AVRPawn>(GameMode->AIPlayerClass, SpawnTransform, Manager,
			nullptr, ESpawnActorCollisionHandlingMethod::AlwaysSpawn);
		Pawn->bSkipNetVarsSubscriptions = true;
		Pawn->AutoPossessPlayer = EAutoReceiveInput::Disabled;
		Pawn->AutoPossessAI = EAutoPossessAI::Disabled;
		Pawn->PlayerIndex = GameMode->GetNextFreePlayerIndex();
		Pawn->OwningController = Controller;
		Controller->FinishSpawning(SpawnTransform);
		Pawn->FinishSpawning(SpawnTransform);
		if (Controller != nullptr)
		{
			OverflowAIControllers.Add(Controller);
			OverflowTicketHolders.Add(Pawn);
			Controller->bRandomMovement = false;
			Controller->bPatrolMovement = false;
			Controller->HomePos = Manager->GetActorLocation() + Manager->GetActorForwardVector() * 1000.0;
			Controller->Possess(Pawn);
			const bool bFirstHalf = (double)Index <= (double)NumOverflow * 0.5 || NumOverflow == 1;
			if (!Manager->bUsingArenaSignUp)
			{
				if (Manager->GiveAndCheckTicket(Pawn, bFirstHalf ? 0 : 1, true, false))
				{
					++NumOverflowVerified;
				}
			}
			else if (bFirstHalf)
			{
				if (Manager->GiveTicket(Pawn, false))
				{
					if (Manager->CheckTicket(Pawn, 0, false, false))
					{
						++NumOverflowVerified;
					}
				}
				else
				{
					UE_LOG(LogTemp, Warning, TEXT("- TicketManager Test Failed: This AIPlayer couldn't be added to TicketHolders"));
					++TestsFailed; // bAllPassed is left as is here
				}
			}
			else
			{
				if (Manager->GiveTicket(Pawn, false))
				{
					if (Manager->CheckTicket(Pawn, 1, false, false))
					{
						++NumOverflowVerified;
					}
				}
				else
				{
					UE_LOG(LogTemp, Warning, TEXT("- TicketManager Test Failed: This AIPlayer couldn't be added to TicketHolders"));
					++TestsFailed;
				}
			}
		}
	}
	if (NumOverflowVerified > 0)
	{
		UE_LOG(LogTemp, Warning, TEXT("- TicketManager Test Failed: 1 or more OverflowAIControllers were Verified"));
		++TestsFailed;
	}

	if (Manager->TicketHolders.Num() == NumPlayers + NumOverflow)
	{
		++TestsPassed;
	}
	else if (!Manager->bUsingArenaSignUp)
	{
		if (Manager->TicketHolders.Num() == NumPlayers)
		{
			++TestsPassed;
		}
		else
		{
			UE_LOG(LogTemp, Warning, TEXT("- TicketManager Test Failed: Overflow AIs were able to enter queue in non-queueable arena"));
			++TestsFailed;
		}
	}

	for (AVRAIController* Controller : AIControllers)
	{
		Manager->HandleClearTeam(Cast<AVRPawn>(Controller->GetPawn()), true, false, false, true); // Pawn +0x2D8
	}

	if (Manager->bUsingArenaSignUp)
	{
		int32 NumNotVerified = 0;
		for (int32 Index = 1; Index <= OverflowAIControllers.Num(); ++Index)
		{
			AVRPawn* Pawn = Cast<AVRPawn>(OverflowAIControllers[Index - 1]->GetPawn());
			const int32 TeamIndex = ((double)Index <= (double)OverflowAIControllers.Num() * 0.5 || OverflowAIControllers.Num() == 1) ? 0 : 1;
			if (!Manager->CheckTicket(Pawn, TeamIndex, false, false))
			{
				++NumNotVerified;
			}
		}
		if (NumNotVerified > 0)
		{
			UE_LOG(LogTemp, Warning, TEXT("- Ticket Manager Test Failed: Overflow AIs did not get verified after arena was emptied"));
			++TestsFailed;
		}
		else
		{
			++TestsPassed;
		}
	}
	else
	{
		int32 NumNotGiven = 0;
		if (Manager->VerifiedTicketHolders.Num() > 0)
		{
			UE_LOG(LogTemp, Warning, TEXT("- Ticket Manager Test Failed: VerifiedTicketHolders is not empty after removing all AIControllers"));
			++TestsFailed;
		}
		for (int32 Index = 1; Index <= OverflowAIControllers.Num(); ++Index)
		{
			AVRPawn* Pawn = Cast<AVRPawn>(OverflowAIControllers[Index - 1]->GetPawn());
			// Shipping splits by NumOverflow here (not by OverflowAIControllers.Num() as in the arena branch).
			const int32 TeamIndex = ((double)Index <= (double)NumOverflow * 0.5 || NumOverflow == 1) ? 0 : 1;
			if (!Manager->GiveAndCheckTicket(Pawn, TeamIndex, true, false))
			{
				++NumNotGiven;
			}
		}
		if (NumNotGiven > 0)
		{
			UE_LOG(LogTemp, Warning, TEXT("- Ticket Manager Test Failed: Overflow AIs were not able to GiveAndCheck after arena was emptied"));
			++TestsFailed;
		}
		else
		{
			++TestsPassed;
		}
	}

	// Inlined twice in shipping: once here and once more at the start of the arena branch below (on the now empty arrays).
	auto DestroyTestActors = [&]()
	{
		for (AVRAIController* Controller : AIControllers)
		{
			AVRPawn* Pawn = Cast<AVRPawn>(Controller->GetPawn());
			Manager->HandleClearTeam(Pawn, true, false, false, true);
			Pawn->Destroy();       // no null check in shipping
			Controller->Destroy();
		}
		for (AVRAIController* Controller : OverflowAIControllers)
		{
			AVRPawn* Pawn = Cast<AVRPawn>(Controller->GetPawn());
			Manager->HandleClearTeam(Pawn, true, false, false, true);
			Pawn->Destroy();
			Controller->Destroy();
		}
		AIControllers.Empty();
		OverflowAIControllers.Empty();
		AIPawns.Empty();
		OverflowTicketHolders.Empty();
		Manager->UpdateTeamSizes(); // impl 0x14472BF60
	};
	DestroyTestActors();

	if (Manager->bUsingArenaSignUp)
	{
		DestroyTestActors();
		const float Elapsed = (float)Manager->GetWorld()->TimeSeconds - StartTime;
		AModuleSlot* Slot = Cast<AModuleSlot>(Manager->GetOwner()); // dereferenced below without a null check
		if (bAllPassed)
		{
			UE_LOG(LogTemp, Warning, TEXT("- Ticket Manager Test Success! GamemodeSlotPath=%s | %d tests took %f seconds."), *Slot->DefaultGamemodePath, TestsPassed, Elapsed);
		}
		else
		{
			UE_LOG(LogTemp, Warning, TEXT("- Ticket Manager Test Failed! GamemodeSlotPath=%s | %d tests took %f seconds."), *Slot->DefaultGamemodePath, TestsFailed + TestsPassed, Elapsed);
		}
	}
	else
	{
		const float Elapsed = (float)Manager->GetWorld()->TimeSeconds - StartTime;
		AModuleSlot* Slot = Cast<AModuleSlot>(Manager->GetOwner());
		if (bAllPassed)
		{
			UE_LOG(LogTemp, Display, TEXT(" Ticket Manager Test Success! GamemodeSlotPath=%s | %d tests took %f seconds."), *Slot->DefaultGamemodePath, TestsPassed, Elapsed);
		}
		else
		{
			UE_LOG(LogTemp, Display, TEXT(" Ticket Manager Test Failed! GamemodeSlotPath=%s | %d tests took %f seconds."), *Slot->DefaultGamemodePath, TestsFailed + TestsPassed, Elapsed);
		}
	}
	return bAllPassed;
}

// 0x14538C7C0 (default-ctor form: Super is ULuauBehavior() 0x1446c0250). Member init: +0x450 = 0, DefaultTeamColor via the FTeamColor
// 5-arg ctor 0x14469a890 (0xFF61697F, 0xFF050506, 0, FName("NoPreference"), NAME_None), +0x478..+0x4A0 zeroed.
UTicketManagerSpawnerComponent::UTicketManagerSpawnerComponent()
	: DefaultTeamColor(FColor(0xFF61697F), FColor(0xFF050506), 0, FName("NoPreference"), NAME_None)
{
	PrimaryComponentTick.bCanEverTick = false;            // byte +0x42 &= ~2
	ComponentName = FString("ticketManagerSpawner");      // +0x360: ANSI FString, move-assigned
	// Global 0x149C09EF8 rebound by every construction (CDO included): captureless lambda, instance vtable 0x148556C78.
	ATicketManager::TicketManagerTestsDelegate.BindLambda([](ATicketManager* Manager)
	{
		return RunTicketManagerTests(Manager);
	});
}

// native thunk 0x145350c30, impl 0x1453a1280
ATicketManager* UTicketManagerSpawnerComponent::GetSpawnedTicketManager()
{
	return SpawnedTicketManager;
}

// native thunk 0x1453514b0 -> vtable slot 210 0x1453a40e0 (virtual in shipping; the UFUNCTION declaration is kept as reflected).
void UTicketManagerSpawnerComponent::KillTicketManager()
{
	if (SpawnedTicketManager != nullptr) // +0x480
	{
		SpawnedTicketManager->Destroy(); // 0x1434fb6e0 (false, true)
		SpawnedTicketManager = nullptr;
	}
}

// native thunk 0x145355620 -> vtable slot 209 0x1453c3c80 (virtual in shipping, maps passed by value). This class's slot body only
// destroys its two by-value map arguments; there is no other code.
void UTicketManagerSpawnerComponent::SpawnTicketManager(const TMap<FName, float>& NewMaximumTeamSizes, const TMap<FName, float>& NewTeamColors)
{
}

// slot 199, 0x145392fc0
void UTicketManagerSpawnerComponent::LuauSlot199_BindGameData()
{
	Super::LuauSlot199_BindGameData(); // 0x1446cb640
	// +0x438 -> +0x440 -> +0x320 -> +0x390 (no null checks), assigned with the range ctor 0x140fc1250 (Len)
	AttachedSlotID = ObjectPrefabComponent->Gamemode->AttachedSlot->SlotID;

	// serverData (key 0x149C09020) . "spawnOnStart" leaf (0x14463fe20); gameData (0x149C09028) . "MaxTeamSizes" / "TeamColors" children
	// (0x1446401d0). Every RootRef lookup is the cached FindChild 0x1446b1b40.
	TOptional<FNetVarRef> SpawnOnStart;
	if (TOptional<FNetVarRef> ServerData = RootRef.FindChild(FName(TEXT("serverData")), false))
	{
		SpawnOnStart = ServerData.GetValue().FindLeaf(FName("spawnOnStart"), false);
	}
	TOptional<FNetVarRef> MaxTeamSizes;
	if (TOptional<FNetVarRef> GameData = RootRef.FindChild(FName(TEXT("gameData")), false))
	{
		MaxTeamSizes = GameData.GetValue().FindChild(FName("MaxTeamSizes"), false);
	}
	TOptional<FNetVarRef> TeamColors;
	if (TOptional<FNetVarRef> GameData = RootRef.FindChild(FName(TEXT("gameData")), false))
	{
		TeamColors = GameData.GetValue().FindChild(FName("TeamColors"), false);
	}

	if (!SpawnOnStart.IsSet())
	{
		return;
	}
	const FNetVarRef& SpawnRef = SpawnOnStart.GetValue();
	const FNetworkedVariable* SpawnNode = (SpawnRef.Id.Local.PoolSelect == 0 ? SpawnRef.Id.StoreData->Records0 : SpawnRef.Id.StoreData->Records1).GetData()[SpawnRef.Id.Local.Index]->Node;
	if (!static_cast<const FNetworkedBool*>(SpawnNode)->Value || !MaxTeamSizes.IsSet()) // node +0x38, no type check in shipping
	{
		return;
	}
	UWorld* World = GetWorld();
	if (World != nullptr && World->GetNetMode() == NM_Client) // 0x1440a0990 != 3
	{
		return;
	}
	// two float map views (ctor 0x1446fa700, Ref move 0x1446c2950, GetValues 0x1446df7d0); TeamColors is moved without an IsSet test
	TNetVarMapView<float> SizesView;
	SizesView.Ref = MoveTemp(MaxTeamSizes.GetValue());
	const TMap<FName, float> Sizes = SizesView.GetValues();
	TNetVarMapView<float> ColorsView;
	if (TeamColors.IsSet())
	{
		ColorsView.Ref = MoveTemp(TeamColors.GetValue());
	}
	const TMap<FName, float> Colors = TeamColors.IsSet() ? ColorsView.GetValues() : TMap<FName, float>();
	SpawnTicketManager(Sizes, Colors); // vtable +0x688 (slot 209), maps copied (0x144fb3590)
}

// slot 200, shared empty body 0x140f9a450: shipping overrides ULuauBehavior's unbind with nothing (no Super call).
void UTicketManagerSpawnerComponent::LuauSlot200_UnbindNetVars()
{
}

// slot 204, 0x1453a0e80
FLuauBehaviorTypeDefinitions UTicketManagerSpawnerComponent::LuauSlot204_GetLuauTypeDefinitions()
{
	FLuauBehaviorTypeDefinitions Definitions; // four empty FStrings (built from the empty literal), Unknown50 zeroed
	Definitions.Declarations = FString("local SpawnTicketManager: () -> ()\nlocal KillTicketManager: () -> ()\n");
	return Definitions;
}

namespace TicketManagerSpawnerNetVars
{
	// Malloc 0x48, 0x14464c150 type 3, vtable 0x148021310 (UNumberNetVar::MakeNumber_Implementation = the allocation tracker)
	static FNetworkedVariable* MakeNumber(FName Name, float Value)
	{
		FNetworkedNumber* Node = new FNetworkedNumber(Name, Value);
		NetVarTrackNumberAllocation(Node);
		return Node;
	}
	// Malloc 0x50, type 4, vtable 0x148021318, +0x48 = 0x200 (tracker 0x1446a7e40)
	static FNetworkedVariable* MakeString(FName Name, const FString& Value)
	{
		FNetworkedString* Node = new FNetworkedString(Name, Value);
		NetVarTrackStringAllocation(Node);
		return Node;
	}
	static void AddChild(FNetworkedObject* Parent, FNetworkedVariable* Child)
	{
		const int32 Index = Parent->Children.Add(FNetVarNodePtr(Child)); // +0x88
		Parent->ChildIndices.Add(Child->Name, Index);                    // +0x38 (TMap add 0x14431c..., replaces)
	}
	// Malloc 0xA0 + 0x1446ab9d0 (name, moved child array), tracker 0x1446a8020
	static FNetworkedObject* MakeObject(FName Name, std::initializer_list<FNetworkedVariable*> Children)
	{
		FNetworkedObject* Object = new FNetworkedObject(Name);
		NetVarTrackObjectAllocation(Object);
		for (FNetworkedVariable* Child : Children)
		{
			AddChild(Object, Child);
		}
		return Object;
	}
	// FNetworkedObject child lookup by name (0x1446bdcc0)
	static const FNetworkedVariable* FindChild(const FNetworkedObject* Object, FName Name)
	{
		const int32* Index = Object->ChildIndices.Find(Name);
		return Index != nullptr && Object->Children.IsValidIndex(*Index) ? Object->Children[*Index].Get() : nullptr;
	}
}

// slot 195, 0x1453ae0c0 (no Super call). Reads gameData's TeamSizes / MaxTeamSizes / TeamColors (number maps) and TeamDisplayStrings
// (string map) through four map views (0x1446fa700 / 0x1446c2950; GetValues 0x1446df7d0, or the cached-node path 0x14473c560 +
// 0x14473f8c0 when the record has a pending replacement), builds the key and value arrays of each (0x1434d2ca0 / 0x1446b19a0 /
// 0x1434d2fe0) and copies the display strings into a TArray<FString>, then destroys everything: the body has no lasting effect beyond
// the views' record reads (debug code whose consumer was compiled out).
void UTicketManagerSpawnerComponent::LuauSlot195_OnGameDataChanged()
{
	TOptional<FNetVarRef> GameData = RootRef.FindChild(FName(TEXT("gameData")), false); // 0x1446b1b40 per lookup in shipping
	if (!GameData.IsSet())
	{
		return;
	}
	TOptional<FNetVarRef> TeamSizesRef = GameData.GetValue().FindChild(FName("TeamSizes"), false);
	TOptional<FNetVarRef> MaxTeamSizesRef = GameData.GetValue().FindChild(FName("MaxTeamSizes"), false);
	TOptional<FNetVarRef> TeamColorsRef = GameData.GetValue().FindChild(FName("TeamColors"), false);
	TOptional<FNetVarRef> DisplayStringsRef = GameData.GetValue().FindChild(FName("TeamDisplayStrings"), false);
	if (!TeamSizesRef.IsSet() || !MaxTeamSizesRef.IsSet() || !TeamColorsRef.IsSet() || !DisplayStringsRef.IsSet())
	{
		return; // shipping moves the optionals into the views without IsSet checks
	}
	TNetVarMapView<float> MaxTeamSizesView;
	MaxTeamSizesView.Ref = MoveTemp(MaxTeamSizesRef.GetValue());
	TNetVarMapView<float> TeamColorsView;
	TeamColorsView.Ref = MoveTemp(TeamColorsRef.GetValue());
	TNetVarMapView<float> TeamSizesView;
	TeamSizesView.Ref = MoveTemp(TeamSizesRef.GetValue());
	TNetVarMapView<FString> DisplayStringsView;
	DisplayStringsView.Ref = MoveTemp(DisplayStringsRef.GetValue());
	const TMap<FName, float> MaxTeamSizes = MaxTeamSizesView.GetValues();
	const TMap<FName, float> TeamSizes = TeamSizesView.GetValues();
	const TMap<FName, float> TeamColors = TeamColorsView.GetValues();
	const TMap<FName, FString> DisplayStrings = DisplayStringsView.GetValues();
	TArray<FName> Keys;
	TArray<float> Values;
	MaxTeamSizes.GenerateKeyArray(Keys);
	MaxTeamSizes.GenerateValueArray(Values);
	TeamSizes.GenerateKeyArray(Keys);
	TeamSizes.GenerateValueArray(Values);
	TeamColors.GenerateKeyArray(Keys);
	TeamColors.GenerateValueArray(Values);
	TArray<FString> Strings;
	DisplayStrings.GenerateValueArray(Strings);
}

// slot 202, 0x1453a5ac0 (no Super call)
void UTicketManagerSpawnerComponent::LuauSlot202_ApplyDefaults(FNetworkedObject* Defaults, FNetworkedObject* Properties)
{
	using namespace TicketManagerSpawnerNetVars;
	AddChild(Properties, MakeObject(FName("TeamSizes"), { MakeNumber(FName(TEXT("0")), -1.0f), MakeNumber(FName(TEXT("1")), -1.0f) }));
	AddChild(Properties, MakeObject(FName("TeamDisplayStrings"),
		{ MakeString(FName(TEXT("0")), FString("empty")), MakeString(FName(TEXT("1")), FString("empty")) }));
	// MaxTeamSizes / TeamColors: a deep copy of the Defaults child (clone 0x14463cbc0, flag byte +0x1A copied) when present, otherwise
	// the built-in {3, 3} / {4, 0} object (0x144643740 + child add 0x1446ade50).
	const FNetworkedVariable* DefaultMaxTeamSizes = FindChild(Defaults, FName("MaxTeamSizes"));
	const FNetworkedVariable* DefaultTeamColors = FindChild(Defaults, FName("TeamColors"));
	if (DefaultMaxTeamSizes != nullptr)
	{
		FNetVarNodePtr Copy = NetVarCloneNode(DefaultMaxTeamSizes);
		Copy->bFlag1A = DefaultMaxTeamSizes->bFlag1A;
		AddChild(Properties, Copy.Release());
	}
	else
	{
		AddChild(Properties, MakeObject(FName("MaxTeamSizes"), { MakeNumber(FName(TEXT("0")), 3.0f), MakeNumber(FName(TEXT("1")), 3.0f) }));
	}
	if (DefaultTeamColors != nullptr)
	{
		FNetVarNodePtr Copy = NetVarCloneNode(DefaultTeamColors);
		Copy->bFlag1A = DefaultTeamColors->bFlag1A;
		AddChild(Properties, Copy.Release());
	}
	else
	{
		AddChild(Properties, MakeObject(FName("TeamColors"), { MakeNumber(FName(TEXT("0")), 4.0f), MakeNumber(FName(TEXT("1")), 0.0f) }));
	}
}

// slot 203, 0x1453a83c0 (no Super call)
void UTicketManagerSpawnerComponent::LuauSlot203_BuildDefaults(FNetworkedObject* Defaults)
{
	using namespace TicketManagerSpawnerNetVars;
	// Malloc 0x40, type 2, vtable 0x148021308, +0x38 = true (UBoolNetVar::MakeBool_Implementation = tracker)
	FNetworkedBool* SpawnOnStart = new FNetworkedBool(FName("spawnOnStart"), true);
	NetVarTrackBoolAllocation(SpawnOnStart);
	AddChild(Defaults, SpawnOnStart);
	AddChild(Defaults, MakeObject(FName("MaxTeamSizes"), { MakeNumber(FName(TEXT("0")), 3.0f), MakeNumber(FName(TEXT("1")), 3.0f) }));
	AddChild(Defaults, MakeObject(FName("TeamColors"), { MakeNumber(FName(TEXT("0")), 4.0f), MakeNumber(FName(TEXT("1")), 0.0f) }));
}

// slot 206, 0x1453b98a0: editable "Max Team Sizes" table of serverData.MaxTeamSizes; an edit writes the whole map to gameData (when
// bound) and to serverData (SetValues: record node, Values copy 0x144fb3590, MakeNode 0x1446d8c20, ReplaceNode 0x1446dd010).
void UTicketManagerSpawnerComponent::LuauSlot206_DrawImGuiDebug()
{
	ImGui::SeparatorText("Max Team Sizes"); // 0x1445281c0
	if (!ImGui::BeginTable("Teams", 3, 0, ImVec2(0.0f, 0.0f))) // 0x14443c670
	{
		return;
	}
	ImGui::TableSetupColumn("Name");    // 0x144581570
	ImGui::TableSetupColumn("MaxSize");
	ImGui::TableSetupColumn("Delete");
	TOptional<FNetVarRef> ServerSizes = ServerDataRef.FindChild(FName("MaxTeamSizes"), false); // 0x1446401d0 on +0x2D0
	TMap<FName, float> Sizes;
	if (ServerSizes.IsSet())
	{
		TNetVarMapView<float> View;
		View.Ref = MoveTemp(ServerSizes.GetValue());
		Sizes = View.GetValues();
	}
	int32 Row = 0;
	for (TPair<FName, float>& Entry : Sizes)
	{
		ImGui::PushID(Row++);          // 0x144511090
		ImGui::TableNextColumn();      // 0x14457f550
		ImGui::Text("%s", TCHAR_TO_UTF8(*Entry.Key.ToString())); // 0x144586d30
		ImGui::TableNextColumn();
		if (ImGui::InputFloat("", &Entry.Value, 0.0f, 0.0f, "%.3f")) // 0x1444e75d0
		{
			if (GameDataRef.Holder != nullptr) // +0x2C0
			{
				if (TOptional<FNetVarRef> GameSizes = GameDataRef.FindChild(FName("MaxTeamSizes"), false))
				{
					TNetVarMapView<float> View;
					View.Ref = MoveTemp(GameSizes.GetValue());
					View.SetValues(Sizes);
				}
			}
			if (TOptional<FNetVarRef> ServerSizesAgain = ServerDataRef.FindChild(FName("MaxTeamSizes"), false))
			{
				TNetVarMapView<float> View;
				View.Ref = MoveTemp(ServerSizesAgain.GetValue());
				View.SetValues(Sizes);
			}
		}
		ImGui::TableNextColumn(); // the "Delete" column stays empty
		ImGui::PopID();           // 0x14450c950
	}
	ImGui::EndTable(); // 0x144494b20
}

// slot 119, 0x14539ef10: the base EndPlay (ULuauBehavior 0x142f74ce0 -> 0x1437d4200), then KillTicketManager (vtable +0x690, slot 210).
void UTicketManagerSpawnerComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
	KillTicketManager();
}
