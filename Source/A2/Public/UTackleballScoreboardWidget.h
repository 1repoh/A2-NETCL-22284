// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Blueprint/UserWidget.h"
#include "Styling/SlateColor.h"
#include "UTackleballScoreboardWidget.generated.h"

class AScoreboard;
class UImage;
class UInvalidationBox;
class UObject;
class UScoreboardChildWidget;
class UTexture2D;
class UWidgetSwitcher;

// shipping size 0x398
UCLASS(Blueprintable, BlueprintType, EditInlineNew)
class A2_API UTackleballScoreboardWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	UPROPERTY()
	TObjectPtr<AScoreboard> Scoreboard; // 0x02E0
	UPROPERTY()
	uint8 AwayTeamLogoIndex = 0; // 0x02E8
	UPROPERTY()
	uint8 HomeTeamLogoIndex = 0; // 0x02E9
	UPROPERTY()
	TObjectPtr<UObject> StoredHomeResource; // 0x02F0
	UPROPERTY()
	TObjectPtr<UObject> StoredAwayResource; // 0x02F8
	UPROPERTY()
	TObjectPtr<UTexture2D> HomeTeamTexture; // 0x0300
	UPROPERTY()
	TObjectPtr<UTexture2D> AwayTeamTexture; // 0x0308
	UPROPERTY()
	TObjectPtr<UTexture2D> CustomHomeTeamTexture; // 0x0310
	UPROPERTY()
	TObjectPtr<UTexture2D> CustomAwayTeamTexture; // 0x0318
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UInvalidationBox> InvalidationPanel; // 0x0320
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UWidgetSwitcher> ScoreboardSwitcher; // 0x0328
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UScoreboardChildWidget> ScoreboardUI; // 0x0330
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UScoreboardChildWidget> ActiveMessage; // 0x0338
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UScoreboardChildWidget> PregameBoard; // 0x0340
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UScoreboardChildWidget> Sideboard; // 0x0348
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UScoreboardChildWidget> Goal; // 0x0350
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UScoreboardChildWidget> EmptyArena; // 0x0358
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UImage> HomeTeamImage; // 0x0360
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UImage> AwayTeamImage; // 0x0368
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UImage> HomeBG; // 0x0370
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UImage> AwayBG; // 0x0378
	UPROPERTY()
	TArray<TObjectPtr<UScoreboardChildWidget>> ChildWidgets; // 0x0380
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool bShouldRepaint = false; // 0x0390

	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void AwayTeamScored();
	UFUNCTION(BlueprintPure, Category="A2")
	FSlateColor GetAwayTeamColors() const; // thunk 0x1453426a0
	UFUNCTION(BlueprintPure, Category="A2")
	FSlateColor GetHomeTeamColors() const; // thunk 0x1453426e0
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void HomeTeamScored();
	UFUNCTION(BlueprintCallable, Category="A2")
	void InvalidateAndSetRepaint(UInvalidationBox* InvalidationBox); // thunk 0x145342b20
	UFUNCTION(BlueprintCallable, Category="A2")
	bool IsCountdownTextVisible(); // thunk 0x145342bb0
	UFUNCTION(BlueprintCallable, Category="A2")
	void RepaintScoreboard(); // thunk 0x145342d30
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetActiveMessageText(const FText& Message); // thunk 0x145342f90
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetArenaNameText(const FText& ArenaName); // thunk 0x145343040
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetAwayColor(const FSlateColor& Color); // thunk 0x1453430f0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetAwayRoundsWon(const FText& Rounds); // thunk 0x145343190
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetAwayScore(const FText& score); // thunk 0x145343240
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetAwayTeamImage(UTexture2D* Texture); // thunk 0x1453432f0
	UFUNCTION()
	void SetAwayTeamImageByLogoIndex(uint8 Index); // thunk 0x145343380
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetAwayTeamName(const FText& name); // thunk 0x145343400
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetAwayTeamSize(const FText& size); // thunk 0x1453434b0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetCountdownText(const FText& time); // thunk 0x1453435e0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetCountdownTextVisibility(bool bNewVisibility); // thunk 0x145343690
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetGoalInfo(const FText& goalInfo, int32 TeamWhoScored); // thunk 0x145343840
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetHomeColor(const FSlateColor& Color); // thunk 0x1453439d0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetHomeRoundsWon(const FText& Rounds); // thunk 0x145343a70
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetHomeScore(const FText& score); // thunk 0x145343b20
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetHomeTeamImage(UTexture2D* Texture); // thunk 0x145343bd0
	UFUNCTION()
	void SetHomeTeamImageByLogoIndex(uint8 Index); // thunk 0x145343c60
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetHomeTeamName(const FText& name); // thunk 0x145343ce0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetHomeTeamSize(const FText& size); // thunk 0x145343d90
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetInactiveMessageText(const FText& InactiveMessage); // thunk 0x145343e40
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetManuallyRedraw(bool bManuallyRedraw); // thunk 0x145343ef0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetRoundType(const FText& name); // thunk 0x145344010
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetTotalRoundCount(const FText& name); // thunk 0x145344150
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void WidgetChanged(int32 Index);

protected:
	virtual void NativeConstruct() override; // 0x1454b5f90
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override; // 0x1454b5fb0 (Super only)
};
