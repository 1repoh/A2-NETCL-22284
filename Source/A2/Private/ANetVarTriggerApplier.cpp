// @reconstructed
// NOTE: Control flow of both overlap handlers done; the NetVars plugin calls are TODO(ida). The "ctor" 0x143faba60 is only the
// NOTE:   inlined ATriggerVolume ctor (Trigger profile, BrushColor 100/255/100), so the game class uses the implicit default ctor.
// NOTE: Left: apply helper 0x145390780; revert loop in OnOverlapEnd (NetVars subsystem 0x144664960, ops 0x14464C310/0x144667AD0/0x144674670).
#include "ANetVarTriggerApplier.h"
#include "AVRPawn.h"

// native thunk 0x145331690, impl 0x1453b07e0
void ANetVarTriggerApplier::OnOverlapBegin(AActor* OverlappedActor, AActor* OtherActor)
{
	if (OtherActor != nullptr && OtherActor->IsA<AVRPawn>())
	{
		const ENetRole Role = OtherActor->GetLocalRole();
		if (Role == ROLE_AutonomousProxy || Role == ROLE_Authority)
		{
			GetWorld();
			// TODO(ida 0x145390780): apply the NetVars config at configPath (with priority) for this trigger.
		}
	}
}

// native thunk 0x145331830, impl 0x1453b0910
void ANetVarTriggerApplier::OnOverlapEnd(AActor* OverlappedActor, AActor* OtherActor)
{
	const ENetRole Role = OtherActor->GetLocalRole();
	if (Role == ROLE_AutonomousProxy || Role == ROLE_Authority)
	{
		GetWorld();
		if (OtherActor->IsA<AVRPawn>())
		{
			if (AppliedNetVarConfig != nullptr)
			{
				// TODO(ida 0x144664960): NetVars subsystem of the world; when its "enabled" flag (+0x41 of its state) is set,
				// enumerate the entries of AppliedNetVarConfig and restore each one from the base config (0x144674670), then:
				bConfigApplied = false;
			}
			else
			{
				bPendingApply = false;
			}
		}
	}
}
