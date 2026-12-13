// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "SandboxEngineTypes.h"
#include "USandboxProjectFile.h"
#include "USandboxQuestFile.generated.h"

class USandboxProjectQuestData;

// shipping size 0x58
UCLASS(Blueprintable, BlueprintType)
class SANDBOXENGINE_API USandboxQuestFile : public USandboxProjectFile
{
	GENERATED_BODY()

public:
	UPROPERTY()
	TObjectPtr<USandboxProjectQuestData> ProjectData; // 0x0050

	virtual FString GetDataFilePath() override;   // slot 87, 0x1446dbbb0
	virtual bool SaveProjectFile() override;      // slot 88, 0x144702010
	virtual FString GetDataFolderPath() override; // slot 89, 0x1446dbd90
};
