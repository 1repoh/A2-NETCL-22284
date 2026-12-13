// @reconstructed
// NOTE: ctor 0x14540b630 = ALevelEditorGizmoParent ctor (AActor + tick bits), no default subobject (Selectable is set by the BP).
// NOTE: Complete for its only UFUNCTION: the exec thunk 0x14532be30 reads the 4 params and calls a folded empty function, so
// NOTE:   AssignPointers has an empty body in shipping (it's probably only meaningful in editor builds). No virtuals decomp exists.
#include "ALevelEditorSelectableObject.h"

// native thunk 0x14532be30 (body empty in shipping)
void ALevelEditorSelectableObject::AssignPointers(UBoxComponent* Box, UBillboardComponent* LockBill, UBillboardComponent* PreviewBill, UStaticMeshComponent* PreviewMesh)
{
}

// slot 115, 0x145421c70: the base EndPlay (AActor 0x1434fe890), then the selectable component reference is dropped.
void ALevelEditorSelectableObject::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
	Selectable = nullptr; // +0x2B8
}
