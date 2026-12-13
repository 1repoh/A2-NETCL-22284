// @reconstructed
// NOTE: Real vtable 0x1480510a0 (vtdiff) overrides only the dtor and BeginDestroy. BeginDestroy cancels the pending async read and closes the directory handle.
// NOTE: Not virtual (found through their only caller, UCameraLoader::ReloadCameras 0x145469700): StartWatching 0x14472dd80,
// NOTE:   IssueRead 0x14472e030, CompletionRoutine 0x14472dd20, OnDirectoryChanged 0x14472d930 (source file
// NOTE:   A2/Source/AAFileWatcher/Private/DirectoryWatcher.cpp per the log records).
// NOTE: CAVEAT: vtables.json/decomp/virtuals show the UObject parent ctor and vtable for this class.
#include "UDirectoryWatcher.h"
#include "Misc/Paths.h"

#if PLATFORM_WINDOWS
#include "Windows/AllowWindowsPlatformTypes.h"
#include "Windows/WindowsHWrapper.h"
#include "Windows/HideWindowsPlatformTypes.h"
#endif

// shipping category 0x149C0A080 "LogFileWatcher" (static init 0x140ea3c10: default Log, compile-time All)
DEFINE_LOG_CATEGORY_STATIC(LogFileWatcher, Log, All);

// Module-global "watching active" flag (shipping byte 0x149C0A078). Set to true by StartWatching 0x14472dd80 (before it opens the
// directory with CreateFileW), tested by the ReadDirectoryChangesW completion routine 0x14472dd20 (which only dispatches the change
// to the watcher, 0x14472d930, while it is true), and cleared by BeginDestroy so the completion queued by CancelIoEx is ignored.
static bool GDirectoryWatcherActive = false;

// 0x14472d8f0
void UDirectoryWatcher::BeginDestroy()
{
	GDirectoryWatcherActive = false; // 0x14472d8f9
#if PLATFORM_WINDOWS
	static_assert(sizeof(OverlappedStorage) == sizeof(OVERLAPPED), "OVERLAPPED size");
	CancelIoEx((HANDLE)DirectoryHandle, reinterpret_cast<LPOVERLAPPED>(OverlappedStorage));
	CloseHandle((HANDLE)DirectoryHandle);
#endif
	Super::BeginDestroy();
}

// 0x14472dd80
bool UDirectoryWatcher::StartWatching(FString InDirectory, FOnDirectoryFileChanged InCallback)
{
	GDirectoryWatcherActive = true;
	Directory = InDirectory; // +0x28 (0x140fc1250)
	Callback = MoveTemp(InCallback); // +0x38
#if PLATFORM_WINDOWS
	FMemory::Memzero(Buffer, sizeof(Buffer)); // +0x70, 0x1000 bytes
	OVERLAPPED* Overlapped = reinterpret_cast<OVERLAPPED*>(OverlappedStorage);
	FMemory::Memzero(Overlapped, sizeof(OVERLAPPED)); // +0x50..+0x67
	Overlapped->hEvent = this; // +0x68: completion routines ignore hEvent, so it carries the watcher
	// shipping copies the path into a new wchar_t buffer (wcscpy_s) before opening it
	DirectoryHandle = CreateFileW(*InDirectory, FILE_LIST_DIRECTORY, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr,
		OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS | FILE_FLAG_OVERLAPPED, nullptr); // +0x48
	if (DirectoryHandle == INVALID_HANDLE_VALUE)
	{
		UE_LOG(LogFileWatcher, Error, TEXT("Could not open directory %s"), *InDirectory); // DirectoryWatcher.cpp:167
		return false;
	}
	return IssueRead(); // 0x14472e030
#else
	return false;
#endif
}

// 0x14472e030
bool UDirectoryWatcher::IssueRead()
{
#if PLATFORM_WINDOWS
	const BOOL bStarted = ReadDirectoryChangesW((HANDLE)DirectoryHandle, Buffer, sizeof(Buffer), 1 /* bWatchSubtree */,
		FILE_NOTIFY_CHANGE_FILE_NAME | FILE_NOTIFY_CHANGE_LAST_WRITE, nullptr, reinterpret_cast<LPOVERLAPPED>(OverlappedStorage),
		reinterpret_cast<LPOVERLAPPED_COMPLETION_ROUTINE>(&UDirectoryWatcher::CompletionRoutine));
	if (!bStarted)
	{
		UE_LOG(LogFileWatcher, Error, TEXT("Failed to start async watch for %s"), *Directory); // DirectoryWatcher.cpp:188
	}
	return bStarted != 0;
#else
	return false;
#endif
}

#if PLATFORM_WINDOWS
// 0x14472dd20
void __stdcall UDirectoryWatcher::CompletionRoutine(unsigned long ErrorCode, unsigned long BytesTransferred, struct _OVERLAPPED* Overlapped)
{
	if (ErrorCode != 0 || !GDirectoryWatcherActive)
	{
		return;
	}
	UDirectoryWatcher* Watcher = static_cast<UDirectoryWatcher*>(Overlapped->hEvent);
	// ObjectFlags & 0x40000000 (RF_MirroredGarbage) clear, then the UObject validity check 0x14137d210
	if (Watcher != nullptr && !Watcher->HasAnyFlags(RF_MirroredGarbage) && Watcher->IsValidLowLevel())
	{
		Watcher->OnDirectoryChanged(0, BytesTransferred); // 0x14472d930
	}
}
#endif

// 0x14472d930
bool UDirectoryWatcher::OnDirectoryChanged(uint32 ErrorCode, uint32 BytesTransferred)
{
#if PLATFORM_WINDOWS
	if (ErrorCode != 0)
	{
		UE_LOG(LogFileWatcher, Error, TEXT("Error in directory callback for %s"), *Directory); // DirectoryWatcher.cpp:131
		return IssueRead();
	}
	// The records are walked whatever BytesTransferred says (a 0-byte completion re-reads the previous records), as in shipping.
	FILETIME& StoredTime = *reinterpret_cast<FILETIME*>(&LastWriteTime); // +0x1070
	FILETIME NewestTime = StoredTime;
	const uint8* Record = Buffer;
	while (true)
	{
		const FILE_NOTIFY_INFORMATION* Info = reinterpret_cast<const FILE_NOTIFY_INFORMATION*>(Record);
		const FString FileName(Info->FileNameLength / sizeof(WCHAR), Info->FileName); // 0x140fbd940
		const FString FullPath = FPaths::Combine(Directory, FileName); // 0x141101310
		EFileChangeAction Action = EFileChangeAction::Created;
		bool bCheckTime = false;
		bool bKnown = true;
		switch (Info->Action)
		{
		case FILE_ACTION_ADDED:            Action = EFileChangeAction::Created;  bCheckTime = true; break;
		case FILE_ACTION_RENAMED_NEW_NAME: Action = EFileChangeAction::Created;  bCheckTime = true; break;
		case FILE_ACTION_MODIFIED:         Action = EFileChangeAction::Modified; bCheckTime = true; break;
		case FILE_ACTION_REMOVED:          Action = EFileChangeAction::Deleted;  break;
		case FILE_ACTION_RENAMED_OLD_NAME: Action = EFileChangeAction::Deleted;  break;
		default:
			bKnown = false;
			UE_LOG(LogFileWatcher, Error, TEXT("Unsupported directory notification (%d) for %s"), (int32)Info->Action, *FileName); // :68
			break;
		}
		bool bDispatch = bKnown;
		if (bKnown && bCheckTime)
		{
			// Editors fire several modifications per save: a modification is only reported when the file is newer than the newest
			// change reported before this batch. Creations are always reported.
			HANDLE File = CreateFileW(*FullPath, FILE_GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr,
				OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS | FILE_FLAG_OVERLAPPED, nullptr);
			FILETIME FileTime = {};
			if (!GetFileTime(File, nullptr, nullptr, &FileTime))
			{
				UE_LOG(LogFileWatcher, Error, TEXT("Error getting file time for %s (Code :%d)"), *FileName, (int32)GetLastError()); // :88
				CloseHandle(File);
				break; // shipping stops at the first unreadable file (the remaining records of the batch are dropped)
			}
			if (CompareFileTime(&FileTime, &StoredTime) <= 0)
			{
				bDispatch = Action != EFileChangeAction::Modified;
			}
			else
			{
				NewestTime = FileTime;
			}
			CloseHandle(File);
		}
		if (bDispatch)
		{
			FFileChangedInfo Changed;
			Changed.FileName = FileName;
			Changed.Directory = Directory;
			Changed.Action = Action;
			Callback.ExecuteIfBound(MoveTemp(Changed)); // vtable +0x60
		}
		if (Info->NextEntryOffset == 0)
		{
			break;
		}
		Record += Info->NextEntryOffset;
	}
	StoredTime = NewestTime;
	return IssueRead(); // 0x14472e030
#else
	return false;
#endif
}
