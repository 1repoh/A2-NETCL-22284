// @reconstructed
// NOTE: done: ApplySuperThrowOnRelease (impl 0x1454a0010), SaveVelocityAndTimeOnGrab (impl 0x1454c1a30).
// NOTE: done: ctor (0x1453418b0: minimumSuperThrowVelocity 500, window 0.5 s, scale 2), BeginPlay (0x1454a2520: binds both handlers to the owner's
// NOTE: UGrabbableComponent OnGrabbed/OnReleased with AddDynamic, sub_144d0b7f0).
#include "USuperThrowableComponent.h"
#include "UPropMovementComponent.h"
#include "UGrabComponent.h"
#include "Components/PrimitiveComponent.h"
#include "Engine/World.h"
#include "UGrabbableComponent.h"

USuperThrowableComponent::USuperThrowableComponent(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	minimumSuperThrowVelocity = 500.f;
	SuperThrowWindow = 0.5f;
	SuperThrowScale = 2.f;
}

void USuperThrowableComponent::BeginPlay()
{
	Super::BeginPlay();
	if (UGrabbableComponent* Grabbable = GetOwner()->FindComponentByClass<UGrabbableComponent>())
	{
		Grabbable->OnGrabbed.AddDynamic(this, &USuperThrowableComponent::SaveVelocityAndTimeOnGrab);
		Grabbable->OnReleased.AddDynamic(this, &USuperThrowableComponent::ApplySuperThrowOnRelease);
	}
}

// native thunk 0x1453425d0
void USuperThrowableComponent::ApplySuperThrowOnRelease(UGrabComponent* grabComponent)
{
	if (GetWorld()->TimeSeconds - GrabTime <= SuperThrowWindow)
	{
		if (UPropMovementComponent* Movement = GetOwner()->FindComponentByClass<UPropMovementComponent>())
		{
			if (Movement->Velocity.Size() >= minimumSuperThrowVelocity)
			{
				Movement->Velocity += Movement->Velocity.GetSafeNormal() * GrabSpeed * SuperThrowScale;
			}
		}
	}
}

// native thunk 0x145342d50
void USuperThrowableComponent::SaveVelocityAndTimeOnGrab(UGrabComponent* grabComponent)
{
	GrabTime = GetWorld()->TimeSeconds;
	if (UPrimitiveComponent* Primitive = GetOwner()->FindComponentByClass<UPrimitiveComponent>())
	{
		GrabSpeed = Primitive->GetComponentVelocity().Size();
	}
	else
	{
		GrabSpeed = 0.f;
	}
}
