// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AAProgressionTypes.h"
#include "SandboxEngineTypes.h"
#include "USandboxCompiledProjectData.h"
#include "USandboxCompiledProjectQuestData.generated.h"


// shipping size 0x180
UCLASS(Blueprintable, BlueprintType)
class SANDBOXENGINE_API USandboxCompiledProjectQuestData : public USandboxCompiledProjectData
{
	GENERATED_BODY()

public:
	UPROPERTY()
	FAAQuestFullTable QuestData; // 0x0160

	virtual void SerializeCompiledData(FArchive& Ar) override; // slot 87, 0x1446d20c0
};
