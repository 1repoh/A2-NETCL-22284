// @reconstructed
// NOTE: Complete: ctor 0x14540b600 (default ctor; ticking enabled) and SetMembersInLESelectable (thunk 0x14532d0d0, impl
// NOTE:   0x145440d10). The impl body is EMPTY in shipping: it only destroys its three TArray parameters, i.e. the original
// NOTE:   took them by value and did nothing with them (likely editor-only code compiled out). No virtual overrides besides the dtor.
// NOTE: Remake addition: SetMembersInLESelectable tags the per-axis meshes for the remake's level editor (see below).
#include "ALevelEditorGizmoParent.h"
#include "Components/StaticMeshComponent.h"

// shipping 0x14540b600 (default ctor)
ALevelEditorGizmoParent::ALevelEditorGizmoParent()
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = true;
}

// native thunk 0x14532d0d0, impl 0x145440d10 (empty in shipping)
// Remake: the gizmo BPs (LocationGizmo / RotationGizmo / ScaleGizmo) pass their per-axis handle meshes here from LevelEditorComponentSpawned.
// Shipping drops them (the consumer was the stripped AALevelEditor module); the remake's level editor reads them back as the component
// tags "A2LE_Axis0/1/2" (no reflected members may be added to this cooked class).
void ALevelEditorGizmoParent::SetMembersInLESelectable(UActorComponent* ActorComponent, const TArray<UStaticMeshComponent*>& X, const TArray<UStaticMeshComponent*>& Y, const TArray<UStaticMeshComponent*>& Z)
{
	const TArray<UStaticMeshComponent*>* Axes[3] = { &X, &Y, &Z };
	for (int32 Axis = 0; Axis < 3; ++Axis)
	{
		const FName Tag(*FString::Printf(TEXT("A2LE_Axis%d"), Axis));
		for (UStaticMeshComponent* Mesh : *Axes[Axis])
		{
			if (Mesh != nullptr)
			{
				Mesh->ComponentTags.AddUnique(Tag);
			}
		}
	}
}
