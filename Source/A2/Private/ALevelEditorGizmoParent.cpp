// @reconstructed
// NOTE: Complete: ctor 0x14540b600 (default ctor; ticking enabled) and SetMembersInLESelectable (thunk 0x14532d0d0, impl
// NOTE:   0x145440d10). The impl body is EMPTY in shipping: it only destroys its three TArray parameters, i.e. the original
// NOTE:   took them by value and did nothing with them (likely editor-only code compiled out). No virtual overrides besides the dtor.
#include "ALevelEditorGizmoParent.h"

// shipping 0x14540b600 (default ctor)
ALevelEditorGizmoParent::ALevelEditorGizmoParent()
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = true;
}

// native thunk 0x14532d0d0, impl 0x145440d10 (empty)
void ALevelEditorGizmoParent::SetMembersInLESelectable(UActorComponent* ActorComponent, const TArray<UStaticMeshComponent*>& X, const TArray<UStaticMeshComponent*>& Y, const TArray<UStaticMeshComponent*>& Z)
{
}
