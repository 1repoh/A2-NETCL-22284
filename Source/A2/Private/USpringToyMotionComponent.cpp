// @reconstructed
// NOTE: done: ctor (0x1453d8ba0; the spline subobject name literal is pooled, so it is read as "splineComponent"), ReceiveGrab (inline in the thunk),
// NOTE: ReceiveCollision (0x1453f29e0), UpdateSplineMeshN (0x145405620; sub_143822e20 = GetLocationAndTangentAtSplinePoint, sub_14383a1b0 = SetStartAndEnd).
// NOTE: left: CheckForNewSurfaces (0x1453e28e0, 0xb7d bytes: traces on surfaceTraceChannel to find the next surface points),
// NOTE: BeginPlay (0x1453e0d20, 0x6ca: finds the owner's UPropMovementComponent and builds the spline meshes when useVisualization),
// NOTE: TickComponent (0x145400a80, 0xcb3: crawl interpolation between the surface points).
#include "USpringToyMotionComponent.h"
#include "UPropMovementComponent.h"
#include "Components/SplineComponent.h"
#include "Components/SplineMeshComponent.h"

USpringToyMotionComponent::USpringToyMotionComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	surfaceTraceChannel = ECC_WorldStatic;
	baseLength = 30.f;
	speed = 200.f;
	useVisualization = true;
	crawling = false;
	interpolationParam = 0.f;
	swapSplineOrder = false;
	splineComponent = CreateDefaultSubobject<USplineComponent>(TEXT("splineComponent"));
}

void USpringToyMotionComponent::BeginPlay()
{
	Super::BeginPlay();
	// TODO(ida 0x1453e0d20): see NOTE.
}

void USpringToyMotionComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	// TODO(ida 0x145400a80): see NOTE.
}

// native thunk 0x145342660, impl 0x1453e28e0
void USpringToyMotionComponent::CheckForNewSurfaces()
{
	// TODO(ida 0x1453e28e0): see NOTE.
}

// native thunk 0x145342c20, impl 0x1453f29e0
void USpringToyMotionComponent::ReceiveCollision(const FVector& hitPoint, const FVector& hitNormal)
{
	crawling = false;
	if (!movement)
	{
		return;
	}
	surfacePoint0 = hitPoint;
	surfacePoint1 = hitPoint;
	crawlingNormal = hitNormal;
	interpolationPoint1 = surfacePoint1 + hitNormal * baseLength;

	const FVector Velocity = movement->Velocity;
	const float Dot = (float)FVector::DotProduct(crawlingNormal, Velocity);
	if (Dot != 1.f)
	{
		crawlingForward = (Velocity - crawlingNormal * Dot).GetSafeNormal(1.e-8);
		CheckForNewSurfaces();
	}
}

// native thunk 0x145342d10 (body inlined in the thunk)
void USpringToyMotionComponent::ReceiveGrab()
{
	crawling = false;
}

// native thunk 0x1453447e0, impl 0x145405620
void USpringToyMotionComponent::UpdateSplineMeshN()
{
	if (!useVisualization)
	{
		return;
	}
	const int32 Count = FMath::Min(splineComponent->GetNumberOfSplinePoints() - 1, splineMeshes.Num());
	for (int32 i = 0; i < Count; ++i)
	{
		FVector StartPos, StartTangent, EndPos, EndTangent;
		splineComponent->GetLocationAndTangentAtSplinePoint(i, StartPos, StartTangent, ESplineCoordinateSpace::Local);
		splineComponent->GetLocationAndTangentAtSplinePoint(i + 1, EndPos, EndTangent, ESplineCoordinateSpace::Local);
		splineMeshes[i]->SetStartAndEnd(StartPos, StartTangent, EndPos, EndTangent, true);
	}
}
