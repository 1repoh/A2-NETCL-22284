// @reconstructed
// NOTE: Done: ctor (0x1453d6850), BeginPlay (0x1453dd750), all 7 UFUNCTIONs.
// NOTE: Findings: 0x1453e7990 = AGolfHole::DeactivateHole; 0x1453f0eb0 = AGolfHole::OnPlayerCountChanged;
// NOTE: 0x1453f41d0 = AGolfTee::ResetBallToTee; AGolfHole::DecrementPlayerCount/IncrementPlayerCount are inlined in
// NOTE: ReceiveTeeActivated; ReceiveBallInCup (0x1453f2910) has the same body as ActivateNextHole (0x1453dbb20).
#include "AGolfCourse.h"
#include "AGolfHole.h"
#include "AGolfTee.h"
#include "AGolfCup.h"
#include "AVRPawn.h"
#include "Components/StaticMeshComponent.h"

AGolfCourse::AGolfCourse()
{
	PrimaryActorTick.bCanEverTick = false;
	CurrentHoleIndex = -1;
}

void AGolfCourse::BeginPlay()
{
	Super::BeginPlay();
	for (AGolfHole* Hole : GolfHoles)
	{
		if (!Hole->StartingTee)
		{
			continue;
		}
		TeeToHole.Add(Hole->StartingTee, Hole);
		Hole->StartingTee->OnTeeActivated.AddDynamic(this, &AGolfCourse::ReceiveTeeActivated);
		for (AGolfCup* Cup : Hole->EndingCups)
		{
			Cup->OutlineMesh->SetHiddenInGame(true, true);
		}
		for (AGolfCup* Cup : Hole->EndingCups)
		{
			Cup->OnBallInCup.AddDynamic(this, &AGolfCourse::ReceiveBallInCup);
		}
	}
}

// native thunk 0x1453224d0
// impl 0x1453dbb20
void AGolfCourse::ActivateNextHole(int32 LastScore)
{
	if (GolfHoles.IsValidIndex(CurrentHoleIndex))
	{
		AGolfHole* Hole = GolfHoles[CurrentHoleIndex];
		Hole->CompletedScore = LastScore;
		Hole->DeactivateHole();
	}
	const int32 NextHoleIndex = CurrentHoleIndex + 1;
	if (NextHoleIndex >= 0)
	{
		if (NextHoleIndex < GolfHoles.Num())
		{
			GolfHoles[NextHoleIndex]->StartingTee->ResetBallToTee();
		}
		else if (GolfHoles.IsValidIndex(CurrentHoleIndex))
		{
			GolfHoles[CurrentHoleIndex]->DecrementPlayerCount();
			CurrentHoleIndex = -1;
			ClientMode = GOLF_Inactive;
		}
	}
}

// native thunk 0x1453232d0
// impl 0x1453f2910 (same body as ActivateNextHole)
void AGolfCourse::ReceiveBallInCup(AGolfCup* Cup, int32 Score)
{
	ActivateNextHole(Score);
}

// native thunk 0x1453233a0
// impl 0x1453f2bf0
void AGolfCourse::ReceiveHeartBallDestroyed(AVRPawn* OwningPawn)
{
	ClientMode = GOLF_Inactive;
}

// native thunk 0x145323430
// impl 0x1453f2c20
void AGolfCourse::ReceiveTeeActivated(AGolfTee* Tee)
{
	ClientMode = GOLF_Playing;
	for (AGolfHole* Hole : GolfHoles)
	{
		if (Hole->StartingTee)
		{
			Hole->StartingTee->SetActorHiddenInGame(false);
		}
	}

	int32 NewHoleIndex = CurrentHoleIndex + 1;
	for (int32 Index = 0; Index < GolfHoles.Num(); ++Index)
	{
		if (GolfHoles[Index]->StartingTee && GolfHoles[Index]->StartingTee == Tee)
		{
			NewHoleIndex = Index;
			break;
		}
	}

	if (CurrentHoleIndex != NewHoleIndex && GolfHoles.IsValidIndex(CurrentHoleIndex))
	{
		GolfHoles[CurrentHoleIndex]->DeactivateHole();
		for (AGolfCup* Cup : GolfHoles[CurrentHoleIndex]->EndingCups)
		{
			Cup->OutlineMesh->SetHiddenInGame(true, true);
		}
		GolfHoles[CurrentHoleIndex]->DecrementPlayerCount();
	}

	if (!GolfHoles.IsValidIndex(NewHoleIndex))
	{
		CurrentHoleIndex = -1;
		return;
	}
	AGolfHole* NewHole = GolfHoles[NewHoleIndex];
	if (NewHole->StartingTee)
	{
		if (CurrentHoleIndex != NewHoleIndex)
		{
			NewHole->IncrementPlayerCount();
		}
		for (AGolfCup* Cup : NewHole->EndingCups)
		{
			Cup->OutlineMesh->SetHiddenInGame(false, true);
		}
	}
	CurrentHoleIndex = NewHoleIndex;
}

// native thunk 0x1453235c0
// impl 0x1453f4160
void AGolfCourse::ResetBallToTee(int32 HoleIndex)
{
	if (GolfHoles.IsValidIndex(HoleIndex))
	{
		GolfHoles[HoleIndex]->StartingTee->ResetBallToTee();
		GolfHoles[HoleIndex]->SetCupOutlineVisibility(true);
	}
}

// native thunk 0x145323cd0
// impl 0x1453f66a0
void AGolfCourse::ShowAllCups()
{
	for (AGolfHole* Hole : GolfHoles)
	{
		for (AGolfCup* Cup : Hole->EndingCups)
		{
			Cup->NormalVisual->SetHiddenInGame(false, true);
			Cup->HiddenVisual->SetHiddenInGame(true, true);
		}
	}
}

// native thunk 0x145323cf0
// impl 0x1453f6750
void AGolfCourse::ShowAllTees()
{
	for (AGolfHole* Hole : GolfHoles)
	{
		if (Hole->StartingTee)
		{
			Hole->StartingTee->SetActorHiddenInGame(false);
		}
	}
}
