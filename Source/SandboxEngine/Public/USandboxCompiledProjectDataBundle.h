// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "SandboxEngineTypes.h"
#include "UObject/NoExportTypes.h"
#include "USandboxCompiledProjectDataBundle.generated.h"

class USandboxCompiledProjectData;
class USandboxProjectManager;

// shipping size 0x50
UCLASS(Blueprintable, BlueprintType)
class SANDBOXENGINE_API USandboxCompiledProjectDataBundle : public UObject
{
	GENERATED_BODY()

public:
	UPROPERTY()
	TWeakObjectPtr<USandboxProjectManager> ProjectManager; // 0x0028
	UPROPERTY()
	TObjectPtr<USandboxCompiledProjectData> ProjectData; // 0x0030
	UPROPERTY()
	bool AreSubprojectsLoaded = false; // 0x0038
	UPROPERTY()
	TArray<TObjectPtr<USandboxCompiledProjectDataBundle>> SubProjects; // 0x0040
};
