// @reconstructed
// NOTE: Complete except two engine setter identities in the ctor (TODO(ida)). SetActorVisibility/SetActorHiddenInGame combine an
// NOTE:   external "visible" flag (+0x298) with the requested hidden state (+0x299) and (un)register the mesh with the game-object
// NOTE:   scene manager when bCanEverBatch. TryCollectBoost fails when the pawn's boost is already >= 1.0.
#include "ABoostPickup.h"
#include "AVRPawn.h"
#include "UBasicBoostComponent.h"
#include "UA2GameObjectSceneManagerComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/CollisionProfile.h"

// ctor 0x1453d6770 (default ctor)
ABoostPickup::ABoostPickup()
{
	PrimaryActorTick.bCanEverTick = false;
	PrimaryActorTick.bStartWithTickEnabled = false;
	bActorVisible = true;
	bHiddenRequested = true;
	BoostGiven = 1.0f;
	bCanEverBatch = true;
	CooldownDelay = 10.0f;

	mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("CollectableMesh"));
	RootComponent = mesh;
	// TODO(ida 0x1437A72B0): UPrimitiveComponent bool setter called with false on mesh
	// TODO(ida qword_149A00640): collision profile name global (runtime-initialized), NoCollision assumed
	mesh->SetCollisionProfileName(UCollisionProfile::NoCollision_ProfileName, true);
}

// slot 108 AActor::SetActorHiddenInGame, 0x1453f4bb0
void ABoostPickup::SetActorHiddenInGame(bool bNewHidden)
{
	bHiddenRequested = bNewHidden;
	const bool bShouldHide = bNewHidden || !bActorVisible;
	if (IsHidden() != bShouldHide)
	{
		Super::SetActorHiddenInGame(bShouldHide);
		if (bCanEverBatch)
		{
			if (bShouldHide)
			{
				UA2GameObjectSceneManagerComponent::UnregisterGameObjectNoManager(mesh);
			}
			else
			{
				UA2GameObjectSceneManagerComponent::RegisterGameObjectNoManager(mesh, true);
			}
		}
	}
}

// native thunk 0x145318530, impl 0x1453f4c80
void ABoostPickup::SetActorVisibility(const bool bNewVisibility)
{
	bActorVisible = bNewVisibility;
	SetActorHiddenInGame(bHiddenRequested);
}

// native thunk 0x14531a630, impl 0x1454040c0
bool ABoostPickup::TryCollectBoost(AVRPawn* Player)
{
	if (Player->BoostComponent->GetCurrentEnergy() >= 1.0f)
	{
		return false;
	}
	Player->BoostComponent->AddEnergy(BoostGiven, false);
	return true;
}
