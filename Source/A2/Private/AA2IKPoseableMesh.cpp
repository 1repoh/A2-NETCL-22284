// @reconstructed
// NOTE: complete. ctor 0x14535d7e0 (no other overrides; slot 0 = dtor only).
// NOTE: AActor's OI/default ctors are COMDAT-folded, so the OI form is a guess from the forwarded rdx.
#include "AA2IKPoseableMesh.h"
#include "Components/SceneComponent.h"
#include "Components/PoseableMeshComponent.h"

// 0x14535d7e0
AA2IKPoseableMesh::AA2IKPoseableMesh(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	PrimaryActorTick.bCanEverTick = false;

	SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("Root")));

	MeshComponent = CreateDefaultSubobject<UPoseableMeshComponent>(TEXT("Mesh"));
	MeshComponent->SetupAttachment(RootComponent);
	MeshComponent->VisibilityBasedAnimTickOption = EVisibilityBasedAnimTickOption::OnlyTickPoseWhenRendered; // +0x794 = 4
	MeshComponent->bPerBoneMotionBlur = false;
	MeshComponent->CastShadow = false;
	MeshComponent->bComponentUseFixedSkelBounds = true;
	MeshComponent->bReceivesDecals = false;
}
