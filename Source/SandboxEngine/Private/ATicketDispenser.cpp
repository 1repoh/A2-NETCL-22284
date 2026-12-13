// @reconstructed
// NOTE: Done: Tick (slot 158, 0x14472b760). No native UFUNCTIONs.
#include "ATicketDispenser.h"
#include "Components/StaticMeshComponent.h"

// slot 158, 0x14472b760: spins the ticket visual while rotateTicket is set. Shipping does not call AActor::Tick.
void ATicketDispenser::Tick(float DeltaSeconds)
{
	if (TicketVisual == nullptr || !rotateTicket) // +0x2D0, +0x2C8
	{
		return;
	}
	// Both rotator reads go through the component's cached quat -> rotator conversion (+0x1C0 cache, 0x1440cfa20).
	FRotator Target = TicketVisual->GetComponentRotation();
	Target.Yaw += DeltaSeconds * 3500.0f;
	const FRotator Current = TicketVisual->GetComponentRotation();
	const FRotator NewRotation = FMath::RInterpTo(Current, Target, DeltaSeconds, 2.0f); // UKismetMathLibrary::RInterpTo body
	TicketVisual->SetWorldRotation(NewRotation, false, nullptr, ETeleportType::None);  // 0x1437f3360
}

// ctor 0x144716960 (shipping; AActor() first). Interface vptrs / TSet at +0x310.. are native.
ATicketDispenser::ATicketDispenser()
{
	PrimaryActorTick.bCanEverTick = true; // byte +0x3A |= 2
}
