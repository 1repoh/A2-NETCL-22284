// @reconstructed
// NOTE: complete (bin0 helper #2, 2026-12-05): MoveSafely 0x145433910, ReceiveCollision 0x14543a760, ReceiveRelease 0x14543b020, StopMotion 0x145444d20.
// NOTE: No ctor body / virtual overrides in shipping. Identified: AActor slot 222 FindComponentByClass, UPrimitiveComponent slots 225/227
// NOTE: (SetPhysicsLinearVelocity / SetPhysicsAngularVelocityInRadians), UPropMovementComponent slot 188 MoveInterpolationTarget,
// NOTE: 0x14351A8C0 SetActorLocation, 0x14351B7F0 SetActorRotation, 0x14109D330 FRotator::RotateVector, 0x143707600 FCollisionQueryParams::AddIgnoredActor,
// NOTE: 0x14371E2D0 UWorld::LineTraceSingleByChannel, 0x14108AAB0 FQuat::FindBetween. Globals verified with pedis (ZeroVector 0x1494bc2e0,
// NOTE: ZeroRotator 0x1494bc3f8, FCollisionResponseParams::DefaultResponseParam 0x149a006b8).
// NOTE: The "stop" blocks inside ReceiveCollision/ReceiveRelease are inlined copies of StopMotion that also clear bGravityEnabled
// NOTE: (ReceiveRelease sets it first); written out explicitly to match.
#include "UPropStickyComponent.h"
#include "UPropMovementComponent.h"
#include "GameFramework/Actor.h"
#include "Components/PrimitiveComponent.h"
#include "Engine/World.h"
#include "CollisionQueryParams.h"

// native thunk 0x145339810, impl 0x145433910
void UPropStickyComponent::MoveSafely(AActor* actor, UPropMovementComponent* movement, const FVector& position, const FRotator& rotation)
{
	if (movement)
	{
		movement->MoveInterpolationTarget(position, rotation);
		return;
	}
	actor->SetActorLocation(position);
	actor->SetActorRotation(rotation);
}

// native thunk 0x145339e80, impl 0x14543a760
void UPropStickyComponent::ReceiveCollision()
{
	if (!stickOnCollision)
	{
		return;
	}

	AActor* Owner = GetOwner();
	bool bStopMotion = !directionalStickOnCollision;
	UPropMovementComponent* Movement = Owner->FindComponentByClass<UPropMovementComponent>();

	if (directionalStickOnCollision)
	{
		FHitResult Hit;
		const FVector ActorLocation = Owner->GetActorLocation();
		const FRotator ActorRotation = Owner->GetActorRotation();
		const FVector RayStart = ActorLocation + ActorRotation.RotateVector(stickyRayStartPoint.GetTranslation());
		const FVector RayEnd = ActorLocation + ActorRotation.RotateVector(stickyRayEndPoint.GetTranslation());

		FCollisionQueryParams QueryParams;
		QueryParams.AddIgnoredActor(Owner);
		GetWorld()->LineTraceSingleByChannel(Hit, RayStart, RayEnd, stickyTraceChannel, QueryParams);

		if (Hit.bBlockingHit)
		{
			const FVector AnchorLocation = ActorLocation + ActorRotation.RotateVector(stickyAnchorPoint.GetTranslation());
			if (snapRotation)
			{
				const FQuat AlignRotation = FQuat::FindBetween(RayEnd - RayStart, -Hit.ImpactNormal);
				const FRotator NewRotation = (AlignRotation * Owner->GetActorQuat()).Rotator();
				const FVector NewLocation = Hit.ImpactPoint - (AnchorLocation - ActorLocation);
				if (Movement)
				{
					Movement->MoveInterpolationTarget(NewLocation, NewRotation);
				}
				else
				{
					Owner->SetActorLocation(NewLocation);
					Owner->SetActorRotation(NewRotation);
				}
			}
			else
			{
				const FVector NewLocation = Hit.ImpactPoint - (AnchorLocation - ActorLocation);
				if (Movement)
				{
					Movement->MoveInterpolationTarget(NewLocation, ActorRotation);
				}
				else
				{
					Owner->SetActorLocation(NewLocation);
					Owner->SetActorRotation(ActorRotation);
				}
			}
			bStopMotion = true;
		}
	}

	if (bStopMotion)
	{
		if (Movement)
		{
			Movement->Velocity = FVector::ZeroVector;
			Movement->AngularVelocity = FVector::ZeroVector;
			Movement->bGravityEnabled = false;
		}
		else if (UPrimitiveComponent* Primitive = Owner->FindComponentByClass<UPrimitiveComponent>())
		{
			Primitive->SetPhysicsLinearVelocity(FVector::ZeroVector);
			Primitive->SetPhysicsAngularVelocityInRadians(FVector::ZeroVector);
		}
	}
}

// native thunk 0x145339ec0, impl 0x14543b020
void UPropStickyComponent::ReceiveRelease()
{
	AActor* Owner = GetOwner();
	UPropMovementComponent* Movement = Owner->FindComponentByClass<UPropMovementComponent>();
	if (Movement)
	{
		Movement->bGravityEnabled = true;
	}

	if (!stickOnRelease)
	{
		return;
	}

	FHitResult Hit;
	const FVector ActorLocation = Owner->GetActorLocation();
	const FRotator ActorRotation = Owner->GetActorRotation();
	const FVector RayStart = ActorLocation + ActorRotation.RotateVector(stickyRayStartPoint.GetTranslation());
	const FVector RayEnd = ActorLocation + ActorRotation.RotateVector(stickyRayEndPoint.GetTranslation());

	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(Owner);
	GetWorld()->LineTraceSingleByChannel(Hit, RayStart, RayEnd, stickyTraceChannel, QueryParams);

	if (!Hit.bBlockingHit)
	{
		return;
	}

	const FVector AnchorLocation = ActorLocation + ActorRotation.RotateVector(stickyAnchorPoint.GetTranslation());
	const FVector NewLocation = Hit.ImpactPoint - (AnchorLocation - ActorLocation);
	FRotator NewRotation = ActorRotation;
	if (snapRotation)
	{
		const FQuat AlignRotation = FQuat::FindBetween(RayEnd - RayStart, -Hit.ImpactNormal);
		NewRotation = (AlignRotation * Owner->GetActorQuat()).Rotator();
	}

	if (Movement)
	{
		Movement->MoveInterpolationTarget(NewLocation, NewRotation);
		Movement->Velocity = FVector::ZeroVector;
		Movement->AngularVelocity = FVector::ZeroVector;
		Movement->bGravityEnabled = false;
		return;
	}

	Owner->SetActorLocation(NewLocation);
	Owner->SetActorRotation(NewRotation);
	if (UPrimitiveComponent* Primitive = Owner->FindComponentByClass<UPrimitiveComponent>())
	{
		Primitive->SetPhysicsLinearVelocity(FVector::ZeroVector);
		Primitive->SetPhysicsAngularVelocityInRadians(FVector::ZeroVector);
	}
}

// native thunk 0x14533a970, impl 0x145444d20
void UPropStickyComponent::StopMotion(AActor* actor, UPropMovementComponent* movement)
{
	if (movement)
	{
		movement->Velocity = FVector::ZeroVector;
		movement->AngularVelocity = FVector::ZeroVector;
		return;
	}
	if (UPrimitiveComponent* Primitive = actor->FindComponentByClass<UPrimitiveComponent>())
	{
		Primitive->SetPhysicsLinearVelocity(FVector::ZeroVector);
		Primitive->SetPhysicsAngularVelocityInRadians(FVector::ZeroVector);
	}
}

// ctor 0x14540e160 (shipping; USceneComponent() first)
UPropStickyComponent::UPropStickyComponent()
{
	PrimaryComponentTick.bCanEverTick = false; // byte +0x42 &= ~2
	stickOnRelease = true;               // +0x230..+0x233 = 0x01000101
	stickOnCollision = true;
	directionalStickOnCollision = false;
	snapRotation = true;
	stickyAnchorPoint = FTransform(FQuat::Identity, FVector(0.0, 0.0, -10.0), FVector::OneVector);   // +0x240, translation Z (+0x270) = -10
	stickyRayStartPoint = FTransform::Identity;                                                     // +0x2A0
	stickyRayEndPoint = FTransform(FQuat::Identity, FVector(0.0, 0.0, -20.0), FVector::OneVector);   // +0x300, translation Z (+0x330) = -20
	stickyTraceChannel = ECC_WorldStatic; // +0x360 = 0
}
