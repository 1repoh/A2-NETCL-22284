// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AkAudioTypes.h"
#include "Components/ContentWidget.h"
#include "Styling/SlateTypes.h"
#include "Types/SlateEnums.h"
#include "UObject/NoExportTypes.h"
#include "UAkCheckBox.generated.h"


// shipping size 0xFE0
UCLASS(Blueprintable, BlueprintType, Config=Editor, DefaultConfig)
class AKAUDIO_API UAkCheckBox : public UContentWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, Category="A2")
	ECheckBoxState CheckedState; // 0x0418
	UPROPERTY()
	UWidget::FGetCheckBoxState CheckedStateDelegate; // 0x041C
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FCheckBoxStyle WidgetStyle; // 0x0430
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TEnumAsByte<EHorizontalAlignment> HorizontalAlignment; // 0x0F00
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	bool IsFocusable = false; // 0x0F01
	UPROPERTY(EditAnywhere, Category="A2")
	FAkBoolPropertyToControl ThePropertyToControl; // 0x0F08
	UPROPERTY(VisibleAnywhere, Config, Category="A2")
	FAkWwiseItemToControl ItemToControl; // 0x0F18
	UPROPERTY(BlueprintAssignable)
	FAkOnCheckBoxComponentStateChanged AkOnCheckStateChanged; // 0x0F58
	UPROPERTY(BlueprintAssignable)
	FOnWwiseItemDropDetected OnItemDropped; // 0x0F68
	UPROPERTY(BlueprintAssignable)
	FOnBoolPropertyDropDetected OnPropertyDropped; // 0x0F78

	UFUNCTION(BlueprintPure, Category="A2")
	FGuid GetAkItemId() const; // thunk 0x145240800
	UFUNCTION(BlueprintPure, Category="A2")
	FString GetAkProperty() const; // thunk 0x145240840
	UFUNCTION(BlueprintPure, Category="A2")
	ECheckBoxState GetCheckedState() const; // thunk 0x1452408d0
	UFUNCTION(BlueprintPure, Category="A2")
	bool IsChecked() const; // thunk 0x1452409f0
	UFUNCTION(BlueprintPure, Category="A2")
	bool IsPressed() const; // thunk 0x145240a20
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetAkBoolProperty(const FString& ItemProperty); // thunk 0x1452418b0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetAkItemId(const FGuid& ItemId); // thunk 0x145241950
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetCheckedState(ECheckBoxState InCheckedState); // thunk 0x145241a70
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetIsChecked(bool InIsChecked); // thunk 0x145241e00

	// stand-in: skip the real class's native (non-property) export data
	virtual void Serialize(FArchive& Ar) override;
};
