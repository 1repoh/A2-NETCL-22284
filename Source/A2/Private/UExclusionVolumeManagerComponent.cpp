// @reconstructed
// NOTE: Complete (original file A2\Private\Game\Subsystems\ExclusionVolumeManagerComponent.cpp): ctor 0x1453d7ff0, BeginPlay
// NOTE:   (slot 118), EndPlay (slot 119), TickComponent (slot 121), EnableInclusionExclusionSystem 0x1453e7db0, ProcessLevel 0x1453f1a40,
// NOTE:   ProcessLevelList 0x1453ee9b0, ProcessVistaLevels 0x1453f5d80, ProcessVistaLevelsExceptClosest 0x1453f5990 (sort 0x1453d1830,
// NOTE:   predicate 0x14539a200). Vtable 0x1484e0110 differs from UActorComponent only in 0, 118, 119, 121 and 149 (dtor thunk).
// NOTE: The ProcessLevel / ProcessVistaLevels* names are descriptive (no strings in the binary).
#include "UExclusionVolumeManagerComponent.h"
#include "AA2ExclusionVolume.h"
#include "ALevelEditorPawn.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/Level.h"
#include "Engine/LevelStreaming.h"
#include "Engine/StaticMeshActor.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "TimerManager.h"

// 0x1453d7ff0 (default ctor)
UExclusionVolumeManagerComponent::UExclusionVolumeManagerComponent()
{
	PrimaryComponentTick.bCanEverTick = true;          // byte +0x42 |= 6
	PrimaryComponentTick.bStartWithTickEnabled = true;
	MaxActorsPerTick = 50;                             // +0xF0
	SetTickGroup(TG_PostUpdateWork);                   // 0x143729730(this, 5)
}

// slot 118, 0x1453de980
void UExclusionVolumeManagerComponent::BeginPlay()
{
	Super::BeginPlay();
	MaxActorsPerTick = 50;
	if (GameStateRef == nullptr)
	{
		if (AAxGameState* OwnerGameState = Cast<AAxGameState>(GetOwner())) // +0x98, exact IsA
		{
			GameStateRef = OwnerGameState;
		}
	}
}

// slot 119, 0x1453e85a0
void UExclusionVolumeManagerComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
	FTimerManager& TimerManager = GetWorld()->GetTimerManager(); // 0x14403cd20
	if (TimerManager.TimerExists(UnknownTimerHandle))          // 0x143fc0870
	{
		TimerManager.ClearTimer(UnknownTimerHandle);           // 0x143fcbfb0
	}
	UnknownTimerHandle.Invalidate();
}

// 0x1453f1a40
void UExclusionVolumeManagerComponent::ProcessLevel(ULevel* Level, bool bInclude)
{
	++LevelProcessCounter;
	LastLevelProcessed = Level;
	bLastLevelIncluding = bInclude;
	for (int32 Step = 0; Step <= MaxActorsPerTick; )
	{
		const int32 Index = Step + CurrentActorIndex;
		if (Index >= Level->Actors.Num()) // ULevel +0xA0/+0xA8
		{
			// level finished: drop it from its pending list (0x1411f7970 = TArray::Remove)
			(bInclude ? LevelAssetsLeftToInclude : LevelAssetsLeftToExclude).Remove(Level);
			break;
		}
		if (AActor* Actor = Level->Actors[Index])
		{
			TInlineComponentArray<UStaticMeshComponent*> MeshComponents; // inline 24
			Actor->GetComponents(MeshComponents);
			for (UStaticMeshComponent* MeshComponent : MeshComponents)
			{
				if (MeshComponent != nullptr)
				{
					MeshComponent->SetHiddenInGame(!bInclude, true);
				}
			}
			++ActorsProcessedThisTick;
		}
		if (ActorsProcessedThisTick >= MaxActorsPerTick)
		{
			// budget used up: resume later (shipping advances by max(Step, 1), so the last actor is re-processed when Step > 0)
			CurrentActorIndex += FMath::Max(Step, 1);
			return;
		}
		++Step;
	}
	LastLevelProcessed = nullptr;
	CurrentActorIndex = 0;
}

// 0x1453ee9b0 (ProcessLevel inlined; the list is taken by value)
void UExclusionVolumeManagerComponent::ProcessLevelList(TArray<ULevel*> Levels, bool bInclude)
{
	for (ULevel* Level : Levels)
	{
		if (Level != nullptr)
		{
			ProcessLevel(Level, bInclude);
		}
		if (ActorsProcessedThisTick >= MaxActorsPerTick)
		{
			break;
		}
	}
}

// shared by 0x1453f5d80 / 0x1453f5990: FString::Find(..., ESearchCase::CaseSensitive, ESearchDir::FromStart) != INDEX_NONE
static bool IsVistaStreamingLevel(const ULevelStreaming* StreamingLevel)
{
	return StreamingLevel->GetWorldAssetPackageName().Contains(TEXT("TKB_Vista"), ESearchCase::CaseSensitive)
		|| StreamingLevel->GetWorldAssetPackageName().Contains(TEXT("CLB_Vista"), ESearchCase::CaseSensitive)
		|| StreamingLevel->GetWorldAssetPackageName().Contains(TEXT("PKR_Vista"), ESearchCase::CaseSensitive);
}

// 0x1453f5d80
void UExclusionVolumeManagerComponent::ProcessVistaLevels(bool bInclude)
{
	for (ULevelStreaming* StreamingLevel : GetWorld()->GetStreamingLevels()) // UWorld +0x88
	{
		if (StreamingLevel == nullptr || !IsVistaStreamingLevel(StreamingLevel))
		{
			continue;
		}
		ULevel* Level = StreamingLevel->GetLoadedLevel(); // +0x158
		if (Level != nullptr)
		{
			LevelAssetsLeftToInclude.Remove(Level);
			LevelAssetsLeftToExclude.Remove(Level);
			ProcessLevel(Level, bInclude);
		}
	}
}

// predicate 0x14539a200: distance from Location to the level's LAST AStaticMeshActor (1e6 when none)
static float VistaLevelDistance(const ULevel* Level, const FVector& Location)
{
	const AActor* MeshActor = nullptr;
	for (AActor* Actor : Level->Actors)
	{
		if (Cast<AStaticMeshActor>(Actor) != nullptr) // shipping dereferences the entry without a null check
		{
			MeshActor = Actor;
		}
	}
	return MeshActor != nullptr ? (float)FVector::Dist(Location, MeshActor->GetActorLocation()) : 1000000.0f;
}

// 0x1453f5990
void UExclusionVolumeManagerComponent::ProcessVistaLevelsExceptClosest(bool bInclude, FVector Location)
{
	TArray<ULevel*> VistaLevels;
	for (ULevelStreaming* StreamingLevel : GetWorld()->GetStreamingLevels())
	{
		if (StreamingLevel == nullptr || !IsVistaStreamingLevel(StreamingLevel))
		{
			continue;
		}
		ULevel* Level = StreamingLevel->GetLoadedLevel();
		if (Level != nullptr)
		{
			LevelAssetsLeftToInclude.Remove(Level);
			LevelAssetsLeftToExclude.Remove(Level);
			VistaLevels.AddUnique(Level);
		}
	}
	// 0x1453d1830 = Algo::Sort (introsort), closest first
	VistaLevels.Sort([&Location](const ULevel& A, const ULevel& B)
	{
		return VistaLevelDistance(&B, Location) > VistaLevelDistance(&A, Location);
	});
	for (int32 Index = 1; Index < VistaLevels.Num(); ++Index) // the closest vista (index 0) is left untouched
	{
		ProcessLevel(VistaLevels[Index], bInclude);
	}
}

// 0x1453e7db0
void UExclusionVolumeManagerComponent::EnableInclusionExclusionSystem(bool bEnable)
{
	APlayerController* PlayerController = GetWorld()->GetFirstPlayerController(); // 0x14403b600
	APawn* Pawn = PlayerController != nullptr ? PlayerController->GetPawn() : nullptr; // +0x2D8
	if (Pawn == nullptr)
	{
		UE_LOG(LogTemp, Error, TEXT("UExclusionVolumeManagerComponent::EnableInclusionExclusionSystem can't find a local pawn. Early outing..."));
		return;
	}
	if (!bEnable)
	{
		bInclusionExclusionSystemDisabled = false;
		for (AA2ExclusionVolume* Volume : ExclusionVolumes)
		{
			Volume->HandleExitingExclusionVolume(Pawn);
		}
		for (AA2ExclusionVolume* Volume : InclusionVolumes)
		{
			Volume->HandleEnteringInclusionVolume(Pawn);
		}
		ProcessVistaLevels(false);
		bInclusionExclusionSystemDisabled = true;
	}
	else
	{
		bInclusionExclusionSystemDisabled = false;
		for (AA2ExclusionVolume* Volume : ExclusionVolumes)
		{
			Volume->HandleExitingExclusionVolume(Pawn);
		}
		for (AA2ExclusionVolume* Volume : InclusionVolumes)
		{
			Volume->HandleExitingInclusionVolume(Pawn);
		}
		for (AA2ExclusionVolume* Volume : ExclusionVolumes)
		{
			if (Pawn->IsOverlappingActor(Volume))
			{
				Volume->HandleEnteringExclusionVolume(Pawn);
			}
		}
		for (AA2ExclusionVolume* Volume : InclusionVolumes)
		{
			if (Pawn->IsOverlappingActor(Volume))
			{
				Volume->HandleEnteringInclusionVolume(Pawn);
			}
		}
		ProcessVistaLevelsExceptClosest(true, Pawn->GetActorLocation());
		SetComponentTickEnabled(true); // vtable +0x3D8
	}
}

// slot 121, 0x1453fc5a0
void UExclusionVolumeManagerComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	if (!bWorldReady) // +0xC1
	{
		if (++ReadyCheckFrameCounter < 360)
		{
			return;
		}
		ReadyCheckFrameCounter = 0;
		UWorld* World = GetWorld();
		// wait until every streaming level that should be loaded is loaded, and every one that should be visible is visible
		for (ULevelStreaming* StreamingLevel : World->GetStreamingLevels())
		{
			if (StreamingLevel->ShouldBeLoaded() && StreamingLevel->GetLoadedLevel() == nullptr) // slot 94, +0x158
			{
				return;
			}
			if (StreamingLevel->ShouldBeVisible() && !StreamingLevel->IsLevelVisible()) // slot 95, 0x143aaed00
			{
				return;
			}
		}
		APlayerController* PlayerController = GetWorld()->GetFirstPlayerController();
		if (PlayerController != nullptr)
		{
			if (!bInclusionExclusionSystemDisabled)
			{
				if (APawn* Pawn = PlayerController->GetPawn())
				{
					if (Cast<ALevelEditorPawn>(Pawn) != nullptr)
					{
						ProcessVistaLevels(false);
					}
					else
					{
						ProcessVistaLevelsExceptClosest(true, Pawn->GetActorLocation());
					}
				}
			}
			bWorldReady = true;
			OnWorldReady.Broadcast();                 // +0xA8
			GameStateRef->OnWorldReady.Broadcast();   // game state +0x2F8 (no null check in shipping)
		}
	}

	ActorsProcessedThisTick = 0;
	if (LastLevelProcessed != nullptr)
	{
		ProcessLevel(LastLevelProcessed, bLastLevelIncluding);
		if (ActorsProcessedThisTick >= MaxActorsPerTick)
		{
			return;
		}
	}
	if (LevelAssetsLeftToExclude.Num() != 0)
	{
		ProcessLevelList(TArray<ULevel*>(LevelAssetsLeftToExclude), false);
		if (ActorsProcessedThisTick >= MaxActorsPerTick)
		{
			return;
		}
	}
	if (LevelAssetsLeftToInclude.Num() != 0)
	{
		ProcessLevelList(TArray<ULevel*>(LevelAssetsLeftToInclude), true);
	}
	if (LevelAssetsLeftToInclude.Num() == 0)
	{
		bShouldBeIncludingLevels = false;
	}
	if (LevelAssetsLeftToExclude.Num() == 0 && LevelAssetsLeftToInclude.Num() == 0)
	{
		SetComponentTickEnabled(false);
	}
}
