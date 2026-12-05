// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "SandboxEngineTypes.h"
#include "UObject/NoExportTypes.h"
#include "USandboxCompiledProjectData.generated.h"

class USandboxEngine;
class USandboxProjectFile;

// shipping size 0x160
UCLASS(Blueprintable, BlueprintType)
class SANDBOXENGINE_API USandboxCompiledProjectData : public UObject
{
	GENERATED_BODY()

public:
	UPROPERTY()
	TObjectPtr<USandboxEngine> SandboxEngine; // 0x0028
	UPROPERTY()
	EProjectType ProjectType; // 0x0044
	UPROPERTY()
	FProjectDataInstance Settings; // 0x0048
	UPROPERTY()
	FProjectSource DataSource; // 0x00A0
	UPROPERTY()
	FString URL; // 0x0110
	UPROPERTY()
	TObjectPtr<USandboxProjectFile> File; // 0x0140
};
