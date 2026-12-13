// @reconstructed
// NOTE: Real vtable 0x1483e9560 overrides the dtor, BeginPlay, EndPlay and PostInitializeComponents. PostInitializeComponents (0x1451de7b0) is a bare Super tail-call, so it is omitted.
// NOTE: BeginPlay/EndPlay register/unregister the window with a per-world native visibility manager (0x1451dba90: static TMap<UWorld*, Manager*> lookup); the manager type is not in the project.
// NOTE: CAVEAT: vtables.json/decomp/virtuals show the AActor/USceneComponent parent ctor; the real vtable was diffed with vtdiff.py from the InternalConstructor.
#include "AA2VisibilityRoomWindow.h"

// 0x1451d44a0
void AA2VisibilityRoomWindow::BeginPlay()
{
	Super::BeginPlay();
	// TODO(ida 0x1451d44cd): if global qword 0x1496AA488 is set: allocate a window id from the manager free list (+0x328) or counter (+0x2DC),
	//   add it to the manager map at +0x280 (0x1413685e0), append an entry {0,0,3} to the array at manager+0x310, call 0x1451d5880(id, this) and 0x14371f650(manager).
	// TODO(ida 0x1451d45ab): verbosity-gated log (>= Log) using RoomB (+0x2A8). The format string is not decoded yet (pedis logrec).
}

// 0x1451da180
void AA2VisibilityRoomWindow::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	// TODO(ida 0x1451e1f30): Manager(GetWorld())->UnregisterWindow(this); Manager = 0x1451dba90(GetWorld()).
	Super::EndPlay(EndPlayReason);
}
