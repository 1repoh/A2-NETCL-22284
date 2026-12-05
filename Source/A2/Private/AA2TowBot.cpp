// @reconstructed
// NOTE: first pass. done: ctor (0x1453d5850, the component setup), IsGrabbed, OnGrabbed (0x1453f0420), OnReleased (0x1453f0f80),
// NOTE: Server_SetGrabbed_Implementation (slot 227 -> 0x1453f4d80), OnRep_ReplicatedMovement (0x1453f11a0).
// NOTE: done (IDA queue): BeginPlay (0x1453dd390), Tick dispatch + RTPC (0x1453f8db0, sub_145285b50 = UAkGameObject::SetRTPCValue),
// NOTE: SetGrabbed (0x1453f4d80; +0x730 = SetCollisionEnabled, +0x298/+0x2A8 = grab/release event delegates).
// NOTE: left: ctor non-reflected defaults (+0x370..+0x500), Tick state helpers 0x1454034e0/0x145402920/0x145403670, the scale-out
// NOTE: timer callback 0x1453f49f0, the world-subsystem registration in BeginPlay (sub_145358600/sub_14549d2b0), sub_1453ed100, sub_1453e5c50.
#include "AA2TowBot.h"
#include "AVRPawn.h"
#include "UA2SoundComponent.h"
#include "UGrabbableComponent.h"
#include "UGrabComponent.h"
#include "Components/SphereComponent.h"
#include "Components/SplineComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Engine/World.h"
#include "Engine/CollisionProfile.h"
#include "TimerManager.h"

AA2TowBot::AA2TowBot()
{
	// TODO(ida 0x1453d5850): non-reflected tuning defaults at +0x370..+0x500 (MatchPlayer*/Spline* floats are shipping
	// literals 1000/50/60/1.5708/200/25/200/200/12000/PI/6 etc.); not mapped to names yet.
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = false;
	bReplicates = true;
	SetReplicatingMovement(true);

	SphereComponent = CreateDefaultSubobject<USphereComponent>(TEXT("Sphere"));
	SphereComponent->SetHiddenInGame(true, true); // 0x1437ee370 = USceneComponent::SetHiddenInGame
	SetRootComponent(SphereComponent);

	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMesh"));
	StaticMeshComponent->SetupAttachment(RootComponent);
	StaticMeshComponent->SetCollisionProfileName(UCollisionProfile::NoCollision_ProfileName, true); // +0x738, FName global 0x149a00640 (pedis-verified)
	StaticMeshComponent->SetGenerateOverlapEvents(false);

	SplineComponent = CreateDefaultSubobject<USplineComponent>(TEXT("Path"));
	SplineComponent->bHiddenInGame = false; // USceneComponent +0x191 bit 3

	GrabbableComponent = CreateDefaultSubobject<UGrabbableComponent>(TEXT("GrabbableComponent"));
	GrabbableComponent->SetupAttachment(RootComponent);
	GrabbableComponent->bIsClimbable = true;
	GrabbableComponent->OnGrabbed.AddDynamic(this, &AA2TowBot::OnGrabbed);
	GrabbableComponent->OnReleased.AddDynamic(this, &AA2TowBot::OnReleased);

	TowBotSoundComponent = CreateDefaultSubobject<UA2SoundComponent>(TEXT("TowBotSoundComponent"));
	TowBotSoundComponent->SetupAttachment(RootComponent);

	ProjectileMovementComponent = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("ProjectileMovementComponent"));
	ProjectileMovementComponent->SetUpdatedComponent(SphereComponent);
	ProjectileMovementComponent->ProjectileGravityScale = 0.f;
	ProjectileMovementComponent->bRotationFollowsVelocity = false;
}

void AA2TowBot::BeginPlay()
{
	Super::BeginPlay();
	AVRPawn* OwnerPawn = Cast<AVRPawn>(GetOwner());
	if (!IsValid(OwnerPawn))
	{
		return;
	}
	bPlayedGrabSound = false;
	// TODO(ida 0x1453dd390): sub_145358600(World) returns a world subsystem; when present, the actor transform is copied to
	// +0x400..+0x440 and the float at +0x3D0 is splatted into +0x440/+0x450, then sub_14549d2b0(Subsystem, this + 0x3D0) registers it.
	if (OwnerPawn->GetLocalRole() == ROLE_SimulatedProxy)
	{
		ProjectileMovementComponent->DestroyComponent(false); // UActorComponent slot 139 = DestroyComponent
		return;
	}
	if (OwnerPawn->IsLocallyControlled())
	{
		TowBotSoundComponent->PostAkEvent(ApproachesPlayerAkEvent, 0, FOnAkPostEventCallback());
		TowBotSoundComponent->PostAkEvent(StartMovementSFXAkEvent, 0, FOnAkPostEventCallback());
		TowBotSoundComponent->PostAkEvent(SpawnSFXAkEvent, 0, FOnAkPostEventCallback());
		// TODO(ida 0x1453ed100): sub_1453ed100(OwnerPawn+0x1F90 object, this) when that object is set
	}
	SetActorTickEnabled(true);
}

void AA2TowBot::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	// TODO(ida): the per-state helpers 0x1454034e0, 0x145402920, 0x145403670 are not reconstructed yet.
	switch (MovementState)
	{
	case 0: /* sub_1454034e0(this); sub_145402920(this); */ break;
	case 1: /* sub_145402920(this); */ break;
	case 2: /* sub_145403670(this); */ break;
	case 3: /* sub_1454034e0(this); */ break;
	default: break;
	}
	TowBotSoundComponent->SetRTPCValue(TowBotSpeedRTPC, SphereComponent->GetComponentVelocity().Size(), 0, FString());
}

void AA2TowBot::OnRep_ReplicatedMovement()
{
	// The locally controlled owner drives its own tow bot, so replicated movement is ignored for it.
	if (AVRPawn* Pawn = Cast<AVRPawn>(GetOwner()))
	{
		if (Pawn->IsLocallyControlled()) // APawn slot 251 (+0x7D8)
		{
			return;
		}
	}
	Super::OnRep_ReplicatedMovement();
}

void AA2TowBot::SetGrabbed(bool bNewGrabbed)
{
	if (GetLocalRole() != ROLE_Authority)
	{
		Server_SetGrabbed(bNewGrabbed);
	}
	bGrabbed = bNewGrabbed;
	if (bNewGrabbed)
	{
		MovementState = 2;
		GetWorld()->GetTimerManager().ClearTimer(ScaleOutTimerHandle);
		SphereComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		OnTowBotGrabbed.Broadcast(this);
		if (Cast<AVRPawn>(GetOwner()))
		{
			// TODO(ida 0x1453e5c50): sub_1453e5c50(this, OwnerPawn+0x1F90 object + 0x190)
		}
		return;
	}

	MovementState = 1;
	// TODO(ida 0x1453f49f0): shipping sets ScaleOutTimerHandle (rate ScalingOutThenDestroyDuration, no loop, first delay -1)
	// to the member 0x1453f49f0, which is not reconstructed yet.
	SphereComponent->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	if (AVRPawn* OwnerPawn = Cast<AVRPawn>(GetOwner()))
	{
		// shipping also requires byte +0x1A0 of the OwnerPawn+0x1F90 object to be 0 (TODO(ida 0x1453eb680))
		if (OwnerPawn->IsLocallyControlled())
		{
			TowBotSoundComponent->PostAkEvent(DeliversPlayerAkEvent, 0, FOnAkPostEventCallback());
		}
	}
	OnTowBotReleased.Broadcast(this);
}

// native thunk 0x14530a520
bool AA2TowBot::IsGrabbed() const
{
	return bGrabbed;
}

// native thunk 0x14530a6c0
void AA2TowBot::OnGrabbed(UGrabComponent* GrabComponent)
{
	if (!bPlayedGrabSound)
	{
		TowBotSoundComponent->PostAkEvent(PlayerGrabsOnAkEvent, 0, FOnAkPostEventCallback());
		bPlayedGrabSound = true;
	}
	SetGrabbed(true);
}

// native thunk 0x14530a750
void AA2TowBot::OnReleased(UGrabComponent* GrabComponent)
{
	SetGrabbed(false);
}

// native thunk 0x142f45250 (virtual slot 227 -> 0x1453f4ad0)
void AA2TowBot::Server_SetGrabbed_Implementation(const bool bNewGrabbed)
{
	SetGrabbed(bNewGrabbed);
}
