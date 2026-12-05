// @reconstructed
// NOTE: Done: OnVolumeBeginOverlap / OnVolumeEndOverlap (both UFUNCTIONs).
// NOTE: Left: the two UA2HeartCoreComponent helpers they call are not declared on that class (owned elsewhere):
// NOTE:   0x1454b12a0 = enter exclusion: if (++Unknown528 == 1) 0x1454c6be0(HeartCore, true);
// NOTE:   0x1454a6b60 = leave exclusion: if (Unknown528 <= 0 || --Unknown528 <= 0) byte +0x52C = false.
// NOTE:   Unknown528 is protected on UA2HeartCoreComponent, so both helpers are TODOs here (ask: public Enter/LeaveExclusion).
// NOTE: Findings: IsLocalPlayerPawn (0x1453ee890) is a file-static copy of the AVRPawn.cpp helper.
#include "AHeartBallExclusionVolume.h"
#include "AVRPawn.h"
#include "ADiscEntity.h"
#include "UA2HeartCoreComponent.h"
#include "UBallSpawnerComponent.h"

// shipping 0x1453ee890 (shared helper; same body as the AVRPawn.cpp file-static)
static bool IsLocalPlayerPawn(const APawn* Pawn)
{
	if (Pawn == nullptr)
	{
		return false;
	}
	if (Pawn->GetNetMode() == NM_Standalone)
	{
		return true;
	}
	if (Pawn->GetNetMode() == NM_Client && Pawn->GetLocalRole() == ROLE_AutonomousProxy)
	{
		return true;
	}
	return Pawn->IsLocallyControlled();
}

// native thunk 0x14532cc70
void AHeartBallExclusionVolume::OnVolumeBeginOverlap(AActor* ThisActor, AActor* OtherActor)
{
	AVRPawn* Pawn = Cast<AVRPawn>(OtherActor);
	if (IsLocalPlayerPawn(Pawn) && Pawn->HeartCoreComponent)
	{
		// TODO(ida 0x1454b12a0): Pawn->HeartCoreComponent enter-exclusion: if (++Unknown528 == 1) (0x1454c6be0)(true).
		//   Not callable: the counter is protected and the helpers aren't declared on UA2HeartCoreComponent.
		return;
	}

	if (OtherActor && OtherActor->ActorHasTag(FName(TEXT("HeartBall"))))
	{
		if (ADiscEntity* Ball = Cast<ADiscEntity>(OtherActor))
		{
			if (Ball->Spawner)
			{
				Ball->Spawner->ResetHeartBall_Server();
			}
			else
			{
				Ball->Destroy();
			}
		}
	}
}

// native thunk 0x14532cd40
void AHeartBallExclusionVolume::OnVolumeEndOverlap(AActor* ThisActor, AActor* OtherActor)
{
	AVRPawn* Pawn = Cast<AVRPawn>(OtherActor);
	if (IsLocalPlayerPawn(Pawn) && Pawn->HeartCoreComponent)
	{
		// TODO(ida 0x1454a6b60): Pawn->HeartCoreComponent leave-exclusion:
		//   if (Unknown528 <= 0 || --Unknown528 <= 0) byte +0x52C = false. Not declared on UA2HeartCoreComponent.
	}
}
