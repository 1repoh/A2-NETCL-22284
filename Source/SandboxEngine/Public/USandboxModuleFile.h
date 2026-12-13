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

	virtual FString GetDataFilePath() override;   // slot 87, 0x1446dbb00
	virtual FString GetDataFolderPath() override; // slot 89, 0x1446dbc60
	// slot 88 (SaveProjectFile) is not overridden: the vtable keeps the base 0x140f9a580.
};
