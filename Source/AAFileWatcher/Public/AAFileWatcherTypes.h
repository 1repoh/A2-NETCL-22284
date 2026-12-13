// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AAFileWatcherTypes.generated.h"


UENUM(BlueprintType)
enum class EFileChangeAction : uint8
{
	Created = 0,
	Deleted = 1,
	Modified = 2,
};

// size 0x28
USTRUCT(BlueprintType)
struct AAFILEWATCHER_API FFileChangedInfo
{
	GENERATED_BODY()

	UPROPERTY()
	FString FileName; // 0x0000
	UPROPERTY()
	FString Directory; // 0x0010
	UPROPERTY()
	EFileChangeAction Action = static_cast<EFileChangeAction>(0); // 0x0020
};

