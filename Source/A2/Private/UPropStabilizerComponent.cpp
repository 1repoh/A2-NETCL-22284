// @reconstructed
// NOTE: ctor 0x14540e0d0, BeginPlay (slot 118, 0x145419080) and TickComponent (slot 121, 0x1454463e0) from the vtable.
#include "UPropStabilizerComponent.h"
#include "UPropMovementComponent.h"
#include "Components/PrimitiveComponent.h"
#include "GameFramework/Actor.h"

// 0x14540e0d0: ticks (+0x42 |= 2); both axes default to the up vector, spin interpolation 1, no velocity alignment.
UPropStabilizerComponent::UPropStabilizerComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	spinStableAxis = FVector::UpVector;             // +0xA8
	velocityAlignmentDirection = FVector::UpVector; // +0xC8
	spinAxisInterpolationFactor = 1.0f;             // +0xC0
	velocityAlignmentFactor = 0.0f;                 // +0xE0
}

// slot 118, 0x145419080: the base BeginPlay, both axes normalized (GetSafeNormal), then the owner's primitive and prop movement
// components are cached (vtable +0x6F0 FindComponentByClass).
void UPropStabilizerComponent::BeginPlay()
{
	Super::BeginPlay();
	spinStableAxis = spinStableAxis.GetSafeNormal();
	velocityAlignmentDirection = velocityAlignmentDirection.GetSafeNormal();
	Primitive = GetOwner()->FindComponentByClass<UPrimitiveComponent>();
	Movement = GetOwner()->FindComponentByClass<UPropMovementComponent>();
}

// slot 121, 0x1454463e0. The spin is pulled toward the stable axis (in world space, sign chosen to match the current spin) keeping its
// magnitude: AngularVelocity += (Axis * |AngularVelocity| - AngularVelocity) * DeltaTime * spinAxisInterpolationFactor. With a prop
// movement component its AngularVelocity is used and, when velocityAlignmentFactor > 0, the owner is also slerped (by DeltaTime *
// velocityAlignmentFactor) toward the rotation that maps the world alignment direction onto the velocity, through
// MoveInterpolationTarget (vtable slot 188). Without one the primitive's physics angular velocity is used.
void UPropStabilizerComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	AActor* Owner = GetOwner();
	if (Movement != nullptr)
	{
		const FVector AngularVelocity = Movement->AngularVelocity; // +0x4E0
		const double Speed = AngularVelocity.Size();
		const FVector Axis = (spinStableAxis | AngularVelocity) < 0.0 ? -spinStableAxis : spinStableAxis;
		const float Alpha = DeltaTime * spinAxisInterpolationFactor;
		const FVector WorldAxis = Owner->GetActorRotation().RotateVector(Axis);
		Movement->AngularVelocity = AngularVelocity + (WorldAxis * Speed - AngularVelocity) * Alpha;
		if (velocityAlignmentFactor > 0.0f)
		{
			const FVector WorldAlignment = Owner->GetActorRotation().RotateVector(velocityAlignmentDirection);
			const FQuat Between = FQuat::FindBetweenVectors(WorldAlignment, Movement->Velocity); // +0xC0
			const FQuat ActorQuat = Owner->GetActorQuat();
			const FQuat NewQuat = FQuat::Slerp(ActorQuat, Between * ActorQuat, DeltaTime * velocityAlignmentFactor);
			Movement->MoveInterpolationTarget(Owner->GetActorLocation(), NewQuat.Rotator());
		}
		return;
	}
	if (Primitive != nullptr)
	{
		const FVector AngularVelocity = Primitive->GetPhysicsAngularVelocityInRadians(NAME_None); // 0x143d792a0
		const double Speed = AngularVelocity.Size();
		// NOTE: shipping takes the axis sign from the (null) prop movement component's AngularVelocity here, which would fault; the
		// primitive's own angular velocity is used instead.
		const FVector Axis = (spinStableAxis | AngularVelocity) < 0.0 ? -spinStableAxis : spinStableAxis;
		const float Alpha = DeltaTime * spinAxisInterpolationFactor;
		const FVector WorldAxis = Owner->GetActorRotation().RotateVector(Axis);
		const FVector Current = Primitive->GetPhysicsAngularVelocityInRadians(NAME_None);
		Primitive->SetPhysicsAngularVelocityInRadians(Current + (WorldAxis * Speed - Current) * Alpha, false, NAME_None); // vtable +0x718
	}
}
