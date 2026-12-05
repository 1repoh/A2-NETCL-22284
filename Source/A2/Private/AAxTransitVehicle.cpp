// @reconstructed
// NOTE: done: ctor (0x145495de0). BeginPlay/Tick slots are AActor defaults (no override).
// NOTE: The subobject names are static FName globals (qword_149C5CF08/0x149C5CF10). The literal strings come from the cooked
// NOTE: BP_TransitVehicle (TransitVehicleRootComponent / TransitVehicleMeshComponent). The setters were identified with pedis.
#include "AAxTransitVehicle.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"

AAxTransitVehicle::AAxTransitVehicle()
{
	PrimaryActorTick.bCanEverTick = true;

	USceneComponent* Root = CreateDefaultSubobject<USceneComponent>(TEXT("TransitVehicleRootComponent"));
	RootComponent = Root;

	MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("TransitVehicleMeshComponent"));
	MeshComponent->SetupAttachment(Root);
	MeshComponent->SetMobility(EComponentMobility::Movable); // vtable +0x5A8 called with 2
	MeshComponent->SetGenerateOverlapEvents(false);              // 0x1437a72b0
	MeshComponent->BodyInstance.SetInstanceNotifyRBCollision(false); // 0x143cac7e0 (bNotifyRigidBodyCollision)

	bReplicates = true;
	SetReplicatingMovement(true); // 0x14351e480
}
