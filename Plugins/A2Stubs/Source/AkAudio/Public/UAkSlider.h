// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AkAudioTypes.h"
#include "Components/Widget.h"
#include "Styling/SlateTypes.h"
#include "Types/SlateEnums.h"
#include "UObject/NoExportTypes.h"
#include "UAkSlider.generated.h"


// shipping size 0x760
UCLASS(Blueprintable, BlueprintType, Config=Editor, DefaultConfig)
class AKAUDIO_API UAkSlider : public UWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, Category="A2")
	float Value = 0.f; // 0x0178
	UPROPERTY()
	UWidget::FGetFloat ValueDelegate; // 0x017C
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FSliderStyle WidgetStyle; // 0x0190
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TEnumAsByte<EOrientation> Orientation; // 0x0690
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FLinearColor SliderBarColor; // 0x0694
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FLinearColor SliderHandleColor; // 0x06A4
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	bool IndentHandle = false; // 0x06B4
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	bool Locked = false; // 0x06B5
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	float StepSize = 0.f; // 0x06B8
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	bool IsFocusable = false; // 0x06BC
	UPROPERTY(VisibleAnywhere, Category="A2")
	FAkPropertyToControl ThePropertyToControl; // 0x06C0
	UPROPERTY(VisibleAnywhere, Config, Category="A2")
	FAkWwiseItemToControl ItemToControl; // 0x06D0
	UPROPERTY(BlueprintAssignable)
	FAkOnFloatValueChangedEvent OnValueChanged; // 0x0710
	UPROPERTY(BlueprintAssignable)
	FOnItemDropDetected OnItemDropped; // 0x0720
	UPROPERTY(BlueprintAssignable)
	FOnPropertyDropDetected OnPropertyDropped; // 0x0730

	UFUNCTION(BlueprintPure, Category="A2")
	FGuid GetAkSliderItemId() const; // thunk 0x145253d80
	UFUNCTION(BlueprintPure, Category="A2")
	FString GetAkSliderItemProperty() const; // thunk 0x145253dc0
	UFUNCTION(BlueprintPure, Category="A2")
	float GetValue() const; // thunk 0x145254880
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetAkSliderItemId(const FGuid& ItemId); // thunk 0x145254a30
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetAkSliderItemProperty(const FString& ItemProperty); // thunk 0x145254ad0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetIndentHandle(bool InValue); // thunk 0x145255210
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetLocked(bool InValue); // thunk 0x1452552a0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetSliderBarColor(const FLinearColor& InValue); // thunk 0x145255770
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetSliderHandleColor(const FLinearColor& InValue); // thunk 0x145255800
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetStepSize(float InValue); // thunk 0x145255890
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetValue(float InValue); // thunk 0x145255c00

	// stand-in: skip the real class's native (non-property) export data
	virtual void Serialize(FArchive& Ar) override;
};
