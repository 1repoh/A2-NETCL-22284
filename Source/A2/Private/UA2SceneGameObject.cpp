// NOTE: (mc #60) Done: ctor 0x1453d7d40, GetInstanceTransform 0x1453eacd0.
// NOTE: Left: the animated-attachment branch of the batchable matrix 0x1453db840 (needs UA2AnimationSubsystem 0x145371690, undeclared).
#include "UA2SceneGameObject.h"
#include "UA2BatchableStaticMeshComponent.h"
#include "Components/StaticMeshComponent.h"

// Shipping layout; editor builds grow UObject (case-preserving FName), as in the other A2 classes.
#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(STRUCT_OFFSET(UA2SceneGameObject, Owner) == 0x28, "UA2SceneGameObject::Owner (shipping +0x28)");
static_assert(STRUCT_OFFSET(UA2SceneGameObject, Mesh) == 0x30, "UA2SceneGameObject::Mesh (shipping +0x30)");
static_assert(STRUCT_OFFSET(UA2SceneGameObject, CosmeticLoadout) == 0x38, "UA2SceneGameObject::CosmeticLoadout (shipping +0x38)");
static_assert(STRUCT_OFFSET(UA2SceneGameObject, Renderer) == 0x40, "UA2SceneGameObject::Renderer (shipping +0x40)");
static_assert(STRUCT_OFFSET(UA2SceneGameObject, NumLODs) == 0x48, "UA2SceneGameObject::NumLODs (shipping +0x48)");
static_assert(STRUCT_OFFSET(UA2SceneGameObject, Unknown4C) == 0x4C, "UA2SceneGameObject::Unknown4C (shipping +0x4C)");
static_assert(STRUCT_OFFSET(UA2SceneGameObject, bVisibleThisFrame) == 0x50, "UA2SceneGameObject::bVisibleThisFrame (shipping +0x50)");
static_assert(sizeof(UA2SceneGameObject) == 0x58, "UA2SceneGameObject shipping size 0x58");
#endif

// 0x1453d7d40: resets the two weak pointers at +0x28/+0x30 (FWeakObjectPtr assign), zeroes +0x38..+0x4F
// and clears +0x50. All of that is the members' default initialisation.
UA2SceneGameObject::UA2SceneGameObject()
{
}

// 0x1453db840: non-virtual UA2BatchableStaticMeshComponent member returning an FMatrix (rcx = component, rdx = return slot). It is not
// declared on that class (owner: UA2BatchableStaticMeshComponent.h), so it is reproduced here; also called by
// UA2GameObjectSceneManagerComponent::TickComponent.
FMatrix A2GetBatchableStaticMeshMatrix(UA2BatchableStaticMeshComponent* Component)
{
	if (Component->AnimationInstanceId != -1 && !Component->AnimationSocketName.IsNone())
	{
		// TODO(ida 0x145371690): shipping returns Component->AnimationSubsystem-><0x145371690>(AnimationInstanceId, AnimationSocketName,
		// 0, &Result) (a forwarder to the animation manager at subsystem +0x40, method 0x145371350; undeclared, owner
		// UA2AnimationSubsystem.h). Until then the matrix is all zero (the instance collapses) instead of shipping's socket matrix.
		return FMatrix(ForceInitToZero);
	}
	return Component->GetComponentTransform().ToMatrixWithScale();
}

// 0x1453eacd0
FMatrix44f UA2SceneGameObject::GetInstanceTransform() const
{
	if (UA2BatchableStaticMeshComponent* Batchable = Cast<UA2BatchableStaticMeshComponent>(Mesh.Get()))
	{
		return FMatrix44f(A2GetBatchableStaticMeshMatrix(Batchable)); // 0x1453db840
	}
	return FMatrix44f(Mesh.Get()->GetComponentTransform().ToMatrixWithScale());
}
