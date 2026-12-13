// @reconstructed
// NOTE: Done: ctor 0x1453d8ae0, BeginPlay 0x1453e0c50, TickComponent 0x145400650, BeginLiftoff (inline in thunk 0x14533d620),
// NOTE:   BeginMoving 0x1453dc4f0, BeginResting 0x1453e1780, DeactivateBehavior (inline in thunk 0x14533d950).
// NOTE: FindNextMoveLocation 0x1453e9860 traces the six axis directions (random order, random rotation); BeginMoving faces the
// NOTE:   owner along the move; the Tick move uses UPropMovementComponent vtable +1504 (slot 188, MoveInterpolationTarget).
#include "USeekToyBehaviorComponent.h"
#include "UPropMovementComponent.h"
#include "Engine/World.h"
#include "CollisionQueryParams.h"
#include "GameFramework/Actor.h"
#include "Components/SceneComponent.h"

// ctor 0x1453d8ae0 (default ctor via FObjectInitializer::Get)
USeekToyBehaviorComponent::USeekToyBehaviorComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	BehaviorState = 0;
	stateTimer = -1.0f;
	liftoffSpeed = 10.0f;
	liftoffSpin = 360.0f;
	liftoffDuration = 3.0f;
	restSpin = -1440.0f;
	restMinDuration = 1.0f;
	restMaxDuration = 4.0f;
	movingSpeed = 500.0f;
	minMoveLocationDistance = 300.0f;
	maxMoveLocationDistance = 1500.0f;
	minWallDistance = 30.0f;
	surfaceTraceChannel = ECC_WorldStatic; // 0
	movement = nullptr;
}

// slot 118, 0x1453e0c50
void USeekToyBehaviorComponent::BeginPlay()
{
	Super::BeginPlay();
	movement = GetOwner()->FindComponentByClass<UPropMovementComponent>();
	if (movement == nullptr)
	{
		// Shipping formats FString::Printf(TEXT("Failed to find MOVEMENT component!")) and passes it to a GEngine call that
		// is compiled to a no-op in shipping (on-screen debug message).
	}
}

// slot 121, 0x145400650
void USeekToyBehaviorComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	if (BehaviorState == 0)
	{
		return;
	}

	stateTimer -= DeltaTime;
	if (stateTimer <= 0.0f)
	{
		switch (BehaviorState)
		{
		case 1: // liftoff finished
			if (FindNextMoveLocation(nextMoveLocation))
			{
				BeginMoving(nextMoveLocation);
			}
			break;
		case 2: // resting finished
			BeginMoving(nextMoveLocation);
			break;
		case 3: // arrived
			BeginResting();
			break;
		default:
			break;
		}
		return;
	}

	if (BehaviorState == 3 && movement != nullptr)
	{
		float Alpha = 0.0f;
		const float Linear = 1.0f - stateTimer / movingDuration;
		if (Linear >= 0.0f)
		{
			Alpha = FMath::Min(Linear, 1.0f);
		}
		const float Eased = FMath::LogX(10.0f, Alpha * 0.9f + 0.1f) + 1.0f;
		const FVector NewLocation = (nextMoveLocation - lastLocation) * Eased + lastLocation;
		const USceneComponent* Root = GetOwner()->GetRootComponent();
		const FRotator NewRotation = Root ? Root->GetComponentRotation() : FRotator::ZeroRotator;
		movement->MoveInterpolationTarget(NewLocation, NewRotation); // UPropMovementComponent vtable +0x5E0 (0x145400650)
	}
}

// native thunk 0x14533d620 (inline)
void USeekToyBehaviorComponent::BeginLiftoff()
{
	stateTimer = liftoffDuration;
	BehaviorState = 1;
	if (movement != nullptr)
	{
		movement->Velocity = FVector::UpVector * liftoffSpeed;
		movement->AngularVelocity = FVector::UpVector * FMath::DegreesToRadians(liftoffSpin);
	}
}

// native thunk 0x14533d640, impl 0x1453dc4f0
void USeekToyBehaviorComponent::BeginMoving(const FVector& destination)
{
	BehaviorState = 3;
	const FVector Start = GetOwner()->GetActorLocation();
	const FVector Delta = destination - Start;
	const double Distance = Delta.Size();
	if (Distance > 0.0)
	{
		lastLocation = Start;
		nextMoveLocation = destination;
		movingDuration = Distance / movingSpeed;
		stateTimer = Distance / movingSpeed;
		if (movement != nullptr)
		{
			movement->Velocity = Delta * (1.0 / Distance) * movingSpeed;
			movement->AngularVelocity = FVector::ZeroVector;
		}
		GetOwner()->SetActorRotation(Delta.Rotation()); // FVector::Rotation 0x1410a23a0, AActor::SetActorRotation 0x14351b7f0
	}
}

// native thunk 0x14533d6d0, impl 0x1453e1780
void USeekToyBehaviorComponent::BeginResting()
{
	BehaviorState = 2;
	stateTimer = FMath::FRand() * (restMaxDuration - restMinDuration) + restMinDuration; // rand() & 0x7FFF * (1/32767)
	if (!FindNextMoveLocation(nextMoveLocation))
	{
		BehaviorState = 0;
		stateTimer = -1.0f;
		if (movement != nullptr)
		{
			movement->Velocity = FVector::ZeroVector;
			movement->AngularVelocity = FVector::ZeroVector;
		}
	}
	else if (movement == nullptr)
	{
		return;
	}
	else
	{
		movement->Velocity = FVector::ZeroVector;
	}

	if (movement != nullptr)
	{
		movement->AngularVelocity = FVector::UpVector * FMath::DegreesToRadians(restSpin);
	}
}

// native thunk 0x14533d950 (inline)
void USeekToyBehaviorComponent::DeactivateBehavior()
{
	BehaviorState = 0;
	stateTimer = -1.0f;
	if (movement != nullptr)
	{
		movement->Velocity = FVector::ZeroVector;
		movement->AngularVelocity = FVector::ZeroVector;
	}
}

// native thunk 0x14533d990, impl 0x1453e9860
bool USeekToyBehaviorComponent::FindNextMoveLocation(FVector& result)
{
	// 0x1453e9860
	AActor* Owner = GetOwner();
	if (Owner == nullptr || GetWorld() == nullptr)
	{
		return false;
	}
	FCollisionQueryParams Params(SCENE_QUERY_STAT(SeekToyMove), false, Owner); // 0x145767600
	const FVector Start = Owner->GetActorLocation();
	const float RandomScale = 360.f / 32767.f; // 0.010986663
	const FRotator Spin((float)(FMath::Rand() & 0x7FFF) * RandomScale, (float)(FMath::Rand() & 0x7FFF) * RandomScale, (float)(FMath::Rand() & 0x7FFF) * RandomScale);
	// the six axis directions, drawn without repetition in random order
	TArray<FVector> Directions = { FVector::ForwardVector, -FVector::ForwardVector, FVector::RightVector, -FVector::RightVector, FVector::UpVector, -FVector::UpVector };
	while (Directions.Num() > 0)
	{
		const int32 Pick = FMath::Min((int32)((float)(FMath::Rand() & 0x7FFF) / 32767.f * Directions.Num()), Directions.Num() - 1);
		const FVector Direction = Spin.RotateVector(Directions[Pick]);
		Directions.RemoveAtSwap(Pick);
		const FVector End = Start + Direction * (maxMoveLocationDistance + minWallDistance); // +0x104 / +0x108
		FHitResult Hit;
		GetWorld()->LineTraceSingleByChannel(Hit, Start, End, surfaceTraceChannel, Params); // +0x10C, 0x14577e2d0
		float Upper = maxMoveLocationDistance;
		if (Hit.bBlockingHit)
		{
			if (FVector::Dist(Hit.Location, Start) < minMoveLocationDistance) // +0x100: too close to a wall, next direction
			{
				continue;
			}
			Upper = Hit.Distance;
		}
		// log-eased distance between the minimum and the free length, kept minWallDistance from the hit
		const float Eased = FMath::LogX(10.f, (float)(FMath::Rand() & 0x7FFF) * (0.9f / 32767.f) + 0.1f) + 1.f;
		const float Distance = (Upper - minMoveLocationDistance) * Eased + minMoveLocationDistance - minWallDistance;
		result = Start + Direction * Distance;
		return true;
	}
	return false;
}
