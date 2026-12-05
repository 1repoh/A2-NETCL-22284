// @reconstructed
// NOTE: done: DoMove (impl 0x14536e900). No virtuals file (the ctor isn't in the decomp). Source: Debug/DebugBallPhysics.cpp.
// NOTE: left: the FSafeMoveUtil sweep call (sub_1454C19C0(&SafeMoveUtil, &MoveDelta, &Rotation, true, &Hit, ETeleportType::None))
// NOTE: because FSafeMoveUtil's native methods aren't declared yet (TODO(ida 0x1454c19c0)).
#include "ADebugBallPhysics.h"
#include "Components/SphereComponent.h"

// native thunk 0x145317890, impl 0x14536e900
void ADebugBallPhysics::DoMove()
{
	SetActorLocation(StartLocation, false, nullptr, ETeleportType::None);

	FHitResult Hit;
	const FRotator Rotation = RootComponent ? RootComponent->GetComponentRotation() : FRotator::ZeroRotator;
	// TODO(ida 0x1454c19c0): SafeMoveUtil.<SafeMove>(MoveDelta, Rotation, /*bSweep*/ true, Hit, ETeleportType::None);
	(void)Rotation;

	UE_LOG(LogTemp, Display, TEXT("Did DebugBallPhysics sweep, results:\nTime: %f, Distance: %f, ImpactPoint: %s, ImpactNormal: %s, Location: %s"),
		Hit.Time, Hit.Distance, *Hit.ImpactPoint.ToString(), *Hit.ImpactNormal.ToString(), *Hit.Location.ToString());
}
