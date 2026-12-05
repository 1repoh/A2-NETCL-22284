// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "SandboxEngineTypes.h"
#include "USandboxProjectFile.h"
#include "USandboxModuleFile.generated.h"

class ULoadedGameMode;
class USandboxProjectModuleData;

// shipping size 0x108
UCLASS(Blueprintable, BlueprintType)
class SANDBOXENGINE_API USandboxModuleFile : public USandboxProjectFile
{
	GENERATED_BODY()

public:
	UPROPERTY()
	TObjectPtr<USandboxProjectModuleData> ProjectData; // 0x0058
	UPROPERTY()
	TObjectPtr<ULoadedGameMode> LoadedGameMode; // 0x0060
};
