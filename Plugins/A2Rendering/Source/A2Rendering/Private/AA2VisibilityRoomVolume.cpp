// @reconstructed
// NOTE: Real vtable 0x1483e8818 overrides only the dtor, BeginPlay and EndPlay. Both register/unregister with a per-world native visibility manager (0x1451dba90: static TMap<UWorld*, Manager*> lookup); the manager type is not in the project.
// NOTE: CAVEAT: vtables.json/decomp/virtuals show the AActor/USceneComponent parent ctor; the real vtable was diffed with vtdiff.py from the InternalConstructor.
#include "AA2VisibilityRoomVolume.h"

// 0x1451d4470
void AA2VisibilityRoomVolume::BeginPlay()
{
	Super::BeginPlay();
	// TODO(ida 0x1451dfa30): Manager(GetWorld())->RegisterRoomVolume(this); Manager = 0x1451dba90(GetWorld()).
}

// 0x1451da140
void AA2VisibilityRoomVolume::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	// TODO(ida 0x1451e1910): Manager(GetWorld())->UnregisterRoomVolume(this); Manager = 0x1451dba90(GetWorld()).
	Super::EndPlay(EndPlayReason);
}
