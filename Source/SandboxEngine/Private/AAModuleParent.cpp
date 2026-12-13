// @reconstructed
// NOTE: done: ctor. BeginPlay/Tick slots are plain Super jump thunks (not declared).
#include "AAModuleParent.h"
#include "Components/CapsuleComponent.h"

// ctor 0x1446be830 (default ctor)
AAModuleParent::AAModuleParent()
{
	PrimaryActorTick.bCanEverTick = true;

	UCapsuleComponent* Capsule = CreateDefaultSubobject<UCapsuleComponent>(TEXT("CollisionCylinder"));
	Capsule->InitCapsuleSize(30.0f, 80.0f); // shipping writes CapsuleRadius=30, CapsuleHalfHeight=80 directly
	Capsule->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Capsule->SetCollisionResponseToAllChannels(ECR_Ignore);
	RootComponent = Capsule;
}
