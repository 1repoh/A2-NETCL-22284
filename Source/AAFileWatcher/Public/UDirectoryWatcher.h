// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AAFileWatcherTypes.h"
#include "UObject/NoExportTypes.h"
#include "UDirectoryWatcher.generated.h"

// The change callback of a directory watcher (shipping +0x38, a 16-byte TDelegate). The dispatcher 0x14472d930 moves a temporary
// FFileChangedInfo into it (Execute vtable slot +0x60 called with a pointer to the temporary), i.e. the parameter is by value.
DECLARE_DELEGATE_OneParam(FOnDirectoryFileChanged, FFileChangedInfo);

// shipping size 0x1078
UCLASS(Blueprintable, BlueprintType)
class AAFILEWATCHER_API UDirectoryWatcher : public UObject
{
	GENERATED_BODY()

public:
	virtual void BeginDestroy() override; // 0x14472d8f0

	// 0x14472dd80 (only caller: UCameraLoader::ReloadCameras 0x145469700). Opens Directory (CreateFileW, FILE_LIST_DIRECTORY,
	// backup semantics + overlapped) and starts the asynchronous ReadDirectoryChangesW watch whose completion routine (an APC, run by
	// UFileWatcherSubsystem::Tick's alertable wait) reports every created / deleted / modified file to Callback. Returns false (and
	// logs) when the directory cannot be opened or the watch cannot be started. Name INFERRED.
	bool StartWatching(FString InDirectory, FOnDirectoryFileChanged InCallback);

private:
	// 0x14472e030: issues the next ReadDirectoryChangesW (whole subtree, FILE_NOTIFY_CHANGE_FILE_NAME | FILE_NOTIFY_CHANGE_LAST_WRITE).
	bool IssueRead();
	// 0x14472d930: walks the FILE_NOTIFY_INFORMATION records of Buffer, dispatches them and issues the next read.
	bool OnDirectoryChanged(uint32 ErrorCode, uint32 BytesTransferred);
#if PLATFORM_WINDOWS
	// 0x14472dd20: the LPOVERLAPPED_COMPLETION_ROUTINE (hEvent carries the watcher).
	static void __stdcall CompletionRoutine(unsigned long ErrorCode, unsigned long BytesTransferred, struct _OVERLAPPED* Overlapped);
#endif

	// Non-reflected members (shipping offsets; UObject base is 0x28 in shipping, larger in this editor build).
	FString Directory;                              // +0x28 the watched directory (reported as FFileChangedInfo::Directory)
	FOnDirectoryFileChanged Callback;               // +0x38
	void* DirectoryHandle = nullptr;                // +0x48 Win32 HANDLE of the watched directory
	alignas(8) uint8 OverlappedStorage[32] = {};    // +0x50 Win32 OVERLAPPED used by the async directory read (hEvent +0x68 = this)
	alignas(8) uint8 Buffer[0x1000] = {};           // +0x70 FILE_NOTIFY_INFORMATION records (DWORD-aligned)
	uint64 LastWriteTime = 0;                       // +0x1070 FILETIME of the newest change dispatched so far
};
