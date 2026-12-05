// @reconstructed
// NOTE: Both UFUNCTIONs done. GetCosmeticLoadout's exec thunk dispatches through the IA2CosmeticInterface sub-vtable (+0x2A0? slot 2);
// NOTE:   that body wasn't decompiled, so it returns the reflected CosmeticLoadout (TODO verify). OnStaticMeshBeginOverlap: when
// NOTE:   bCollectedByDisc (+0x2A0) any ADiscEntity collects, else only AVRPawn::GetLocalPlayer(World) (= sub_1454EAD60).
// NOTE: Left: ctor/BeginPlay (no virtuals decomp), the two callees 0x14547AF30 (TimedQuestActor gets the coin) and 0x145485E80.
#include "AA2RedCoinActor.h"
#include "AA2RedCoinTimedQuestActor.h"
#include "ADiscEntity.h"
#include "AVRPawn.h"

// native thunk 0x1452dec70 (IA2CosmeticInterface virtual)
UA2CosmeticLoadout* AA2RedCoinActor::GetCosmeticLoadout()
{
	// TODO(ida): interface slot body not decompiled; reflected CosmeticLoadout assumed.
	return CosmeticLoadout;
}

// native thunk 0x1452f6bd0, impl 0x145471e80
void AA2RedCoinActor::OnStaticMeshBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (TimedQuestActor == nullptr || !IsValid(TimedQuestActor))
	{
		return;
	}

	bool bShouldCollect;
	if (bCollectedByDisc)
	{
		if (OtherActor == nullptr)
		{
			return;
		}
		bShouldCollect = OtherActor->IsA<ADiscEntity>();
	}
	else
	{
		bShouldCollect = OtherActor == AVRPawn::GetLocalPlayer(GetWorld());
	}

	if (bShouldCollect)
	{
		// TODO(ida 0x14547AF30): TimedQuestActor-><coin collected>(this)
		// TODO(ida 0x145485E80): this-><on collected>() (likely hides/destroys the coin)
	}
}
