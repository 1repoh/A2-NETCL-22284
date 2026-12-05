// @reconstructed
// NOTE: Done: ctor 0x1453d8ae0, BeginPlay 0x1453e0c50, TickComponent 0x145400650, BeginLiftoff (inline in thunk 0x14533d620),
// NOTE:   BeginMoving 0x1453dc4f0, BeginResting 0x1453e1780, DeactivateBehavior (inline in thunk 0x14533d950).
// NOTE: Left: FindNextMoveLocation 0x1453e9860 (0x59f bytes, traces on surfaceTraceChannel); the rotation call in
// NOTE:   BeginMoving (0x1410A23A0 = direction -> rotator?, then 0x14351B7F0(owner, rot, false) = SetActorRotation?) is
// NOTE:   TODO; the Tick move uses UPropMovementComponent vtable +1504 (slot 188), assumed to be MoveInterpolationTarget.
#include "USeekToyBehaviorComponent.h"
#include "UPropMovementComponent.h"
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
		movement->MoveInterpolationTarget(NewLocation, NewRotation); // TODO(ida 0x145400650): vtable +1504, verify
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
		// TODO(ida 0x1410A23A0 / 0x14351B7F0): face the owner along Delta (probably GetOwner()->SetActorRotation(Delta.Rotation())).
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
	// TODO(ida 0x1453e9860): picks a random point between min/maxMoveLocationDistance, traced on surfaceTraceChannel and
	// kept minWallDistance from walls. Not reconstructed yet.
	return false;
}
