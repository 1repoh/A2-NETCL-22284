// @reconstructed
// NOTE: Done: ctor 0x14535f9f0, BeginPlay 0x145363a30, TickComponent 0x14537c650 (parent only). No UFUNCTIONs.
// NOTE: Findings: AActor vtable +1776 (slot 222) = FindComponentByClass.
#include "UA2BallEntity.h"
#include "UPropMovementComponent.h"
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
