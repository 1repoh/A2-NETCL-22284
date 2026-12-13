// @reconstructed
// NOTE: done: ctor (0x1453d8ba0; the spline subobject name literal is pooled, so it is read as "splineComponent"), ReceiveGrab (inline in the thunk),
// NOTE: ReceiveCollision (0x1453f29e0), UpdateSplineMeshN (0x145405620; sub_143822e20 = GetLocationAndTangentAtSplinePoint, sub_14383a1b0 = SetStartAndEnd).
// NOTE: BeginPlay 0x1453e0d20, TickComponent 0x145400a80 (crawl + spring visualization), CheckForNewSurfaces 0x1453e28e0.
#include "USpringToyMotionComponent.h"
#include "Engine/StaticMesh.h"
#include "CollisionQueryParams.h"
#include "Engine/World.h"
#include "Kismet/KismetMathLibrary.h"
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
	splineComponent = CreateDefaultSubobject<USplineComponent>(TEXT("SpringToyVisualization")); // +0xB8, shipping subobject name (ctor 0x1453d8ba0)
}

// 0x1453e0d20: the owner's prop movement, then (with visualization) a straight spline of >= 3 points 20 units apart along the owner's
// forward axis and one spline mesh per span; every surface/interpolation point starts at the owner's location
void USpringToyMotionComponent::BeginPlay()
{
	Super::BeginPlay(); // 0x143709dd0
	AActor* Owner = GetOwner();
	movement = Owner != nullptr ? Owner->FindComponentByClass<UPropMovementComponent>() : nullptr; // vtable +0x6F0, +0xE0
	if (movement == nullptr)
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to find MOVEMENT component!"));
	}
	const FVector OwnerLocation = Owner != nullptr ? Owner->GetActorLocation() : FVector::ZeroVector;
	if (useVisualization && splineComponent != nullptr) // +0xB4 / +0xB8
	{
		int32 NumPoints = splineComponent->GetNumberOfSplinePoints();
		while (splineComponent->GetNumberOfSplinePoints() < 3)
		{
			splineComponent->AddSplinePoint(FVector::ZeroVector, ESplineCoordinateSpace::Local, false); // 0x1438100c0
		}
		NumPoints = FMath::Max(NumPoints, 3);
		const FQuat OwnerRotation = Owner != nullptr ? Owner->GetActorQuat() : FQuat::Identity;
		const FVector Axis = OwnerRotation.RotateVector(FVector::ForwardVector); // 0x1494bc340
		TArray<FVector> Points;
		for (int32 Index = 0; Index < NumPoints; ++Index)
		{
			Points.Add(OwnerLocation + Axis * (double)(Index * 20));
		}
		splineComponent->SetSplinePoints(Points, ESplineCoordinateSpace::World, true); // 0x143839c70
		splineComponent->UpdateSpline(); // vtable +0xA48
		for (int32 Index = 0; Index < NumPoints - 1; ++Index)
		{
			USplineMeshComponent* Mesh = NewObject<USplineMeshComponent>(this);
			splineMeshes.Add(Mesh); // +0x198
			Mesh->RegisterComponent(); // 0x143723c40
			Mesh->SetMobility(EComponentMobility::Movable); // vtable +0x5A8
			Mesh->SetStaticMesh(splineMesh);                // vtable +0xA68, +0xC0
			Mesh->CreationMethod = EComponentCreationMethod::Instance; // +0x95 = 2
			Mesh->ForwardAxis = meshForwardAxis;            // +0x715 <- +0xC8
			FVector StartPos, StartTangent, EndPos, EndTangent;
			splineComponent->GetLocationAndTangentAtSplinePoint(Index, StartPos, StartTangent, ESplineCoordinateSpace::Local); // 0x143822e20
			splineComponent->GetLocationAndTangentAtSplinePoint(Index + 1, EndPos, EndTangent, ESplineCoordinateSpace::Local);
			Mesh->SetStartAndEnd(StartPos, StartTangent, EndPos, EndTangent, true); // 0x14383a1b0
			Mesh->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);   // vtable +0x730 (3)
			Mesh->SetMaterial(0, defaultMaterial);                           // vtable +0x668, +0xD0
		}
	}
	surfacePoint0 = OwnerLocation;       // +0x118
	surfacePoint1 = OwnerLocation;       // +0x130
	surfacePoint2 = OwnerLocation;       // +0x148
	interpolationPoint1 = OwnerLocation; // +0x160
	interpolationPoint2 = OwnerLocation; // +0x178
}

// 0x145400a80
void USpringToyMotionComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction); // 0x14372c3c0
	AActor* Owner = GetOwner();
	const FVector OwnerLocation = Owner != nullptr ? Owner->GetActorLocation() : FVector::ZeroVector;
	if (!crawling) // +0xD8
	{
		if (!useVisualization)
		{
			return;
		}
		// resting: a short vertical spring through the owner (up axis * baseLength / 2 each side)
		const FQuat OwnerRotation = Owner != nullptr ? Owner->GetActorQuat() : FQuat::Identity;
		const FVector Up = OwnerRotation.RotateVector(FVector::UpVector) * (double)(baseLength * 0.5f);
		splineComponent->SetSplinePoints(TArray<FVector>{ OwnerLocation + Up, OwnerLocation, OwnerLocation - Up }, ESplineCoordinateSpace::World, true);
		UpdateSplineMeshN();
		return;
	}
	// crawl from interpolationPoint1 to interpolationPoint2 at speed (+0xB0)
	const double SegmentLength = FVector::Dist(interpolationPoint1, interpolationPoint2);
	interpolationParam = FMath::Min((float)(speed / SegmentLength) * DeltaTime + interpolationParam, 1.f); // +0x190
	const FVector CrawlLocation = FMath::Lerp(interpolationPoint1, interpolationPoint2, (double)interpolationParam);
	if (movement != nullptr)
	{
		movement->Velocity = crawlingForward * 60.0; // +0xC0 (0x14855e560 = {60, 60})
		movement->AngularVelocity = FVector::ZeroVector; // +0x4E0
		movement->MoveInterpolationTarget(CrawlLocation, FQuat::FindBetweenVectors(FVector::UpVector, crawlingNormal).Rotator()); // vtable +0x5E0
	}
	if (interpolationParam >= 0.95f)
	{
		// next step: shift the surface points along and look for the next surface from the owner's location
		surfacePoint0 = surfacePoint1;
		interpolationParam = 0.f;
		surfacePoint1 = surfacePoint2;
		interpolationPoint1 = Owner != nullptr ? Owner->GetActorLocation() : FVector::ZeroVector;
		swapSplineOrder = !swapSplineOrder; // +0x194
		CheckForNewSurfaces();
	}
	if (!useVisualization)
	{
		return;
	}
	// the free end reaches from the previous surface toward the next one, bending around the crawl axis
	FVector Reach;
	if (interpolationParam >= 0.5f)
	{
		Reach = surfacePoint2;
	}
	else
	{
		const FVector Mid = (interpolationPoint1 + interpolationPoint2) * 0.5;
		const float Alpha = FMath::Min(interpolationParam * 2.f, 1.f);
		const FVector From = (surfacePoint0 - Mid).GetSafeNormal();
		const float AngleFrom = (float)FMath::Acos(FMath::Clamp(FVector::DotProduct(From, crawlingNormal), -1.0, 1.0));
		const FVector To = (surfacePoint2 - Mid).GetSafeNormal();
		const float AngleTo = (float)FMath::Acos(FMath::Clamp(FVector::DotProduct(To, crawlingNormal), -1.0, 1.0));
		const float Centered = Alpha - 0.5f;
		const float Length = ((Centered + Centered) * Centered + 0.5f) * baseLength;
		const float Blend = FMath::Tan(Centered * 2.38f) * 0.2f + 0.5f;
		const FVector Axis = FVector::CrossProduct(crawlingNormal, crawlingForward);
		const FQuat Bend = UKismetMathLibrary::Quat_Exp(FQuat(Axis.X * (Blend * (AngleTo + AngleFrom)) * 0.5, Axis.Y * (Blend * (AngleTo + AngleFrom)) * 0.5, Axis.Z * (Blend * (AngleTo + AngleFrom)) * 0.5, 0.0));
		Reach = Bend.RotateVector(From) * (double)Length + OwnerLocation;
	}
	const FVector& First = swapSplineOrder ? Reach : surfacePoint1;
	const FVector& Last = swapSplineOrder ? surfacePoint1 : Reach;
	splineComponent->SetSplinePoints(TArray<FVector>{ First, OwnerLocation, Last }, ESplineCoordinateSpace::World, true);
	UpdateSplineMeshN();
}

// native thunk 0x145342660, impl 0x1453e28e0: three traces on surfaceTraceChannel (owner ignored) from the next point: ahead (a wall),
// down (the floor continues) and back under (around an edge). A hit sets surfacePoint2 / interpolationPoint2 and the new crawl basis.
void USpringToyMotionComponent::CheckForNewSurfaces()
{
	crawling = false;
	UWorld* World = GetWorld();
	if (World == nullptr)
	{
		return;
	}
	FCollisionQueryParams Params(SCENE_QUERY_STAT(SpringToySurface), false, GetOwner()); // 0x143767600
	const ECollisionChannel Channel = surfaceTraceChannel; // +0xA8
	const double Length = baseLength;
	const FVector Ahead = interpolationPoint1 + crawlingForward * Length;
	FHitResult Hit;
	// 1) ahead: a wall half a length past the next point
	if (World->LineTraceSingleByChannel(Hit, interpolationPoint1, Ahead + crawlingForward * (Length * 0.5), Channel, Params)) // 0x14377e2d0
	{
		surfacePoint2 = Hit.Location;
		interpolationPoint2 = surfacePoint2 - crawlingForward * (Length * 0.5) + crawlingNormal * (Length * 0.5);
		const FVector Right = FVector::CrossProduct(crawlingForward, crawlingNormal).GetSafeNormal();
		crawlingForward = (interpolationPoint2 - interpolationPoint1).GetSafeNormal();
		crawlingNormal = FVector::CrossProduct(Right, crawlingForward).GetSafeNormal();
		crawling = true;
		return;
	}
	// 2) down: the surface continues under the next point
	const FVector Below = Ahead - crawlingNormal * (Length * 1.5);
	if (World->LineTraceSingleByChannel(Hit, Ahead, Below, Channel, Params))
	{
		surfacePoint2 = Hit.Location;
		interpolationPoint2 = Ahead;
		const FVector Right = FVector::CrossProduct(crawlingForward, crawlingNormal).GetSafeNormal();
		crawlingNormal = Hit.Normal;
		crawlingForward = FVector::CrossProduct(crawlingNormal, Right).GetSafeNormal();
		crawling = true;
		return;
	}
	// 3) back under: around the edge
	if (World->LineTraceSingleByChannel(Hit, Below, Below - crawlingForward * (Length * 1.5), Channel, Params))
	{
		surfacePoint2 = Hit.Location;
		interpolationPoint2 = Below;
		const FVector Right = FVector::CrossProduct(crawlingForward, crawlingNormal).GetSafeNormal();
		crawlingForward = (interpolationPoint2 - interpolationPoint1).GetSafeNormal();
		crawlingNormal = FVector::CrossProduct(Right, crawlingForward).GetSafeNormal();
		crawling = true;
	}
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
