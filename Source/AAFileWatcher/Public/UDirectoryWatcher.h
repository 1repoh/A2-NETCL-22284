// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AAFileWatcherTypes.h"
#include "UObject/NoExportTypes.h"
#include "UDirectoryWatcher.generated.h"


// shipping size 0x1078
UCLASS(Blueprintable, BlueprintType)
class AAFILEWATCHER_API UDirectoryWatcher : public UObject
{
	GENERATED_BODY()

public:
	virtual void BeginDestroy() override; // 0x14472d8f0

private:
	void* DirectoryHandle = nullptr;                // +0x48 Win32 HANDLE of the watched directory
	alignas(8) uint8 OverlappedStorage[32] = {};    // +0x50 Win32 OVERLAPPED used by the async directory read
};
