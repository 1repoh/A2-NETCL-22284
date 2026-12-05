// NOTE: done: GetSpawnedTicketManager. KillTicketManager and SpawnTicketManager are virtual in shipping (the exec thunks
// NOTE: dispatch through vtable slot 210 / 209, passing both maps by value); (mc #55) their slot bodies 0x1453a40e0 / 0x1453c3c80 are in.
// NOTE: (mc #55) done: ctor 0x14538C7C0 (default form: ULuauBehavior() 0x1446c0250; ComponentName "ticketManagerSpawner"; binds
// NOTE:   ATicketManager::TicketManagerTestsDelegate) and the test body 0x1453BBE90 (TicketManagerSpawnerComponent.cpp:408..777).
// NOTE:   The @reconstructed marker is removed: the class is not complete. Primary vtable 0x148546318 overrides ULuauBehavior slots
// NOTE:   195 0x1453ae0c0, 199 0x145392fc0, 200 (empty 0x140f9a450), 202 0x1453a5ac0, 203 0x1453a83c0, 204 0x1453a0e80, 206 0x1453b98a0,
// NOTE:   and adds 209 0x1453c3c80 (SpawnTicketManager) / 210 0x1453a40e0 (KillTicketManager). TODO(ida 0x1453ae0c0 / 0x145392fc0 /
// NOTE:   0x1453a5ac0 / 0x1453a83c0 / 0x1453a0e80 / 0x1453b98a0): the ULuauBehavior slot overrides are not declared or reconstructed yet.
// NOTE:   No cooked Blueprint derives from this class (not in cdo_subobjects.json); the ctor creates no default subobjects.
#include "UTicketManagerSpawnerComponent.h"
#include "ATicketManager.h"
#include "AModuleSlot.h"
#include "UTicketHolder.h"
#include "AVRPawn.h"
#include "AVRAIController.h"
#include "AA2GameModeBase.h"
#include "Engine/World.h"

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(STRUCT_OFFSET(UTicketManagerSpawnerComponent, Unknown450) == 0x450, "shipping +0x450 (ctor 0x14538C7C0)");
static_assert(STRUCT_OFFSET(UTicketManagerSpawnerComponent, DefaultTeamColor) == 0x458, "shipping 0x458");
static_assert(STRUCT_OFFSET(UTicketManagerSpawnerComponent, TicketManagerClass) == 0x478, "shipping 0x478");
static_assert(STRUCT_OFFSET(UTicketManagerSpawnerComponent, SpawnedTicketManager) == 0x480, "shipping 0x480");
static_assert(STRUCT_OFFSET(UTicketManagerSpawnerComponent, Unknown488) == 0x488, "shipping +0x488 (ctor 0x14538C7C0)");
static_assert(STRUCT_OFFSET(UTicketManagerSpawnerComponent, Unknown490) == 0x490, "shipping +0x490 (ctor 0x14538C7C0)");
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
