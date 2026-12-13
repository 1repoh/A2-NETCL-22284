// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "Engine/NetSerialization.h"
#include "UObject/NoExportTypes.h"
#include "AALevelEditor_MinimalTypes.generated.h"


// size 0x30
USTRUCT(BlueprintType)
struct AALEVELEDITOR_MINIMAL_API FReplicatedLevelEditorTransformData
{
	GENERATED_BODY()

	UPROPERTY()
	FVector_NetQuantize10 position; // 0x0000
	UPROPERTY()
	FRotator rotation = FRotator(ForceInit); // 0x0018
};

