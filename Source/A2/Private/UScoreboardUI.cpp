// @reconstructed
// NOTE: complete (bin0 helper #2, 2026-12-05). All 13 UFUNCTIONs, NativeConstruct (0x1454b5f70), NativeTick (0x1454b5fb0: Super-only thunk).
// NOTE: ctor is the UHT default (bShouldRepaint = false). Identified: 0x1432ABA80 = UInvalidationBox::InvalidateCache, 0x1432C0F90 =
// NOTE: UTextBlock::SetColorAndOpacity, 0x1432F5140 = UUserWidget::Invalidate(EInvalidateWidgetReason), UTextBlock vtable +864 = SetText, +712 = SetVisibility.
// NOTE: Several setters call Panel->InvalidateCache() once unchecked and then again via the inlined InvalidateAndSetRepaint (kept as shipped).
#include "UScoreboardUI.h"
#include "Components/TextBlock.h"
#include "Components/InvalidationBox.h"
#include "Components/Image.h"

void UScoreboardUI::NativeConstruct()
{
	Super::NativeConstruct();
	bShouldRepaint = true;
}

void UScoreboardUI::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
}

// native thunk 0x14533e090, impl 0x1454b21f0
void UScoreboardUI::InvalidateAndSetRepaint(UInvalidationBox* InvalidationBox)
{
	if (InvalidationBox)
	{
		InvalidationBox->InvalidateCache();
		bShouldRepaint = true;
	}
}

// native thunk 0x14533e3e0, impl 0x1454c09f0
void UScoreboardUI::RepaintScoreboard()
{
	Invalidate(EInvalidateWidgetReason::LayoutAndVolatility);
	bShouldRepaint = false;
}

// native thunk 0x14533e6e0, impl 0x1454c2a80
void UScoreboardUI::SetAwayColor(const FSlateColor& color)
{
	AwayPlayerCountText->SetColorAndOpacity(color);
	AwayTeamNameText->SetColorAndOpacity(color);
	AwayPanel->InvalidateCache();
	InvalidateAndSetRepaint(AwayPanel);
}

// native thunk 0x14533e8e0, impl 0x1454c2f30
void UScoreboardUI::SetAwayScore(const FText& score)
{
	AwayScore->SetText(score);
	AwayPanel->InvalidateCache();
	InvalidateAndSetRepaint(AwayPanel);
}

// native thunk 0x14533eb50, impl 0x1454c3600
void UScoreboardUI::SetAwayTeamName(const FText& name)
{
	if (AwayTeamNameText)
	{
		AwayTeamNameText->SetText(name);
		InvalidateAndSetRepaint(AwayPanel);
	}
}

// native thunk 0x14533ecb0, impl 0x1454c38a0
void UScoreboardUI::SetAwayTeamSize(const FText& size)
{
	AwayPlayerCountText->SetText(size);
	TeamSizesPanel->InvalidateCache();
	InvalidateAndSetRepaint(TeamSizesPanel);
}

// native thunk 0x14533ee10, impl 0x1454c3bd0
void UScoreboardUI::SetCountdownText(const FText& time)
{
	CountdownText->SetText(time);
	InvalidateAndSetRepaint(CountdownInvalidationPanel);
}

// native thunk 0x14533ef50, impl 0x1454c3e00
void UScoreboardUI::SetCountdownTextVisibility(bool bNewVisibility)
{
	CountdownText->SetVisibility(bNewVisibility ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Hidden);
	InvalidateAndSetRepaint(CountdownInvalidationPanel);
}

// native thunk 0x14533f170, impl 0x1454c4d10
void UScoreboardUI::SetGoalInfo(const FText& goalInfo)
{
	GoalInfoText->SetText(goalInfo);
	InvalidateAndSetRepaint(GoalInfoInvalidationPanel);
}

// native thunk 0x14533f350, impl 0x1454c51f0
void UScoreboardUI::SetHomeColor(const FSlateColor& color)
{
	HomePlayerCountText->SetColorAndOpacity(color);
	HomeTeamNameText->SetColorAndOpacity(color);
	HomePanel->InvalidateCache();
	InvalidateAndSetRepaint(HomePanel);
}

// native thunk 0x14533f550, impl 0x1454c56a0
void UScoreboardUI::SetHomeScore(const FText& score)
{
	HomeScore->SetText(score);
	HomePanel->InvalidateCache();
	InvalidateAndSetRepaint(HomePanel);
}

// native thunk 0x14533f7c0, impl 0x1454c5d50
void UScoreboardUI::SetHomeTeamName(const FText& name)
{
	if (HomeTeamNameText)
	{
		HomeTeamNameText->SetText(name);
		InvalidateAndSetRepaint(HomePanel);
	}
}

// native thunk 0x14533f920, impl 0x1454c5ff0
void UScoreboardUI::SetHomeTeamSize(const FText& size)
{
	HomePlayerCountText->SetText(size);
	TeamSizesPanel->InvalidateCache();
	InvalidateAndSetRepaint(TeamSizesPanel);
}
