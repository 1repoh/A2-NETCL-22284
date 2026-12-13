// @reconstructed
// NOTE: Done: ctor 0x14535f9f0, BeginPlay 0x145363a30, TickComponent 0x14537c650 (parent only). No UFUNCTIONs.
// NOTE: Findings: AActor vtable +1776 (slot 222) = FindComponentByClass.
#include "UA2BallEntity.h"
#include "UA2EntityRenderer.h"
#include "UPropMovementComponent.h"
#include "UA2GameObjectSceneManagerComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/Actor.h"

// ctor 0x14535f9f0 (default ctor via FObjectInitializer::Get)
UA2BallEntity::UA2BallEntity()
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.bStartWithTickEnabled = false;
}

// slot 118, 0x145363a30
void UA2BallEntity::BeginPlay()
{
	Super::BeginPlay();
	GetWorld(); // shipping calls GetWorld() here and discards the result

	AActor* Owner = GetOwner();
	bNonReflected_100 = false;
	PropMovementComponent = Owner->FindComponentByClass<UPropMovementComponent>();
	if (!bNonReflected_100)
	{
		BallMeshComponent = GetOwner()->FindComponentByClass<UStaticMeshComponent>();
	}
	InitialOwnerLocation = GetOwner()->GetActorLocation();
}

// slot 121, 0x14537c650 (thunk to parent)
void UA2BallEntity::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
}

// shipping 0x1453792f0 (called with true by ABallSimManager 0x14545ccb0, false by 0x1454619f0)
void UA2BallEntity::SetInBallSim(bool bInSim)
{
	if (bNonReflected_100)
	{
		NonReflected_E0[0] = bInSim;
		return;
	}
	if (bInSim)
	{
		SpawnRenderer(); // 0x145441ed0
	}
	else
	{
		DestroyRenderer(); // 0x145421260
	}
	GetOwner()->GetRootComponent()->SetVisibility(!bInSim); // 0x1437f2740
	if (bInSim)
	{
		UA2GameObjectSceneManagerComponent::UnregisterGameObjectNoManager(BallMeshComponent); // 0x145404900
		NonReflected_E0[0] = true;
	}
	else
	{
		UA2GameObjectSceneManagerComponent::RegisterGameObjectNoManager(BallMeshComponent, true); // 0x1453f3780
		NonReflected_E0[0] = false;
	}
}

// shipping 0x145379aa0
void UA2BallEntity::AddRenderOffset(bool bStartInterpolation, const FVector& Offset)
{
	if (bNonReflected_100 || renderer == nullptr) // +0x100, +0xB8
	{
		return;
	}
	AActor* RendererActor = renderer->GetOwner();
	const USceneComponent* Root = GetOwner()->GetRootComponent();
	if (bStartInterpolation)
	{
		NonReflected_E0[1] = true; // +0xE1
	}
	if (!NonReflected_E0[1])
	{
		RendererActor->SetActorTransform(Root != nullptr ? Root->GetComponentTransform() : FTransform::Identity);
	}
	else
	{
		RendererActor->AddActorWorldOffset(Offset); // 0x1434f3f70
		const FVector BallLocation = Root != nullptr ? Root->GetComponentLocation() : FVector::ZeroVector;
		const FVector Eased = FMath::VInterpTo(RendererActor->GetActorLocation(), BallLocation, 0.011112f, 10.0f); // dword 0x14a553aec, flt 0x1473c706c
		RendererActor->SetActorLocationAndRotation(Eased, Root != nullptr ? Root->GetComponentRotation() : FRotator::ZeroRotator);
		if ((RendererActor->GetActorLocation() - BallLocation).Size() < 0.1000000014901161)
		{
			NonReflected_E0[1] = false;
		}
	}
	InitialOwnerLocation = Root != nullptr ? Root->GetComponentLocation() : FVector::ZeroVector; // +0xE8
}
