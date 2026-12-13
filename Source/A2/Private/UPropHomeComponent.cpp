// @reconstructed
// NOTE: Done (mc helper #30): ctor 0x1453d83c0 (default ctor: FObjectInitializer::Get, ictor 0x145333b70), GetLifetimeReplicatedProps
// NOTE:   (slot 62, 0x1453eab00), BeginPlay (slot 118, 0x1453df510), TickComponent (slot 121, 0x1453fd440), ReceivePropGrabbed (inlined in
// NOTE:   thunk 0x145335370), ReceivePropReleased 0x1453f2c10, ResetToHome 0x1453f4440. Slot 84 ValidateGeneratedRepEnums is UHT-generated;
// NOTE:   dtor 0x145334000 compiler-generated. Every own function is real; nothing left. Layout: all members reflected, asserted below.
// NOTE: Findings: the distance thresholds scale by the .data float 0x1495DF4EC (100.0f). pedis refs shows only plain loads (no store, no lea),
// NOTE:   so it is never written or address-taken: mirrored here as a file-local static (AVRPawn.cpp keeps its own copy, MomentumTransferRange).
// NOTE:   ResetToHome: AActor vtable +0x6F0 = FindComponentByClass; UPrimitiveComponent +0x708 SetPhysicsLinearVelocity, +0x718
// NOTE:   SetPhysicsAngularVelocityInRadians; 0x1454abeb0 = UGrabComponent::ForceRelease impl; 0x14351a8c0 = AActor::SetActorLocation.
#include "UPropHomeComponent.h"
#include "UGrabbableComponent.h"
#include "UGrabComponent.h"
#include "UPropMovementComponent.h"
#include "Components/PrimitiveComponent.h"
#include "GameFramework/Actor.h"
#include "Net/UnrealNetwork.h"

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(STRUCT_OFFSET(UPropHomeComponent, distanceMode) == 0xA8, "UPropHomeComponent::distanceMode +0xA8");
static_assert(STRUCT_OFFSET(UPropHomeComponent, homePoint) == 0xB0, "UPropHomeComponent::homePoint +0xB0");
static_assert(STRUCT_OFFSET(UPropHomeComponent, disablePhysicsOnReset) == 0xC8, "UPropHomeComponent::disablePhysicsOnReset +0xC8");
static_assert(STRUCT_OFFSET(UPropHomeComponent, startingPoint) == 0xD0, "UPropHomeComponent::startingPoint +0xD0");
static_assert(STRUCT_OFFSET(UPropHomeComponent, homeActor) == 0xE8, "UPropHomeComponent::homeActor +0xE8");
static_assert(STRUCT_OFFSET(UPropHomeComponent, homeOffset) == 0x110, "UPropHomeComponent::homeOffset +0x110");
static_assert(STRUCT_OFFSET(UPropHomeComponent, isHomeOffsetRelative) == 0x128, "UPropHomeComponent::isHomeOffsetRelative +0x128");
static_assert(STRUCT_OFFSET(UPropHomeComponent, resetOutOfBoundsDelay) == 0x12C, "UPropHomeComponent::resetOutOfBoundsDelay +0x12C");
static_assert(STRUCT_OFFSET(UPropHomeComponent, resetAfterReleasedDelay) == 0x130, "UPropHomeComponent::resetAfterReleasedDelay +0x130");
static_assert(STRUCT_OFFSET(UPropHomeComponent, minDistanceForReleasedReset) == 0x134, "UPropHomeComponent::minDistanceForReleasedReset +0x134");
static_assert(STRUCT_OFFSET(UPropHomeComponent, resetDistance) == 0x138, "UPropHomeComponent::resetDistance +0x138");
static_assert(STRUCT_OFFSET(UPropHomeComponent, outOfBoundsTimer) == 0x13C, "UPropHomeComponent::outOfBoundsTimer +0x13C");
static_assert(STRUCT_OFFSET(UPropHomeComponent, releasedTimer) == 0x140, "UPropHomeComponent::releasedTimer +0x140");
static_assert(sizeof(UPropHomeComponent) == 0x148, "UPropHomeComponent shipping size 0x148");
#endif

namespace
{
	// shipping .data float 0x1495DF4EC (initial 100.0f; only ever loaded, never stored or address-taken).
	static float PropHomeDistanceScale = 100.0f;
}

// 0x1453d83c0
UPropHomeComponent::UPropHomeComponent()
{
	disablePhysicsOnReset = true;
	PrimaryComponentTick.bCanEverTick = true;
	SetIsReplicatedByDefault(true);
	distanceMode = EPropHomeDistanceMode::FromStart;
	homePoint = FVector::ZeroVector;
	homeActor = nullptr;
	homeOffset = FVector::ZeroVector;
	isHomeOffsetRelative = true;
	resetOutOfBoundsDelay = 3.0f;
	resetAfterReleasedDelay = 20.0f;
	minDistanceForReleasedReset = 3.0f;
	resetDistance = 20.0f;
	outOfBoundsTimer = 3.0f;
	releasedTimer = -1.0f;
}

void UPropHomeComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(UPropHomeComponent, startingPoint);
}

// slot 118, 0x1453df510
void UPropHomeComponent::BeginPlay()
{
	Super::BeginPlay(); // 0x143709dd0
	startingPoint = GetOwner()->GetActorLocation();
	if (distanceMode == EPropHomeDistanceMode::FromStaticActor && homeActor.Get())
	{
		homePoint = homeActor->GetActorLocation();
	}
	else if (distanceMode == EPropHomeDistanceMode::FromStart)
	{
		homePoint = startingPoint;
	}
	PrimaryComponentTick.TickInterval = 1.0f;
}

// slot 121, 0x1453fd440
void UPropHomeComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction); // 0x14372c3c0

	if (distanceMode == EPropHomeDistanceMode::FromMovingActor && homeActor.Get())
	{
		homePoint = homeActor->GetActorLocation();
	}

	if (distanceMode != EPropHomeDistanceMode::None)
	{
		if ((homePoint - GetOwner()->GetActorLocation()).Size() <= PropHomeDistanceScale * resetDistance)
		{
			outOfBoundsTimer = resetOutOfBoundsDelay;
		}
		else if (outOfBoundsTimer >= 0.0f)
		{
			outOfBoundsTimer -= DeltaTime;
			if (outOfBoundsTimer <= 0.0f)
			{
				ResetToHome();
			}
		}
	}

	if (releasedTimer >= 0.0f && distanceMode != EPropHomeDistanceMode::None)
	{
		if ((homePoint - GetOwner()->GetActorLocation()).Size() > PropHomeDistanceScale * minDistanceForReleasedReset)
		{
			releasedTimer -= DeltaTime;
			if (releasedTimer <= 0.0f)
			{
				ResetToHome();
			}
		}
	}
}

// native thunk 0x145335370 (body inlined in the thunk)
void UPropHomeComponent::ReceivePropGrabbed()
{
	releasedTimer = -1.0f;
}

// native thunk 0x145335390, impl 0x1453f2c10
void UPropHomeComponent::ReceivePropReleased()
{
	releasedTimer = resetAfterReleasedDelay;
}

// native thunk 0x1453353d0, impl 0x1453f4440
void UPropHomeComponent::ResetToHome()
{
	if (distanceMode == EPropHomeDistanceMode::FromStart)
	{
		homePoint = startingPoint;
	}

	FVector Target = homePoint;
	if (isHomeOffsetRelative && homeActor.Get())
	{
		Target += homeActor->GetActorRotation().RotateVector(homeOffset); // 0x14109d330
	}
	else
	{
		Target += homeOffset;
	}

	if (UGrabbableComponent* Grabbable = GetOwner()->FindComponentByClass<UGrabbableComponent>())
	{
		if (Grabbable->Grabber)
		{
			Grabbable->Grabber->ForceRelease(false, true); // 0x1454abeb0
		}
	}

	GetOwner()->SetActorLocation(Target, false, nullptr, ETeleportType::None); // 0x14351a8c0

	if (UPrimitiveComponent* Primitive = GetOwner()->FindComponentByClass<UPrimitiveComponent>())
	{
		Primitive->SetPhysicsLinearVelocity(FVector::ZeroVector, false, NAME_None);
		Primitive->SetPhysicsAngularVelocityInRadians(FVector::ZeroVector, false, NAME_None);
		if (UPropMovementComponent* Movement = GetOwner()->FindComponentByClass<UPropMovementComponent>())
		{
			Movement->Velocity = FVector::ZeroVector;        // +0xC0
			Movement->AngularVelocity = FVector::ZeroVector; // +0x4E0
			if (disablePhysicsOnReset)
			{
				Movement->bSimulationEnabled = false; // +0x252 bit 2
			}
		}
	}

	outOfBoundsTimer = resetOutOfBoundsDelay;
	releasedTimer = -1.0f;
}
