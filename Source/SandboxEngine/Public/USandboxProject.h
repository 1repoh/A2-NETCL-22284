// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "SandboxEngineTypes.h"
#include "UImGuiDebuggable.h"
#include "UObject/NoExportTypes.h"
#include "USandboxProject.generated.h"

class USandboxEngine;

// shipping size 0x1D8
UCLASS(Blueprintable, BlueprintType)
class SANDBOXENGINE_API USandboxProject : public UObject, public IImGuiDebuggable
{
	GENERATED_BODY()

public:
	UPROPERTY()
	EProjectType ProjectType; // 0x0058
	UPROPERTY()
	TObjectPtr<USandboxEngine> SandboxEngine; // 0x0060
	UPROPERTY()
	int32 NumberTimesLoaded = 0; // 0x0068
	UPROPERTY()
	TArray<FProjectSource> AllUsedSources; // 0x0070
	UPROPERTY()
	TArray<FProjectSource> KnownSources; // 0x0080
	UPROPERTY()
	bool IsFetchingCloudInfo = false; // 0x0090
	UPROPERTY()
	bool HasLoadedCloudInfo = false; // 0x0091
	UPROPERTY()
	TOptional<FCloudProjectInfo> CloudProjectInfo; // 0x0098
};
