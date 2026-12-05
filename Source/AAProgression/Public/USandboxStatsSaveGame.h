// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AAProgressionTypes.h"
#include "GameFramework/SaveGame.h"
#include "USandboxStatsSaveGame.generated.h"


// shipping size 0x88
UCLASS(Blueprintable, BlueprintType)
class AAPROGRESSION_API USandboxStatsSaveGame : public USaveGame
{
	GENERATED_BODY()

public:
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="A2")
	FSandboxStatsStorage SandboxStatsStorage; // 0x0028
};
