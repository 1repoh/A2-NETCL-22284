// @reconstructed
// NOTE: Complete: ctor (0x1453d6c40, default ctor), all 4 UFUNCTIONs: Client_OnBallSpawned_Implementation (vtable slot 227,
// NOTE:   0x1453e37a0), DeactivateBall (0x1453e78e0), ResetBallToTee (0x1453f41d0, also inlined by AGolfHole),
// NOTE:   SetEnableArrowIndicator (inlined in thunk 0x145327be0). BeginPlay / PostInitializeComponents are Super jump thunks.
// NOTE: Findings: 0x14351e670 = AActor::SetRootComponent; 0x1437f3690 = USceneComponent::SetupAttachment;
// NOTE:   0x143abc570 = UWorld::SpawnActor(UClass*, const FVector*, const FRotator*, const FActorSpawnParameters&);
// NOTE:   0x145316850 / 0x1453167c0 = ADiscEntity BlueprintImplementableEvent callers SetVisibilityOfDiscComponents / SetEnableHUDIndicator.
#include "AGolfTee.h"
#include "ADiscEntity.h"
#include "UPhysicalComponent.h"
#include "Components/SceneComponent.h"
#include "Engine/World.h"

// shipping 0x1453d6c40 (default ctor)
AGolfTee::AGolfTee()
{
	PrimaryActorTick.bCanEverTick = false;
	BallType = nullptr;

	USceneComponent* Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);

	BallSpawnPoint = CreateDefaultSubobject<USceneComponent>(TEXT("Ball Spawn Point"));
	BallSpawnPoint->SetupAttachment(Root);

	physicalComponent = CreateDefaultSubobject<UPhysicalComponent>(TEXT("Physical"));
	physicalComponent->SetupAttachment(Root);
}

// vtable slot 227, shipping 0x1453e37a0
void AGolfTee::Client_OnBallSpawned_Implementation(ADiscEntity* NewBall)
{
	if (Ball)
	{
		Ball->Destroy();
	}
	Ball = NewBall;
	if (NewBall)
	{
		NewBall->SetEnableHUDIndicator(true);
	}
}

// native thunk 0x145326780, impl 0x1453e78e0
void AGolfTee::DeactivateBall()
{
	if (Ball)
	{
		Ball->Destroy();
		OnTeeDeactivated.Broadcast(this);
	}
}

// native thunk 0x145327a10, impl 0x1453f41d0
void AGolfTee::ResetBallToTee()
{
	if (Ball)
	{
		Ball->Destroy();
		OnTeeDeactivated.Broadcast(this);
	}

	const FVector SpawnLocation = BallSpawnPoint->GetComponentLocation();
	FActorSpawnParameters SpawnParams;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	Ball = GetWorld()->SpawnActor<ADiscEntity>(BallType, SpawnLocation, FRotator::ZeroRotator, SpawnParams);
	if (Ball)
	{
		Ball->SpawnerIndex = 0;
		Ball->SetVelocity(FVector::ZeroVector);
		Ball->SetVisibilityOfDiscComponents(false);
		Ball->SetEnableHUDIndicator(true);
		OnTeeActivated.Broadcast(this);
	}
}

// native thunk 0x145327be0 (body inlined)
void AGolfTee::SetEnableArrowIndicator(bool Active)
{
	OnSetArrowVisible.Broadcast(Active);
}
