// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Blueprint/UserWidget.h"
#include "UObject/NoExportTypes.h"
#include "UHUDCanvas.generated.h"

class UProgressBar;
class UTextBlock;

// shipping size 0x330
UCLASS(Blueprintable, BlueprintType, EditInlineNew)
class A2_API UHUDCanvas : public UUserWidget
{
	GENERATED_BODY()

public:
	UHUDCanvas(const FObjectInitializer& ObjectInitializer); // ctor 0x14532a830
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FText speedometerText; // 0x02E0
	UPROPERTY()
	FLinearColor BlueBoostColor; // 0x02F0
	UPROPERTY()
	FLinearColor RedBoostColor; // 0x0300
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UTextBlock> speedTextBlock; // 0x0310
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UProgressBar> boostMeterBar; // 0x0318
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UTextBlock> PacketLossText; // 0x0320
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UTextBlock> NetDebugText; // 0x0328

	UFUNCTION()
	void SetSpeedText(const FText& speed); // thunk 0x14532d3a0

protected:
	virtual void NativeConstruct() override;
};
