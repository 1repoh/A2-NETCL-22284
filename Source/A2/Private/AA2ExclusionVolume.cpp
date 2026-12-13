// @reconstructed
// NOTE: Done: all 10 UFUNCTIONs (GetOverlappingInclusionVolumes = shipping 0x145370de0, HandleEnteringInclusionVolume = 0x145371950).
// NOTE: Done (bin1c): InitializeLevelsArray (0x145375e90): LevelAssets = loaded levels of the streaming levels whose world asset
// NOTE:   name equals a WorldAssets entry's name (case-sensitive) or contains "<name>_LevelInstance". Levels (FName) is not read there.
// NOTE: BeginPlay (slot 114, 0x145362660) / EndPlay (slot 115, 0x14536ecc0) reconstructed from the vtable.
// NOTE: Findings: 0x14379dd40 = UPrimitiveComponent::IsOverlappingActor; Manager vfunc +0x3D8 = SetComponentTickEnabled;
// NOTE: APawn slot 251 = IsLocallyControlled. Needed non-reflected members on UExclusionVolumeManagerComponent (+0xC0/+0xC1/+0xC8/+0xD8).
#include "AA2ExclusionVolume.h"
#include "UExclusionVolumeManagerComponent.h"
#include "Components/SphereComponent.h"
#include "Components/BoxComponent.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"
#include "Engine/Level.h"
#include "Engine/World.h"
#include "Engine/LevelStreaming.h"
#include "AAxGameState.h"

bool AA2ExclusionVolume::IsLevelInOtherVolume(const TArray<AA2ExclusionVolume*>& Volumes, ULevel* Level)
{
	for (AA2ExclusionVolume* Volume : Volumes)
	{
		if (Volume && Volume != this)
		{
			if (!Volume->bIsLevelsArrayInitialized)
			{
				Volume->InitializeLevelsArray();
			}
			if (Volume->LevelAssets.Contains(Level))
			{
				return true;
			}
		}
	}
	return false;
}

void AA2ExclusionVolume::InitializeLevelsArray()
{
	LevelAssets.Empty();
	const TArray<ULevelStreaming*> StreamingLevels = GetWorld()->GetStreamingLevels();
	for (const TSoftObjectPtr<UWorld>& WorldAsset : WorldAssets)
	{
		if (!WorldAsset.Get() && !WorldAsset.IsPending())
		{
			continue;
		}
		for (ULevelStreaming* StreamingLevel : StreamingLevels)
		{
			if (!StreamingLevel->IsValidLowLevel())
			{
				continue;
			}
			const FString StreamingName = StreamingLevel->GetWorldAsset().ToSoftObjectPath().GetAssetName();
			const FString AssetName = WorldAsset.ToSoftObjectPath().GetAssetName();
			bool bMatches = StreamingName.Equals(AssetName, ESearchCase::CaseSensitive);
			if (!bMatches)
			{
				bMatches = StreamingName.Contains(AssetName + FString("_LevelInstance"));
			}
			if (bMatches)
			{
				if (ULevel* LoadedLevel = StreamingLevel->GetLoadedLevel())
				{
					LevelAssets.AddUnique(LoadedLevel);
				}
			}
		}
	}
}

// native thunk 0x1452e3670
// impl 0x145370cd0
TArray<AA2ExclusionVolume*> AA2ExclusionVolume::GetOverlappingExclusionVolumes(APawn* Pawn)
{
	TArray<AA2ExclusionVolume*> Result;
	USphereComponent* PawnSphere = Cast<USphereComponent>(Pawn->GetRootComponent());
	for (AA2ExclusionVolume* Volume : Manager->ExclusionVolumes)
	{
		if (PawnSphere && PawnSphere->IsOverlappingActor(Volume))
		{
			Result.AddUnique(Volume);
		}
	}
	return Result;
}

// native thunk 0x1452e3750
// impl 0x145370de0
TArray<AA2ExclusionVolume*> AA2ExclusionVolume::GetOverlappingInclusionVolumes(APawn* Pawn)
{
	TArray<AA2ExclusionVolume*> Result;
	USphereComponent* PawnSphere = Cast<USphereComponent>(Pawn->GetRootComponent());
	for (AA2ExclusionVolume* Volume : Manager->InclusionVolumes)
	{
		if (PawnSphere && PawnSphere->IsOverlappingActor(Volume))
		{
			Result.AddUnique(Volume);
		}
	}
	return Result;
}

// native thunk 0x1452e3830
// impl 0x145370ef0
TArray<AA2ExclusionVolume*> AA2ExclusionVolume::GetOverlappingVolumes(APawn* Pawn)
{
	TArray<AA2ExclusionVolume*> Volumes = GetOverlappingExclusionVolumes(Pawn);
	Volumes.Append(GetOverlappingInclusionVolumes(Pawn));
	return Volumes;
}

// native thunk 0x1452e3ab0
// impl 0x145371720
void AA2ExclusionVolume::HandleEnteringExclusionVolume(APawn* Pawn)
{
	for (ULevel* Level : LevelAssets)
	{
		Manager->LevelAssetsOnExclusionList.AddUnique(Level);
		Manager->LevelAssetsLeftToInclude.Remove(Level);
		Manager->LevelAssetsLeftToExclude.AddUnique(Level);
	}
	Manager->SetComponentTickEnabled(true);
}

// native thunk 0x1452e3b40
// impl 0x145371950
void AA2ExclusionVolume::HandleEnteringInclusionVolume(APawn* Pawn)
{
	for (ULevel* Level : LevelAssets)
	{
		Manager->LevelAssetsOnExclusionList.Remove(Level);
		Manager->LevelAssetsLeftToExclude.Remove(Level);
		Manager->LevelAssetsLeftToInclude.AddUnique(Level);
	}
	Manager->SetComponentTickEnabled(true);
}

// native thunk 0x1452e3bd0
// impl 0x145371bb0
void AA2ExclusionVolume::HandleExitingExclusionVolume(APawn* Pawn)
{
	const TArray<AA2ExclusionVolume*> OverlappingExclusionVolumes = GetOverlappingExclusionVolumes(Pawn);
	for (ULevel* Level : LevelAssets)
	{
		// Still excluded by another exclusion volume the pawn is in.
		if (IsLevelInOtherVolume(OverlappingExclusionVolumes, Level))
		{
			continue;
		}
		if (!Manager->LevelAssetsOnExclusionList.Contains(Level))
		{
			continue;
		}

		bool bShouldInclude = !Manager->LevelAssetsThatExistOnInclusionVolumes.Contains(Level);
		if (IsLevelInOtherVolume(GetOverlappingInclusionVolumes(Pawn), Level))
		{
			bShouldInclude = true;
		}
		if (bShouldInclude)
		{
			Manager->LevelAssetsOnExclusionList.Remove(Level);
			Manager->LevelAssetsLeftToExclude.Remove(Level);
			Manager->LevelAssetsLeftToInclude.Add(Level);
		}
	}
	Manager->SetComponentTickEnabled(true);
}

// native thunk 0x1452e3c60
// impl 0x145371fc0
void AA2ExclusionVolume::HandleExitingInclusionVolume(APawn* Pawn)
{
	const TArray<AA2ExclusionVolume*> OverlappingInclusionVolumes = GetOverlappingInclusionVolumes(Pawn);
	for (ULevel* Level : LevelAssets)
	{
		// Still included by another inclusion volume the pawn is in.
		if (IsLevelInOtherVolume(OverlappingInclusionVolumes, Level))
		{
			continue;
		}
		if (!Manager->LevelAssetsOnExclusionList.Contains(Level))
		{
			Manager->LevelAssetsOnExclusionList.Add(Level);
			Manager->LevelAssetsLeftToExclude.AddUnique(Level);
			Manager->LevelAssetsLeftToInclude.Remove(Level);
		}
	}
	Manager->SetComponentTickEnabled(true);
}

// native thunk 0x1452e3f30
// impl 0x145374870
void AA2ExclusionVolume::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (Manager && Manager->bWorldReady && !Manager->bInclusionExclusionSystemDisabled && OtherActor && OtherComp)
	{
		APawn* Pawn = Cast<APawn>(OtherActor);
		if (Pawn && Pawn->GetRootComponent() && OtherComp == Pawn->GetRootComponent() && Pawn->IsLocallyControlled())
		{
			if (bIsInclusionVolume)
			{
				HandleEnteringInclusionVolume(Pawn);
			}
			else
			{
				HandleEnteringExclusionVolume(Pawn);
			}
		}
	}
}

// native thunk 0x1452e4190
// impl 0x145374930
void AA2ExclusionVolume::OnOverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (Manager && Manager->bWorldReady && !Manager->bInclusionExclusionSystemDisabled && OtherActor && OtherComp)
	{
		APawn* Pawn = Cast<APawn>(OtherActor);
		if (Pawn && Pawn->GetRootComponent() && OtherComp == Pawn->GetRootComponent() && Pawn->IsLocallyControlled())
		{
			if (bIsInclusionVolume)
			{
				HandleExitingInclusionVolume(Pawn);
			}
			else
			{
				HandleExitingExclusionVolume(Pawn);
			}
		}
	}
}

// native thunk 0x1452e4380
// impl 0x145374e00
void AA2ExclusionVolume::OnWorldReady()
{
	APlayerController* PlayerController = GetWorld()->GetFirstPlayerController();
	if (!PlayerController)
	{
		return;
	}
	if (!bIsLevelsArrayInitialized)
	{
		InitializeLevelsArray();
		bIsLevelsArrayInitialized = true;
	}

	if (bIsInclusionVolume)
	{
		Manager->InclusionVolumes.AddUnique(this);
		for (ULevel* Level : LevelAssets)
		{
			Manager->LevelAssetsThatExistOnInclusionVolumes.Add(Level);
		}

		APawn* Pawn = GetWorld()->GetFirstPlayerController()->GetPawn();
		if (Pawn)
		{
			const TArray<AA2ExclusionVolume*> OverlappingExclusionVolumes = GetOverlappingExclusionVolumes(Pawn);
			const TArray<AA2ExclusionVolume*> OverlappingInclusionVolumes = GetOverlappingInclusionVolumes(Pawn);
			USphereComponent* PawnSphere = Cast<USphereComponent>(Pawn->GetRootComponent());
			if (Manager->bInclusionExclusionSystemDisabled || (PawnSphere && PawnSphere->IsOverlappingActor(this)))
			{
				HandleEnteringInclusionVolume(Pawn);
			}
			else
			{
				for (ULevel* Level : LevelAssets)
				{
					// Shipping also scans OverlappingExclusionVolumes here (initializing their level arrays) but discards the result.
					for (AA2ExclusionVolume* Volume : OverlappingExclusionVolumes)
					{
						if (Volume && Volume != this && !Volume->bIsLevelsArrayInitialized)
						{
							Volume->InitializeLevelsArray();
						}
					}
					if (IsLevelInOtherVolume(OverlappingInclusionVolumes, Level))
					{
						continue;
					}
					Manager->LevelAssetsOnExclusionList.AddUnique(Level);
					Manager->LevelAssetsLeftToInclude.Remove(Level);
					Manager->LevelAssetsLeftToExclude.AddUnique(Level);
				}
			}
		}
		Manager->SetComponentTickEnabled(true);
	}
	else
	{
		Manager->ExclusionVolumes.AddUnique(this);
		APawn* Pawn = GetWorld()->GetFirstPlayerController()->GetPawn();
		if (Pawn)
		{
			USphereComponent* PawnSphere = Cast<USphereComponent>(Pawn->GetRootComponent());
			if (!Manager->bInclusionExclusionSystemDisabled && PawnSphere && PawnSphere->IsOverlappingActor(this))
			{
				HandleEnteringExclusionVolume(Pawn);
			}
		}
	}
}

// 0x14535d4a0
AA2ExclusionVolume::AA2ExclusionVolume()
{
	PrimaryActorTick.bCanEverTick = false; // +0x3A &= ~6
	PrimaryActorTick.bStartWithTickEnabled = false;
	Root = CreateDefaultSubobject<USceneComponent>(TEXT("DefaultSceneRoot")); // +0x2B0
	SetRootComponent(Root);
	RootComponent->SetMobility(EComponentMobility::Static); // vtable +0x5A8
	Bounds = CreateDefaultSubobject<UBoxComponent>(TEXT("Exclusion Bounds")); // +0x2C0
	Bounds->SetMobility(EComponentMobility::Static);
	Bounds->SetupAttachment(Root);
	Bounds->SetCollisionEnabled(ECollisionEnabled::QueryOnly); // vtable +0x730
	Bounds->ShapeColor = FColor(0x1A, 0xBC, 0x9C, 0xFF);    // +0x520 = 0xFF1ABC9C
	Bounds->SetLineThickness(15.f);                          // 0x1437ee970
	Bounds->SetCollisionProfileName(FName(TEXT("OverlapOnlyPawn")), true);
	Bounds->SetHiddenInGame(true);
	Bounds->SetGenerateOverlapEvents(true);
	bGenerateOverlapEventsDuringLevelStreaming = true; // AActor byte +0x62 |= 0x40 (bit identified by position)
	Bounds->OnComponentBeginOverlap.AddDynamic(this, &AA2ExclusionVolume::OnOverlapBegin);
	Bounds->OnComponentEndOverlap.AddDynamic(this, &AA2ExclusionVolume::OnOverlapEnd);
}

// slot 114, 0x145362660: Super, hidden in game (vtable slot 108); the manager is the AAxGameState's ExclusionVolumeManagerComponent
// (+0x360, via 0x1453ea5d0 / 0x1453ea4d0). Without a first player controller with a pawn the manager stops ticking (bCanEverTick
// cleared, SetComponentTickEnabled(false)). OnWorldReady runs now if the manager is ready, otherwise when it broadcasts OnWorldReady.
void AA2ExclusionVolume::BeginPlay()
{
	Super::BeginPlay();
	SetActorHiddenInGame(true);
	AAxGameState* GameState = GetWorld() != nullptr ? Cast<AAxGameState>(GetWorld()->GetGameState()) : nullptr;
	if (GameState == nullptr || GameState->ExclusionVolumeManagerComponent == nullptr)
	{
		return;
	}
	Manager = GameState->ExclusionVolumeManagerComponent; // +0x2B8
	UWorld* World = GetWorld();
	APlayerController* FirstPlayerController = World != nullptr ? World->GetFirstPlayerController() : nullptr; // 0x14403b600
	if (FirstPlayerController == nullptr || FirstPlayerController->GetPawn() == nullptr) // +0x2D8
	{
		Manager->PrimaryComponentTick.bCanEverTick = false; // +0x42 &= ~2
		Manager->SetComponentTickEnabled(false);
	}
	if (Manager->bWorldReady) // +0xC1
	{
		OnWorldReady();
	}
	else
	{
		Manager->OnWorldReady.AddDynamic(this, &AA2ExclusionVolume::OnWorldReady); // +0xA8
	}
}

// slot 115, 0x14536ecc0: LevelAssets (+0x2D8) emptied, then the base EndPlay.
void AA2ExclusionVolume::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	LevelAssets.Empty();
	Super::EndPlay(EndPlayReason);
}
