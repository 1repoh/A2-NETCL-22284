// @reconstructed
// NOTE: Real vtable 0x1480510a0 (vtdiff) overrides only the dtor and BeginDestroy. BeginDestroy cancels the pending async read and closes the directory handle.
// NOTE: The code that opens the handle and issues the read is not referenced from this class's vtable; it is not found yet.
// NOTE: CAVEAT: vtables.json/decomp/virtuals show the UObject parent ctor and vtable for this class.
#include "UDirectoryWatcher.h"

#if PLATFORM_WINDOWS
#include "Windows/AllowWindowsPlatformTypes.h"
#include "Windows/WindowsHWrapper.h"
#include "Windows/HideWindowsPlatformTypes.h"
#endif

// 0x14472d8f0
void UDirectoryWatcher::BeginDestroy()
{
	// TODO(ida 0x14472d8f9): clears a module-global bool (byte 0x149C0A078) first; its meaning is unknown.
#if PLATFORM_WINDOWS
	static_assert(sizeof(OverlappedStorage) == sizeof(OVERLAPPED), "OVERLAPPED size");
	CancelIoEx((HANDLE)DirectoryHandle, reinterpret_cast<LPOVERLAPPED>(OverlappedStorage));
	CloseHandle((HANDLE)DirectoryHandle);
#endif
	Super::BeginDestroy();
}
