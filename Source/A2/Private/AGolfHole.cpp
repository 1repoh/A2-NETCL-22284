// @reconstructed
// NOTE: done: ctor (0x1453d6ac0), PostInitializeComponents (slot 164, 0x1453f1f90), all 12 UFUNCTIONs.
// NOTE: DeactivateHole (0x1453e7990) and ResetBallToTee (0x1453f41d0) inline AGolfTee::DeactivateBall / AGolfTee::ResetBallToTee
// NOTE: on StartingTee; written here as calls. SetEnableCupHUDIndicator is empty in shipping.
// NOTE: Increment/DecrementPlayerCount on clients only do Cast<AVRPawn>(GEngine->GetFirstLocalPlayerController(World)->GetPawn())
// NOTE: and discard it (the shipping code tail-calls AVRPawn::StaticClass); whatever used the pawn was compiled out.
// NOTE: uncertain: the sparse-delegate binds (0x145361c20, 0x14134fcf0) could be AddDynamic or AddUniqueDynamic.
#include "AGolfHole.h"
#include "AGolfCup.h"
#include "AGolfTee.h"
#include "AVRPawn.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/Engine.h"
#include "GameFramework/PlayerController.h"

// ctor 0x1453d6ac0
AGolfHole::AGolfHole(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	PrimaryActorTick.bCanEverTick = false;
	PrimaryActorTick.bStartWithTickEnabled = false;
	CompletedScore = -1;
	ParScore = 3;
	PlayerCount = 0;

	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	StartPlayingTrigger = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Starter Playing Trigger"));
	StartPlayingTrigger->SetupAttachment(RootComponent);
	StartPlayingTrigger->SetCollisionProfileName(FName(TEXT("OverlapOnlyPawn")), true);
}

// slot 164, 0x1453f1f90
void AGolfHole::PostInitializeComponents()
{
	Super::PostInitializeComponents();
	if (StartPlayingTrigger)
	{
		StartPlayingTrigger->OnComponentBeginOverlap.AddDynamic(this, &AGolfHole::OnStartPlayingTriggerBeginOverlap);
	}
}

// native thunk 0x145326660, impl 0x1453e37f0
void AGolfHole::CompletedHole(int32 NewScore)
{
	CompletedScore = NewScore;
	DeactivateHole();
}

// native thunk 0x1453267a0, impl 0x1453e7990
void AGolfHole::DeactivateHole()
{
	StartingTee->DeactivateBall();
	for (AGolfCup* Cup : EndingCups)
	{
		Cup->OutlineMesh->SetHiddenInGame(true, true);
	}
}

// native thunk 0x1453267c0, impl 0x1453e7a10
void AGolfHole::DecrementPlayerCount()
{
	if (GetLocalRole() == ROLE_Authority)
	{
		if (PlayerCount > 0)
		{
			--PlayerCount;
		}
		OnPlayerCountChanged();
	}
	else if (APlayerController* PC = GEngine->GetFirstLocalPlayerController(GetWorld()))
	{
		if (PC->GetPawn())
		{
			Cast<AVRPawn>(PC->GetPawn()); // result unused in shipping
		}
	}
}

// native thunk 0x145326b00, impl 0x1453ed3a0
void AGolfHole::IncrementPlayerCount()
{
	if (GetLocalRole() == ROLE_Authority)
	{
		++PlayerCount;
		OnPlayerCountChanged();
	}
	else if (APlayerController* PC = GEngine->GetFirstLocalPlayerController(GetWorld()))
	{
		if (PC->GetPawn())
		{
			Cast<AVRPawn>(PC->GetPawn()); // result unused in shipping
		}
	}
}

// native thunk 0x145327070, impl 0x1453f0d40 (inlined DecrementPlayerCount authority path)
void AGolfHole::OnPawnEndPlay(AActor* Actor, EEndPlayReason::Type EndPlayReason)
{
	if (GetLocalRole() == ROLE_Authority)
	{
		if (PlayerCount > 0)
		{
			--PlayerCount;
		}
		OnPlayerCountChanged();
	}
}

// native thunk 0x145327140, impl 0x1453f0eb0
void AGolfHole::OnPlayerCountChanged()
{
	const bool bHasPlayers = PlayerCount > 0;
	for (AGolfCup* Cup : EndingCups)
	{
		if (bHasPlayers)
		{
			Cup->NormalVisual->SetHiddenInGame(false, true);
			Cup->HiddenVisual->SetHiddenInGame(bHasPlayers, true);
		}
	}
}

// native thunk 0x145327210, impl 0x1453f1490
void AGolfHole::OnStartPlayingTriggerBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (Cast<AVRPawn>(OtherActor) && StartingTee)
	{
		StartingTee->ResetBallToTee();
	}
}

// native thunk 0x1453279f0 (calls 0x1453f41d0 = AGolfTee::ResetBallToTee body on StartingTee)
void AGolfHole::ResetBallToTee()
{
	StartingTee->ResetBallToTee();
}

// native thunk 0x145327ac0, impl 0x1453f4ca0
void AGolfHole::SetCupOutlineVisibility(bool Show)
{
	for (AGolfCup* Cup : EndingCups)
	{
		Cup->OutlineMesh->SetHiddenInGame(!Show, true);
	}
}

// native thunk 0x145327d10 (empty body in shipping)
void AGolfHole::SetEnableCupHUDIndicator(bool Enable)
{
}

// native thunk 0x145327ff0, impl 0x1453f8790
void AGolfHole::StartListenToEndPlay(AVRPawn* Pawn)
{
	Pawn->OnEndPlay.AddDynamic(this, &AGolfHole::OnPawnEndPlay);
}

// native thunk 0x145328080, impl 0x1453f8910
void AGolfHole::StopListenToEndPlay(AVRPawn* Pawn)
{
	Pawn->OnEndPlay.RemoveDynamic(this, &AGolfHole::OnPawnEndPlay);
}
