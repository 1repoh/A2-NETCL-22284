// @reconstructed
// NOTE: Both UFUNCTIONs done. ConnectToGrabbable spawns a UGrabbableReference proxy that forwards to this conveyor's
// NOTE:   GrabbableComponent and snaps it onto the given scene component.
// NOTE: ctor 0x1453d6d90 done 1:1 (mc #47): "Path" USplineComponent = root, SetMobility(Static) once (vslot 181);
// NOTE:   "GrabbableComponent" attached to RootComponent, bIsClimbable = true; MaxDrawDistance 2500, Speed 1, no tick.
#include "AGrabConveyor.h"
#include "UGrabbableReference.h"
#include "UGrabbableComponent.h"
#include "Components/SplineComponent.h"
#include "Components/SplineMeshComponent.h"

// shipping 0x1453d6d90 (ictor 0x145325950). Default ctor: AActor::AActor() 0x1434ee930 is called with `this` only.
AGrabConveyor::AGrabConveyor()
{
	PrimaryActorTick.bCanEverTick = false; // +0x3A &= ~0x02

	// member defaults, in store order
	MaxDrawDistance = 2500.0f;         // +0x298 = 0x451C4000
	bGrindRail = false;                // word +0x2CC = 0
	bAutomaticallyMergeMesh = false;

	SplineComponent = CreateDefaultSubobject<USplineComponent>("Path"); // FName(ANSI) 0x14113a1b0, CDSO 0x1412cb380 (required, not transient)
	SplineComponent->SetMobility(EComponentMobility::Static);          // vslot 181 (+0x5A8), edx = 0
	SetRootComponent(SplineComponent);                                  // 0x14351e670

	GrabbableComponent = CreateDefaultSubobject<UGrabbableComponent>("GrabbableComponent");
	GrabbableComponent->SetupAttachment(RootComponent); // 0x1437f3690, parent = this+0x1A8 (RootComponent), socket NAME_None
	GrabbableComponent->bIsClimbable = true;            // +0x261 = 1

	Speed = 1.0f; // +0x2C8 = 0x3F800000 (last store)
}

// native thunk 0x1453266f0, impl 0x1453e6400
void AGrabConveyor::ConnectToGrabbable(USceneComponent* SceneComponent)
{
	if (SceneComponent != nullptr)
	{
		UGrabbableReference* Reference = NewObject<UGrabbableReference>(this);
		Reference->BaseGrabbable = GrabbableComponent;
		Reference->bFollowRefEvenIfAlreadyGrabbed = true;
		Reference->RegisterComponent();
		Reference->AttachToComponent(SceneComponent, FAttachmentTransformRules::SnapToTargetNotIncludingScale, NAME_None);
	}
}

// native thunk 0x145326b20 (inlined: returns the byte at +0x2CC)
bool AGrabConveyor::IsGrindRail()
{
	return bGrindRail;
}

// 0x1453dda90
void AGrabConveyor::BeginPlay()
{
	Super::BeginPlay(); // 0x1435565a0
	// every spline mesh segment gets a grab proxy forwarding to GrabbableComponent (+0x230 = it, +0x238 = true)
	TArray<USplineMeshComponent*> Segments;
	GetComponents<USplineMeshComponent>(Segments);
	for (USplineMeshComponent* Segment : Segments)
	{
		if (Segment == nullptr)
		{
			continue;
		}
		UGrabbableReference* Reference = NewObject<UGrabbableReference>(this);
		Reference->BaseGrabbable = GrabbableComponent;
		Reference->bFollowRefEvenIfAlreadyGrabbed = true;
		Reference->RegisterComponent(); // 0x143723c40
		Reference->AttachToComponent(Segment, FAttachmentTransformRules::SnapToTargetNotIncludingScale, NAME_None); // vtable +0x4B8
	}
	if (GrabbableComponent == nullptr)
	{
		return;
	}
	// the four hooks of the grabbable (lambdas 0x1453e2810 / 0x1453e2880 / 0x140b9c1f0 / 0x1453e28d0)
	GrabbableComponent->ConveyorVelocityFunc = [this](const FVector& HandLocation, const FVector& PlayerVelocity)
	{
		return ComputeConveyorVelocity(HandLocation, PlayerVelocity);
	};
	GrabbableComponent->IsConveyorGrindRailFunc = [this]() { return bGrindRail; };
	GrabbableComponent->IsGrabConveyorFunc = []() { return true; };
	// 0x1453db550: the climb ends at either end of an open spline
	GrabbableComponent->ShouldEndClimbFunc = [this](const FVector& Location)
	{
		if (SplineComponent->IsClosedLoop()) // 0x14382e160
		{
			return false;
		}
		const float Key = SplineComponent->FindInputKeyClosestToWorldLocation(Location);
		return Key <= 0.f || Key >= (float)(SplineComponent->GetNumberOfSplinePoints() - 1); // 0x143795670
	};
}

// 0x1453e82e0: the hooks capture this, so they are dropped with the actor
void AGrabConveyor::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (GrabbableComponent != nullptr)
	{
		GrabbableComponent->ConveyorVelocityFunc = nullptr;
		GrabbableComponent->IsConveyorGrindRailFunc = nullptr;
		GrabbableComponent->IsGrabConveyorFunc = nullptr;
		GrabbableComponent->ShouldEndClimbFunc = nullptr;
	}
	Super::EndPlay(EndPlayReason);
}

// 0x1453d97a0
FVector AGrabConveyor::ComputeConveyorVelocity(const FVector& HandLocation, const FVector& PlayerVelocity)
{
	const float Key = SplineComponent->FindInputKeyClosestToWorldLocation(HandLocation);
	const float Distance = SplineComponent->GetDistanceAlongSplineAtSplineInputKey(Key); // 0x143820c10
	const FVector Closest = SplineComponent->GetLocationAtDistanceAlongSpline(Distance, ESplineCoordinateSpace::World); // 0x143822f00
	Direction = SplineComponent->GetWorldDirectionAtDistanceAlongSpline(Distance);   // +0x2D0
	const FVector VelocityDir = PlayerVelocity.GetSafeNormal();
	const float Dot = (float)FVector::DotProduct(VelocityDir, Direction);
	if (Dot < 0.f)
	{
		Direction = -Direction; // ride the way the player is already moving
	}
	if (FVector::DistSquared(HandLocation, Closest) > 100.0)
	{
		Direction = (Closest - HandLocation).GetSafeNormal(); // more than 10 cm off the line: pull back onto it first
	}
	double SpeedValue = 100.f * Speed; // flt 0x1495df4ec = 100
	if (bGrindRail || SpeedValue <= PlayerVelocity.Size())
	{
		SpeedValue = PlayerVelocity.Size() * FMath::Abs(Dot);
	}
	Result = Direction * SpeedValue; // +0x2E8
	return Result;
}
