// @reconstructed
// NOTE: done: CheckOverlappingComponents (impl 0x145397fa0), OnOverlapBegin (0x1453b0850), OnOverlapEnd (0x1453b0ab0).
// NOTE: left: ApplyEffect (0x145390910) and RemoveEffect (0x1453ca5a0), plus ctor/virtuals (no virtuals file).
// NOTE: Shipping calls GetWorld() in each handler and discards the result (probably an inlined, unused check).
#include "UEffectVolume.h"
#include "AVRPawn.h"

static bool IsLocallyRelevantPawn(const AActor* Actor)
{
	if (const AVRPawn* Pawn = Cast<AVRPawn>(Actor))
	{
		const ENetRole Role = Pawn->GetLocalRole();
		return Role == ROLE_AutonomousProxy || Role == ROLE_Authority;
	}
	return false;
}

// native thunk 0x14531df30
void UEffectVolume::CheckOverlappingComponents()
{
	TArray<AActor*> OverlappingActors;
	GetOwner()->GetOverlappingActors(OverlappingActors);

	for (AActor* Actor : OverlappingActors)
	{
		if (Actor && IsLocallyRelevantPawn(Actor))
		{
			if (TeamIndexFilter == -1 || Cast<AVRPawn>(Actor)->GetPawnTeamIndex() == TeamIndexFilter)
			{
				if (!bEffectApplied)
				{
					ApplyEffect();
				}
				return;
			}
			break;
		}
	}

	if (bEffectApplied)
	{
		RemoveEffect();
	}
}

// native thunk 0x14531efd0
void UEffectVolume::OnOverlapBegin(AActor* OverlappedActor, AActor* OtherActor)
{
	if (OtherActor && IsLocallyRelevantPawn(OtherActor))
	{
		if (TeamIndexFilter == -1 || Cast<AVRPawn>(OtherActor)->GetPawnTeamIndex() == TeamIndexFilter)
		{
			ApplyEffect();
		}
	}
}

// native thunk 0x14531f0a0
void UEffectVolume::OnOverlapEnd(AActor* OverlappedActor, AActor* OtherActor)
{
	if (IsLocallyRelevantPawn(OtherActor) && bEffectApplied)
	{
		RemoveEffect();
	}
}

void UEffectVolume::ApplyEffect()
{
	// TODO(ida 0x145390910)
}

void UEffectVolume::RemoveEffect()
{
	// TODO(ida 0x1453ca5a0)
}
