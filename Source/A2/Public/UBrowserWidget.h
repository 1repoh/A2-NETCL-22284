// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Blueprint/UserWidget.h"
#include "UBrowserWidget.generated.h"

class UWebBrowser;

// shipping size 0x2E8
UCLASS(Blueprintable, BlueprintType, EditInlineNew)
class A2_API UBrowserWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeConstruct() override;
	UPROPERTY(EditAnywhere, Instanced, Category="A2")
	TObjectPtr<UWebBrowser> Browser; // 0x02E0
};
