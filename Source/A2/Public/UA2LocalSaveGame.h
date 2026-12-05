// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "AAProgressionTypes.h"
#include "GameFramework/SaveGame.h"
#include "UObject/NoExportTypes.h"
#include "UA2LocalSaveGame.generated.h"


// shipping size 0xE8
UCLASS(Blueprintable, BlueprintType)
class A2_API UA2LocalSaveGame : public USaveGame
{
	GENERATED_BODY()

public:
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="A2")
	bool AcceptedTOS = false; // 0x0028
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="A2")
	int32 AcceptedTOSVersion = 0; // 0x002C
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="A2")
	bool AcceptedPrivacyPolicy = false; // 0x0030
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="A2")
	int32 AcceptedPrivacyPolicyVersion = 0; // 0x0034
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="A2")
	TSet<FGuid> InteractedQuestKiosks; // 0x0038
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="A2")
	FSandboxStatsStorage SandboxStatsStorage; // 0x0088
};
