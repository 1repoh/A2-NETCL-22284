// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Blueprint/UserWidget.h"
#include "UModerationPanelWidget.generated.h"

class AVRPawn;
class UButton;
class UHorizontalBox;
class UInvalidationBox;
class UTextBlock;
class UVerticalBox;

// shipping size 0x3C8
UCLASS(Blueprintable, BlueprintType, EditInlineNew)
class A2_API UModerationPanelWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UInvalidationBox> MainInvalidation; // 0x02E0
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UVerticalBox> TicketHolderList; // 0x02E8
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UHorizontalBox> PlayerSlot0; // 0x02F0
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UTextBlock> PlayerName0; // 0x02F8
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UButton> ReportButton0; // 0x0300
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UTextBlock> ReportText0; // 0x0308
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UHorizontalBox> PlayerSlot1; // 0x0310
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UTextBlock> PlayerName1; // 0x0318
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UButton> ReportButton1; // 0x0320
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UTextBlock> ReportText1; // 0x0328
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UHorizontalBox> PlayerSlot2; // 0x0330
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UTextBlock> PlayerName2; // 0x0338
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UButton> ReportButton2; // 0x0340
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UTextBlock> ReportText2; // 0x0348
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UHorizontalBox> PlayerSlot3; // 0x0350
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UTextBlock> PlayerName3; // 0x0358
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UButton> ReportButton3; // 0x0360
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UTextBlock> ReportText3; // 0x0368
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UHorizontalBox> PlayerSlot4; // 0x0370
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UTextBlock> PlayerName4; // 0x0378
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UButton> ReportButton4; // 0x0380
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UTextBlock> ReportText4; // 0x0388
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UHorizontalBox> PlayerSlot5; // 0x0390
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UTextBlock> PlayerName5; // 0x0398
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UButton> ReportButton5; // 0x03A0
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UTextBlock> ReportText5; // 0x03A8
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool bShouldRepaint = false; // 0x03B0
	UPROPERTY()
	TArray<TObjectPtr<AVRPawn>> StoredPawnList; // 0x03B8

	UFUNCTION(BlueprintCallable, Category="A2")
	void InvalidateAndSetRepaint(UInvalidationBox* InvalidationBox); // thunk 0x145330a40
	UFUNCTION()
	void OnReportButtonClicked0(); // thunk 0x1453319f0
	UFUNCTION()
	void OnReportButtonClicked1(); // thunk 0x145331a10
	UFUNCTION()
	void OnReportButtonClicked2(); // thunk 0x145331a30
	UFUNCTION()
	void OnReportButtonClicked3(); // thunk 0x145331a50
	UFUNCTION()
	void OnReportButtonClicked4(); // thunk 0x145331a70
	UFUNCTION()
	void OnReportButtonClicked5(); // thunk 0x145331a90
	UFUNCTION(BlueprintCallable, Category="A2")
	void TestFunction(); // thunk 0x145332800
	UFUNCTION(BlueprintCallable, Category="A2")
	void UpdateTicketHoldersList(TArray<AVRPawn*>& PawnList, TArray<FString>& PlayerNameList); // thunk 0x145332840

protected:
	virtual void NativeConstruct() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;
};
