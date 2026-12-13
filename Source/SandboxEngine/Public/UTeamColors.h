// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "SandboxEngineTypes.h"
#include "UObject/NoExportTypes.h"
#include "UTeamColors.generated.h"


// shipping size 0xC8
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class SANDBOXENGINE_API UTeamColors : public UActorComponent
{
	GENERATED_BODY()

public:
	UTeamColors(); // ctor 0x144718280
	UPROPERTY(VisibleAnywhere, Category="A2")
	TArray<FLinearColor> primaryColors; // 0x00A8
	UPROPERTY(VisibleAnywhere, Category="A2")
	TArray<FLinearColor> secondaryColors; // 0x00B8
};
