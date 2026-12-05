// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AAProgressionTypes.h"
#include "SandboxEngineTypes.h"
#include "USandboxProjectData.h"
#include "USandboxProjectQuestData.generated.h"


// shipping size 0x170
UCLASS(Blueprintable, BlueprintType)
class SANDBOXENGINE_API USandboxProjectQuestData : public USandboxProjectData
{
	GENERATED_BODY()

public:
	UPROPERTY()
	FAAQuestFullTable QuestData; // 0x0150
};
