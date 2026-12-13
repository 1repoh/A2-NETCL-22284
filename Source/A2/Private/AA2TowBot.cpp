// @reconstructed
// NOTE: first pass. done: ctor (0x1453d5850, the component setup), IsGrabbed, OnGrabbed (0x1453f0420), OnReleased (0x1453f0f80),
// NOTE: Server_SetGrabbed_Implementation (slot 227 -> 0x1453f4d80), OnRep_ReplicatedMovement (0x1453f11a0).
// NOTE: done (IDA queue): BeginPlay (0x1453dd390), Tick dispatch + RTPC (0x1453f8db0, sub_145285b50 = UAkGameObject::SetRTPCValue),
// NOTE: SetGrabbed (0x1453f4d80; +0x730 = SetCollisionEnabled, +0x298/+0x2A8 = grab/release event delegates).
// NOTE: done (pass 2): ctor defaults, TickScaling 0x1454034e0, TickMatchPlayer 0x145402920, TickFollowPath 0x145403670, StartScaleOut
// NOTE: 0x1453f49f0, mesh effects (0x145358600 / 0x14549d2b0), out-of-bounds binding 0x1453ed100, SetPathToFollow 0x1453e5c50.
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
#include "Algo/Reverse.h"
#include "UA2VisualEffectsSubsystem.h"
#include "UA2PlayerEntity.h"
#include "APlayerRenderer.h"
#include "AkGameplayStatics.h"
#include "UA2OutOfBoundsComponent.h"

AA2TowBot::AA2TowBot()
{
	// 0x1453d5850 tuning defaults
	MatchPlayerAcceleration = 1000.f;                       // +0x370
	MatchPlayerCloseAcceleration = 50.f;                    // +0x374
	MatchPlayerDistanceFromOwner = 60.f;                    // +0x378
	MatchPlayerRotationInterpolationSpeedInRadians = 1.5707964f; // +0x37C
	MaxTangentLength = 200.f;                               // +0x398
	PathDistanceAcceptanceRadius = 20.f;                    // +0x39C (0x41A00000)
	SplineMovementAcceleration = 200.f;                     // +0x3A0
	SplineMovementDeceleration = 200.f;                     // +0x3A4
	SplineMovementMaximumVelocity = 8000.f;                 // +0x3A8
	SplineMovementRotationInterpolationSpeed = PI;          // +0x3AC
	ScalingOutThenDestroyDuration = 6.f;                    // +0x3B0
	ScalingDuration = 0.25f;                                // +0x3C4
	ScalingInEffect.InitialScale = 50.f;                    // +0x3D0
	ScalingInEffect.LifeSpan = 0.2f;                        // +0x3D4
	ScalingOutEffect.InitialScale = 50.f;                   // +0x460
	ScalingOutEffect.LifeSpan = 0.2f;                       // +0x464
	ScalingRange = FVector2D(0.0, 0.6000000238418579);      // +0x4F0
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
	AddScalingMeshEffect(ScalingInEffect); // +0x3D0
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
		if (UA2OutOfBoundsComponent* OutOfBounds = OwnerPawn->OutOfBoundsComponent) // +0x1F90, 0x1453ed100
		{
			OutOfBounds->BindTowBot(this);
		}
	}
	SetActorTickEnabled(true);
}

void AA2TowBot::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	switch (MovementState)
	{
	case 0: TickScaling(DeltaSeconds); TickMatchPlayer(DeltaSeconds); break;
	case 1: TickMatchPlayer(DeltaSeconds); break;
	case 2: TickFollowPath(DeltaSeconds); break;
	case 3: TickScaling(DeltaSeconds); break;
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
		if (AVRPawn* GrabbingPawn = Cast<AVRPawn>(GetOwner()))
		{
			SetPathToFollow(GrabbingPawn->OutOfBoundsComponent->RecoveryPath); // 0x1453e5c50 (pawn +0x1F90, component +0x190)
		}
		return;
	}

	MovementState = 1;
	GetWorld()->GetTimerManager().SetTimer(ScaleOutTimerHandle, this, &AA2TowBot::StartScaleOut, ScalingOutThenDestroyDuration, false, -1.f); // +0x3B8
	SphereComponent->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	if (AVRPawn* OwnerPawn = Cast<AVRPawn>(GetOwner()))
	{
		if (!OwnerPawn->OutOfBoundsComponent->bIsOutOfBounds && OwnerPawn->IsLocallyControlled()) // +0x1F90 +0x1A0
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

// 0x1453e5c50
void AA2TowBot::SetPathToFollow(const TArray<FVector>& Path)
{
	PathToFollow.Empty();                         // +0x388
	if (Path.Num() > 0)
	{
		PathToFollow = Path;
		Algo::Reverse(PathToFollow);              // the newest history point (nearest the player) comes last
	}
	SplineComponent->ClearSplinePoints(true);     // +0x338
	DistanceAlongPath = 0.f;                      // +0x380 (8 bytes zeroed: distance + point index)
	PathPointIndex = 0;                           // +0x384
	if (PathToFollow.Num() <= 0)
	{
		return;
	}
	SplineComponent->AddSplinePointAtIndex(GetActorLocation(), 0, ESplineCoordinateSpace::World, true);
	for (const FVector& Point : PathToFollow)
	{
		SplineComponent->AddSplinePoint(Point, ESplineCoordinateSpace::World, true);
	}
	for (int32 Index = 0; Index < SplineComponent->GetNumberOfSplinePoints() - 1; ++Index)
	{
		const FVector Tangent = SplineComponent->GetTangentAtSplinePoint(Index, ESplineCoordinateSpace::World);
		const FVector Clamped = MaxTangentLength >= 1e-4f ? Tangent.GetClampedToMaxSize(MaxTangentLength) : FVector::ZeroVector; // +0x398
		SplineComponent->SetTangentAtSplinePoint(Index, Clamped, ESplineCoordinateSpace::World, true);
	}
	SplineComponent->SetClosedLoop(false, true);
	SplineComponent->UpdateSpline(); // vtable +0xA48
}

void AA2TowBot::AddScalingMeshEffect(const FA2VisualEffectsMeshProperties& EffectProperties)
{
	if (UA2VisualEffectsSubsystem* VFX = UWorld::GetSubsystem<UA2VisualEffectsSubsystem>(GetWorld())) // 0x145358600
	{
		FA2VisualEffectsMeshProperties Properties = EffectProperties;
		Properties.Transform = RootComponent != nullptr ? RootComponent->GetComponentTransform() : FTransform::Identity; // +0x1D0
		Properties.Transform.SetScale3D(FVector(EffectProperties.InitialScale));
		VFX->AddMeshEffect(Properties); // 0x14549D2B0
	}
}

// 0x1454034e0
void AA2TowBot::TickScaling(float DeltaSeconds)
{
	const bool bScalingIn = MovementState == 0;
	ScaleTimer = FMath::Min(DeltaSeconds + ScaleTimer, ScalingDuration); // +0x3C0, +0x3C4
	const double Alpha = ScaleTimer / ScalingDuration;
	const double Scale = bScalingIn
		? Alpha * (ScalingRange.Y - ScalingRange.X) + ScalingRange.X   // +0x4F0 / +0x4F8
		: Alpha * (ScalingRange.X - ScalingRange.Y) + ScalingRange.Y;
	StaticMeshComponent->SetRelativeScale3D(FVector((float)Scale));
	if (ScalingDuration != ScaleTimer)
	{
		return;
	}
	if (MovementState != 3)
	{
		MovementState = 1;
		return;
	}
	MovementState = 4;
	TowBotSoundComponent->PostAkEvent(StopMovementSFXAkEvent, 0, FOnAkPostEventCallback()); // +0x308
	AddScalingMeshEffect(ScalingOutEffect); // +0x460
	if (GetLocalRole() == ROLE_Authority)
	{
		Destroy(false, true); // 0x1434FB6E0
	}
}

// 0x145402920
void AA2TowBot::TickMatchPlayer(float DeltaSeconds)
{
	AVRPawn* OwnerPawn = Cast<AVRPawn>(GetOwner());
	if (!IsValid(OwnerPawn))
	{
		return;
	}
	const USceneComponent* RendererRoot = OwnerPawn->GetRenderer()->GetRootComponent();
	const FVector OwnerLocation = RendererRoot != nullptr ? RendererRoot->GetComponentLocation() : FVector::ZeroVector;
	// head orientation = replicated root rotation * replicated HMD rotation (entity +0x928, frequent data +0x28 / +0x40)
	const FReplicatedFrequentData Latest = OwnerPawn->entity->GetLatestData();
	const FQuat HeadRotation = Latest.root.rotation.Quaternion() * Latest.hmdRotation.Quaternion();
	const FVector Forward = HeadRotation.RotateVector(FVector::ForwardVector);
	const FVector Right = HeadRotation.RotateVector(FVector::RightVector);
	const FVector Up = HeadRotation.RotateVector(FVector::UpVector);
	// face the player: axes (-forward, -right, up)
	const FQuat TargetRotation = FMatrix(-Forward, -Right, Up, FVector::ZeroVector).ToQuat();
	const FVector TargetLocation = OwnerLocation + Forward * MatchPlayerDistanceFromOwner; // +0x378
	const FQuat CurrentRotation = RootComponent != nullptr ? RootComponent->GetComponentQuat() : FQuat::Identity;
	SetActorRotation(FMath::QInterpTo(CurrentRotation, TargetRotation, DeltaSeconds, MatchPlayerRotationInterpolationSpeedInRadians), ETeleportType::None); // +0x37C
	// follow the owner's velocity (owner +0xDF0)
	const FVector OwnerVelocity = OwnerPawn->PawnVelocity;
	if (!SmoothedOwnerVelocity.Equals(OwnerVelocity, 1e-4))
	{
		SmoothedOwnerVelocity = FMath::VInterpConstantTo(SmoothedOwnerVelocity, OwnerVelocity, DeltaSeconds, MatchPlayerAcceleration); // +0x358, +0x370
	}
	// approach speed: accelerate until the braking distance covers the remaining distance
	const FVector ToTarget = TargetLocation - GetActorLocation();
	const double Distance = ToTarget.Size();
	if (Distance <= (MatchPlayerSpeed * MatchPlayerSpeed) * (0.5f / MatchPlayerCloseAcceleration)) // +0x350, +0x374
	{
		MatchPlayerSpeed = FMath::Max(MatchPlayerSpeed - MatchPlayerCloseAcceleration * DeltaSeconds, 0.f);
	}
	else
	{
		MatchPlayerSpeed = MatchPlayerCloseAcceleration * DeltaSeconds + MatchPlayerSpeed;
	}
	const FVector Velocity = ToTarget.GetSafeNormal(1e-8) * MatchPlayerSpeed + SmoothedOwnerVelocity;
	ProjectileMovementComponent->SetVelocityInLocalSpace(GetActorTransform().InverseTransformVector(Velocity)); // +0x328, vtable +0x5A8
}

// 0x145403670
void AA2TowBot::TickFollowPath(float DeltaSeconds)
{
	if (SplineComponent->GetNumberOfSplinePoints() <= 0)
	{
		return;
	}
	const FVector PathLocation = SplineComponent->GetLocationAtDistanceAlongSpline(DistanceAlongPath, ESplineCoordinateSpace::World); // +0x380
	if (PathPointIndex < SplineComponent->GetNumberOfSplinePoints() - 1) // +0x384
	{
		const FVector NextPoint = SplineComponent->GetWorldLocationAtSplinePoint(PathPointIndex + 1);
		if ((float)FVector::Dist(NextPoint, PathLocation) < PathDistanceAcceptanceRadius) // +0x39C
		{
			++PathPointIndex;
		}
	}
	const FVector AimPoint = SplineComponent->GetWorldLocationAtSplinePoint(PathPointIndex + 1);
	const double CurrentSpeed = SphereComponent->GetComponentVelocity().Size(); // +0x330
	const FVector SphereLocation = SphereComponent->GetComponentLocation();
	const FVector EndLocation = SplineComponent->GetLocationAtTime(1.0f, ESplineCoordinateSpace::World, false);
	const double RemainingDistance = FVector::Dist(EndLocation, SphereLocation);
	float Speed;
	if (RemainingDistance > (float)(CurrentSpeed * CurrentSpeed) * (0.5f / SplineMovementDeceleration) || CurrentSpeed <= 0.0) // +0x3A4
	{
		Speed = (float)(DeltaSeconds * SplineMovementAcceleration + CurrentSpeed); // +0x3A0
	}
	else
	{
		Speed = (float)(CurrentSpeed - DeltaSeconds * SplineMovementDeceleration);
	}
	Speed = FMath::Max(FMath::Min(SplineMovementMaximumVelocity, Speed), 0.f); // +0x3A8
	DistanceAlongPath = DeltaSeconds * Speed + DistanceAlongPath;
	const FVector Direction = (PathLocation - SphereLocation).GetSafeNormal(1e-8);
	const FQuat TargetRotation = (AimPoint - SphereLocation).ToOrientationQuat(); // 0x1410A22B0
	const FQuat CurrentRotation = RootComponent != nullptr ? RootComponent->GetComponentQuat() : FQuat::Identity;
	SetActorRotation(FMath::QInterpTo(CurrentRotation, TargetRotation, DeltaSeconds, SplineMovementRotationInterpolationSpeed), ETeleportType::None); // +0x3AC
	ProjectileMovementComponent->SetVelocityInLocalSpace(GetActorTransform().InverseTransformVector(Direction) * Speed);

	if (SplineComponent->GetSplineLength() > DistanceAlongPath)
	{
		return;
	}
	// arrived: the player is delivered back to the station
	OnTowBotPathCompleted.Broadcast(this); // +0x2B8
	if (GrabbableComponent != nullptr)
	{
		GrabbableComponent->SetGrabbingDisabled(true);
	}
	SplineComponent->ClearSplinePoints(true);
	PathToFollow.Empty();
	if (GetLocalRole() == ROLE_Authority)
	{
		GetWorld()->GetTimerManager().SetTimer(ScaleOutTimerHandle, this, &AA2TowBot::StartScaleOut, ScalingOutThenDestroyDuration, false, -1.f); // +0x3B8
	}
}

// 0x1453f49f0
void AA2TowBot::StartScaleOut()
{
	ScaleTimer = 0.f;  // +0x3C0
	MovementState = 3; // +0x2CC
	UAkGameplayStatics::PostEventAtLocation(DeSpawnSFXAkEvent, GetActorLocation(), FRotator::ZeroRotator, this); // +0x2F8
}
