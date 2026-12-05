// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Blueprint/UserWidget.h"
#include "Styling/SlateColor.h"
#include "UScoreboardUI.generated.h"

class UImage;
class UInvalidationBox;
class UTextBlock;

// shipping size 0x380
UCLASS(Blueprintable, BlueprintType, EditInlineNew)
class A2_API UScoreboardUI : public UUserWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UTextBlock> HomeTeamNameText; // 0x02E0
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UTextBlock> AwayTeamNameText; // 0x02E8
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UTextBlock> HomePlayerCountText; // 0x02F0
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UTextBlock> AwayPlayerCountText; // 0x02F8
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UTextBlock> CountdownText; // 0x0300
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UTextBlock> GoalInfoText; // 0x0308
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UTextBlock> HomeScore; // 0x0310
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UTextBlock> AwayScore; // 0x0318
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UTextBlock> RoundTypeText; // 0x0320
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UTextBlock> TotalRoundCountText; // 0x0328
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UTextBlock> HomeRoundCountText; // 0x0330
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UTextBlock> AwayRoundCountText; // 0x0338
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UImage> HomeTeamImage; // 0x0340
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UImage> AwayTeamImage; // 0x0348
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UInvalidationBox> HomePanel; // 0x0350
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UInvalidationBox> AwayPanel; // 0x0358
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UInvalidationBox> TeamSizesPanel; // 0x0360
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UInvalidationBox> CountdownInvalidationPanel; // 0x0368
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UInvalidationBox> GoalInfoInvalidationPanel; // 0x0370
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool bShouldRepaint = false; // 0x0378

	UFUNCTION(BlueprintCallable, Category="A2")
	void InvalidateAndSetRepaint(UInvalidationBox* InvalidationBox); // thunk 0x14533e090
	UFUNCTION(BlueprintCallable, Category="A2")
	void RepaintScoreboard(); // thunk 0x14533e3e0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetAwayColor(const FSlateColor& color); // thunk 0x14533e6e0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetAwayScore(const FText& score); // thunk 0x14533e8e0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetAwayTeamName(const FText& name); // thunk 0x14533eb50
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetAwayTeamSize(const FText& size); // thunk 0x14533ecb0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetCountdownText(const FText& time); // thunk 0x14533ee10
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetCountdownTextVisibility(bool bNewVisibility); // thunk 0x14533ef50
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetGoalInfo(const FText& goalInfo); // thunk 0x14533f170
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetHomeColor(const FSlateColor& color); // thunk 0x14533f350
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetHomeScore(const FText& score); // thunk 0x14533f550
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetHomeTeamName(const FText& name); // thunk 0x14533f7c0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetHomeTeamSize(const FText& size); // thunk 0x14533f920

protected:
	virtual void NativeConstruct() override; // 0x1454b5f70
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override; // 0x1454b5fb0 (Super only)
};
