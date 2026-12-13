// @reconstructed
// NOTE: Real vtable 0x148051408 (vtdiff). The only game override is Tick on the FTickableGameObject subobject (+0x30). It pumps alertable waits
// NOTE: so that the directory watchers' ReadDirectoryChangesW completion routines (APCs) run on the game thread.
// NOTE: Secondary vtable 0x148051700 (verified mc #37): 0 Tick 0x14472e0d0 (game); 1 GetTickableTickType 0x14345ec10, 2 IsTickable
// NOTE:   0x140b9c1f0 (`mov al,1`), 3 IsAllowedToTick 0x143f851d0, 8 GetTickableGameObjectWorld 0x142e05240 (-> GetWorld 0x143f835a0)
// NOTE:   are engine UTickableWorldSubsystem/FTickableObjectBase bodies; 4 GetStatId 0x140fb5b60 is the folded `return TStatId()`
// NOTE:   (engine PURE_VIRTUAL body; under STATS=0 an override would be the same bytes, so none is declared); 5 = dtor this-adjust
// NOTE:   thunk 0x14472d874 (implicit dtor); 6/7 IsTickableWhenPaused/IsTickableInEditor = shared `return false` 0x140f9a580 (defaults).
// NOTE: CAVEAT: vtables.json/decomp/virtuals show the parent ctor/vtable for this class.
#include "UFileWatcherSubsystem.h"

#if PLATFORM_WINDOWS
#include "Windows/AllowWindowsPlatformTypes.h"
#include "Windows/WindowsHWrapper.h"
#include "Windows/HideWindowsPlatformTypes.h"
#endif

// 0x14472e0d0
void UFileWatcherSubsystem::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
#if PLATFORM_WINDOWS
	MsgWaitForMultipleObjectsEx(0, nullptr, 0, QS_ALLINPUT, MWMO_ALERTABLE);
#endif
}
