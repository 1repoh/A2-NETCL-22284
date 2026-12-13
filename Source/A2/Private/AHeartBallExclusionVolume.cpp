// @reconstructed
// NOTE: Done: OnVolumeBeginOverlap / OnVolumeEndOverlap (both UFUNCTIONs).
// NOTE: The enter/leave helpers are UA2HeartCoreComponent::EnterExclusionVolume (0x1454b12a0) / LeaveExclusionVolume (0x1454a6b60).
// NOTE: Findings: IsLocalPlayerPawn (0x1453ee890) is a file-static copy of the AVRPawn.cpp helper.
#include "AHeartBallExclusionVolume.h"
#include "Components/BoxComponent.h"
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
		Pawn->HeartCoreComponent->EnterExclusionVolume(); // 0x1454b12a0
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
		Pawn->HeartCoreComponent->LeaveExclusionVolume(); // 0x1454a6b60
	}
}

// 0x1453d6eb0
AHeartBallExclusionVolume::AHeartBallExclusionVolume()
{
	PrimaryActorTick.bCanEverTick = false; // +0x3A &= ~6
	PrimaryActorTick.bStartWithTickEnabled = false;
	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	defaultVolume = CreateDefaultSubobject<UBoxComponent>(TEXT("Default Volume")); // +0x298
	defaultVolume->SetupAttachment(RootComponent);
}

// slot 114, 0x1453ddf20: Super, then the actor overlap events are bound (OnActorBeginOverlap / OnActorEndOverlap).
void AHeartBallExclusionVolume::BeginPlay()
{
	Super::BeginPlay();
	OnActorBeginOverlap.AddDynamic(this, &AHeartBallExclusionVolume::OnVolumeBeginOverlap);
	OnActorEndOverlap.AddDynamic(this, &AHeartBallExclusionVolume::OnVolumeEndOverlap);
}
