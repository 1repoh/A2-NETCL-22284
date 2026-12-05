// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Components/WidgetComponent.h"
#include "UDataTableWidgetComponent.generated.h"


// shipping size 0x690
UCLASS(Blueprintable, BlueprintType, Config=Engine, EditInlineNew)
class A2_API UDataTableWidgetComponent : public UWidgetComponent
{
	GENERATED_BODY()

public:
	UDataTableWidgetComponent();

	virtual void BeginPlay() override;
	virtual void OnVisibilityChanged() override;
	virtual void DrawWidgetToRenderTarget(float DeltaTime) override;
};
