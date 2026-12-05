// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "SandboxEngineTypes.h"
#include "UObject/NoExportTypes.h"
#include "USandboxProjectFile.generated.h"

class USandboxEngine;

// shipping size 0x50
UCLASS(Blueprintable, BlueprintType)
class SANDBOXENGINE_API USandboxProjectFile : public UObject
{
	GENERATED_BODY()

public:
	UPROPERTY()
	TObjectPtr<USandboxEngine> SandboxEngine; // 0x0028
	UPROPERTY()
	FString FullPath; // 0x0030
	UPROPERTY()
	FString RelativePath; // 0x0040
};
