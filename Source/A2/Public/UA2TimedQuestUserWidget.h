// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Blueprint/UserWidget.h"
#include "UA2TimedQuestUserWidget.generated.h"

class AVRPawn;
class UScrollBox;
class UTextBlock;

// shipping size 0x338
UCLASS(Blueprintable, BlueprintType, EditInlineNew)
class A2_API UA2TimedQuestUserWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(Transient)
	TMap<TObjectPtr<AVRPawn>, TObjectPtr<UTextBlock>> PlayerData; // 0x02E0
	UPROPERTY(Transient, Instanced)
	TObjectPtr<UScrollBox> PlayerScrollBox; // 0x0330
};
