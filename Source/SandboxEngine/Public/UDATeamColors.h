// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "SandboxEngineTypes.h"
#include "UDATeamColors.generated.h"


// shipping size 0x40
UCLASS(Blueprintable, BlueprintType)
class SANDBOXENGINE_API UDATeamColors : public UDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TArray<FTeamColor> TeamColors; // 0x0030
};
