// @reconstructed
// NOTE: OnGateBoxBeginOverlap done (broadcasts OnGateBoxBeginOverlapPawn for valid AVRPawn overlaps). No virtuals decomp exists,
// NOTE:   so the ctor (GateBoxComponent creation, overlap binding, use of bFireEventOnClientNotServer) and BeginPlay are still TODO.
#include "AA2QuestGateActor.h"
#include "AVRPawn.h"

// native thunk 0x1452f6000, impl 0x14546fff0
void AA2QuestGateActor::OnGateBoxBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (OtherActor != nullptr)
	{
		AVRPawn* Pawn = Cast<AVRPawn>(OtherActor);
		if (Pawn != nullptr && IsValid(Pawn))
		{
			OnGateBoxBeginOverlapPawn.Broadcast(Pawn);
		}
	}
}
