// @reconstructed
// NOTE: done: DoMove (impl 0x14536e900). No virtuals file (the ctor isn't in the decomp). Source: Debug/DebugBallPhysics.cpp.
// NOTE: the sweep goes through FSafeMoveUtil::SafeMoveUpdatedComponent (FRotator overload 0x1454c19c0).
#include "ADebugBallPhysics.h"
#include "Components/SphereComponent.h"
#include "TimerManager.h"
#include "Engine/World.h"

// native thunk 0x145317890, impl 0x14536e900
void ADebugBallPhysics::DoMove()
{
	SetActorLocation(StartLocation, false, nullptr, ETeleportType::None);

	FHitResult Hit;
	const FRotator Rotation = RootComponent ? RootComponent->GetComponentRotation() : FRotator::ZeroRotator;
	SafeMoveUtil.SafeMoveUpdatedComponent(MoveDelta, Rotation, true, Hit, ETeleportType::None); // +0x2B8, 0x1454c19c0

	UE_LOG(LogTemp, Display, TEXT("Did DebugBallPhysics sweep, results:\nTime: %f, Distance: %f, ImpactPoint: %s, ImpactNormal: %s, Location: %s"),
		Hit.Time, Hit.Distance, *Hit.ImpactPoint.ToString(), *Hit.ImpactNormal.ToString(), *Hit.Location.ToString());
}

// 0x14535dbb0
ADebugBallPhysics::ADebugBallPhysics()
{
	MoveDelta = FVector::ZeroVector;      // +0x298
	StartLocation = FVector::ZeroVector;  // +0x2D0
	PrimaryActorTick.bCanEverTick = false; // +0x3A &= ~2
	SphereComponent = CreateDefaultSubobject<USphereComponent>(TEXT("SphereComponent")); // +0x2B0
	SetRootComponent(SphereComponent);
}

// slot 114, 0x145362aa0: Super; the start location is the current one, the move helper drives the sphere (Init 0x1454c9350, flags 0),
// and DoMove repeats every 2.5 s (looping timer, no first delay override; the handle is a local in shipping).
void ADebugBallPhysics::BeginPlay()
{
	Super::BeginPlay();
	StartLocation = GetActorLocation(); // +0x2D0
	SafeMoveUtil.Init(MOVECOMP_NoFlags, SphereComponent); // +0x2B8, +0x2B0
	FTimerHandle TimerHandle;
	GetWorldTimerManager().SetTimer(TimerHandle, FTimerDelegate::CreateUObject(this, &ADebugBallPhysics::DoMove), 2.5f, true, -1.0f);
}
