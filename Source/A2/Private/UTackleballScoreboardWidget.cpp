// @reconstructed
// NOTE: complete (bin0 helper #2, 2026-12-05). All 28 native UFUNCTIONs, NativeConstruct (0x1454b5f90), NativeTick (0x1454b5fb0: Super-only thunk).
// NOTE: ctor is the UHT default (logo indices 0, everything else null). The per-text setters are UScoreboardChildWidget's methods inlined
// NOTE: into a loop over ChildWidgets (offsets checked against the child's members), then bShouldRepaint = true.
// NOTE: Get*TeamColors return FSlateColor() (magenta 1,0,1,1) when the BG image is null. Shipping asymmetry kept: SetHomeTeamImage and
// NOTE: SetHomeTeamImageByLogoIndex invalidate their own panel without the IsVisible() check that the Away versions do.
#include "UTackleballScoreboardWidget.h"
#include "UScoreboardChildWidget.h"
#include "AScoreboard.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "Components/InvalidationBox.h"
#include "Components/WidgetSwitcher.h"
#include "Components/WidgetComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Engine/Texture2D.h"

void UTackleballScoreboardWidget::NativeConstruct()
{
	Super::NativeConstruct();
	bShouldRepaint = true;
}

void UTackleballScoreboardWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
}

// native thunk 0x1453426a0, impl 0x1454ac470
FSlateColor UTackleballScoreboardWidget::GetAwayTeamColors() const
{
	if (AwayBG)
	{
		return FSlateColor(AwayBG->GetColorAndOpacity());
	}
	return FSlateColor();
}

// native thunk 0x1453426e0, impl 0x1454ae6b0
FSlateColor UTackleballScoreboardWidget::GetHomeTeamColors() const
{
	if (HomeBG)
	{
		return FSlateColor(HomeBG->GetColorAndOpacity());
	}
	return FSlateColor();
}

// native thunk 0x145342b20, impl 0x1454b2220
void UTackleballScoreboardWidget::InvalidateAndSetRepaint(UInvalidationBox* InvalidationBox)
{
	if (InvalidationBox)
	{
		InvalidationBox->InvalidateCache();
		bShouldRepaint = true;
	}
}

// native thunk 0x145342bb0, impl 0x1454b3060
bool UTackleballScoreboardWidget::IsCountdownTextVisible()
{
	for (UScoreboardChildWidget* Child : ChildWidgets)
	{
		if (Child->IsVisible() && Child->CountdownText)
		{
			return Child->CountdownText->IsVisible();
		}
	}
	return false;
}

// native thunk 0x145342d30, impl 0x1454c0a10
void UTackleballScoreboardWidget::RepaintScoreboard()
{
	Invalidate(EInvalidateWidgetReason::LayoutAndVolatility);
	bShouldRepaint = false;
}

// native thunk 0x145342f90, impl 0x1454c2640
void UTackleballScoreboardWidget::SetActiveMessageText(const FText& Message)
{
	for (UScoreboardChildWidget* Child : ChildWidgets)
	{
		if (Child)
		{
			Child->SetActiveMessageText(Message);
		}
	}
	bShouldRepaint = true;
}

// native thunk 0x145343040, impl 0x1454c2860
void UTackleballScoreboardWidget::SetArenaNameText(const FText& ArenaName)
{
	for (UScoreboardChildWidget* Child : ChildWidgets)
	{
		if (Child)
		{
			Child->SetArenaNameText(ArenaName);
		}
	}
	bShouldRepaint = true;
}

// native thunk 0x1453430f0, impl 0x1454c2b00
void UTackleballScoreboardWidget::SetAwayColor(const FSlateColor& Color)
{
	if (AwayBG)
	{
		AwayBG->SetColorAndOpacity(Color.GetSpecifiedColor());
	}
	for (UScoreboardChildWidget* Child : ChildWidgets)
	{
		if (Child)
		{
			Child->SetAwayColor(Color);
		}
	}
	bShouldRepaint = true;
}

// native thunk 0x145343190, impl 0x1454c2d30
void UTackleballScoreboardWidget::SetAwayRoundsWon(const FText& Rounds)
{
	for (UScoreboardChildWidget* Child : ChildWidgets)
	{
		if (Child)
		{
			Child->SetAwayRoundCountText(Rounds);
		}
	}
	bShouldRepaint = true;
}

// native thunk 0x145343240, impl 0x1454c2fd0
void UTackleballScoreboardWidget::SetAwayScore(const FText& score)
{
	for (UScoreboardChildWidget* Child : ChildWidgets)
	{
		if (Child)
		{
			Child->SetAwayScore(score);
		}
	}
	bShouldRepaint = true;
}

// native thunk 0x1453432f0, impl 0x1454c31a0
void UTackleballScoreboardWidget::SetAwayTeamImage(UTexture2D* Texture)
{
	for (UScoreboardChildWidget* Child : ChildWidgets)
	{
		Child->SetAwayTeamImage(Texture);
	}
	CustomAwayTeamTexture = Texture;
	if (InvalidationPanel)
	{
		if (AwayTeamImage)
		{
			if (!StoredAwayResource)
			{
				StoredAwayResource = AwayTeamImage->GetBrush().GetResourceObject();
			}
			AwayTeamImage->SetBrushFromTexture(Texture, false);
		}
		if (IsVisible())
		{
			InvalidateAndSetRepaint(InvalidationPanel);
		}
	}
	bShouldRepaint = true;
}

// native thunk 0x145343380, impl 0x1454c33b0
void UTackleballScoreboardWidget::SetAwayTeamImageByLogoIndex(uint8 Index)
{
	for (UScoreboardChildWidget* Child : ChildWidgets)
	{
		Child->SetAwayTeamImageByLogoIndex(Index);
	}
	if (AwayTeamImage && InvalidationPanel)
	{
		if (!AwayTeamImage->GetDynamicMaterial())
		{
			AwayTeamImage->SetBrushResourceObject(StoredAwayResource);
		}
		UMaterialInstanceDynamic* LogoMaterial = AwayTeamImage->GetDynamicMaterial();
		LogoMaterial->SetScalarParameterValue(FName("LogoIndex"), (float)Index);
		if (IsVisible())
		{
			InvalidateAndSetRepaint(InvalidationPanel);
		}
	}
	bShouldRepaint = true;
}

// native thunk 0x145343400, impl 0x1454c36a0
void UTackleballScoreboardWidget::SetAwayTeamName(const FText& name)
{
	for (UScoreboardChildWidget* Child : ChildWidgets)
	{
		if (Child)
		{
			Child->SetAwayTeamName(name);
		}
	}
	bShouldRepaint = true;
}

// native thunk 0x1453434b0, impl 0x1454c3940
void UTackleballScoreboardWidget::SetAwayTeamSize(const FText& size)
{
	for (UScoreboardChildWidget* Child : ChildWidgets)
	{
		if (Child)
		{
			Child->SetAwayTeamSize(size);
		}
	}
	bShouldRepaint = true;
}

// native thunk 0x1453435e0, impl 0x1454c3c60
void UTackleballScoreboardWidget::SetCountdownText(const FText& time)
{
	for (UScoreboardChildWidget* Child : ChildWidgets)
	{
		if (Child)
		{
			Child->SetCountdownText(time);
		}
	}
	bShouldRepaint = true;
}

// native thunk 0x145343690, impl 0x1454c3e40
void UTackleballScoreboardWidget::SetCountdownTextVisibility(bool bNewVisibility)
{
	for (UScoreboardChildWidget* Child : ChildWidgets)
	{
		if (Child)
		{
			Child->SetCountdownTextVisibility(bNewVisibility);
		}
	}
	bShouldRepaint = true;
}

// native thunk 0x145343840, impl 0x1454c4da0
void UTackleballScoreboardWidget::SetGoalInfo(const FText& goalInfo, int32 TeamWhoScored)
{
	for (UScoreboardChildWidget* Child : ChildWidgets)
	{
		if (Child)
		{
			Child->SetGoalInfo(goalInfo, TeamWhoScored);
		}
	}
	bShouldRepaint = true;
}

// native thunk 0x1453439d0, impl 0x1454c5270
void UTackleballScoreboardWidget::SetHomeColor(const FSlateColor& Color)
{
	if (HomeBG)
	{
		HomeBG->SetColorAndOpacity(Color.GetSpecifiedColor());
	}
	for (UScoreboardChildWidget* Child : ChildWidgets)
	{
		if (Child)
		{
			Child->SetHomeColor(Color);
		}
	}
	bShouldRepaint = true;
}

// native thunk 0x145343a70, impl 0x1454c54a0
void UTackleballScoreboardWidget::SetHomeRoundsWon(const FText& Rounds)
{
	for (UScoreboardChildWidget* Child : ChildWidgets)
	{
		if (Child)
		{
			Child->SetHomeRoundCountText(Rounds);
		}
	}
	bShouldRepaint = true;
}

// native thunk 0x145343b20, impl 0x1454c5740
void UTackleballScoreboardWidget::SetHomeScore(const FText& score)
{
	for (UScoreboardChildWidget* Child : ChildWidgets)
	{
		if (Child)
		{
			Child->SetHomeScore(score);
		}
	}
	bShouldRepaint = true;
}

// native thunk 0x145343bd0, impl 0x1454c5910
void UTackleballScoreboardWidget::SetHomeTeamImage(UTexture2D* Texture)
{
	for (UScoreboardChildWidget* Child : ChildWidgets)
	{
		Child->SetHomeTeamImage(Texture);
	}
	CustomHomeTeamTexture = Texture;
	if (InvalidationPanel)
	{
		if (HomeTeamImage)
		{
			if (!StoredHomeResource)
			{
				StoredHomeResource = HomeTeamImage->GetBrush().GetResourceObject();
			}
			HomeTeamImage->SetBrushFromTexture(Texture, false);
		}
		InvalidateAndSetRepaint(InvalidationPanel); // no IsVisible() check here in shipping (the Away version has one)
	}
	bShouldRepaint = true;
}

// native thunk 0x145343c60, impl 0x1454c5b10
void UTackleballScoreboardWidget::SetHomeTeamImageByLogoIndex(uint8 Index)
{
	for (UScoreboardChildWidget* Child : ChildWidgets)
	{
		Child->SetHomeTeamImageByLogoIndex(Index);
	}
	if (HomeTeamImage && InvalidationPanel)
	{
		if (!HomeTeamImage->GetDynamicMaterial())
		{
			HomeTeamImage->SetBrushResourceObject(StoredHomeResource);
		}
		UMaterialInstanceDynamic* LogoMaterial = HomeTeamImage->GetDynamicMaterial();
		LogoMaterial->SetScalarParameterValue(FName("LogoIndex"), (float)Index);
		InvalidateAndSetRepaint(InvalidationPanel); // no IsVisible() check here in shipping (the Away version has one)
	}
	bShouldRepaint = true;
}

// native thunk 0x145343ce0, impl 0x1454c5df0
void UTackleballScoreboardWidget::SetHomeTeamName(const FText& name)
{
	for (UScoreboardChildWidget* Child : ChildWidgets)
	{
		if (Child)
		{
			Child->SetHomeTeamName(name);
		}
	}
	bShouldRepaint = true;
}

// native thunk 0x145343d90, impl 0x1454c6090
void UTackleballScoreboardWidget::SetHomeTeamSize(const FText& size)
{
	for (UScoreboardChildWidget* Child : ChildWidgets)
	{
		if (Child)
		{
			Child->SetHomeTeamSize(size);
		}
	}
	bShouldRepaint = true;
}

// native thunk 0x145343e40, impl 0x1454c6290
void UTackleballScoreboardWidget::SetInactiveMessageText(const FText& InactiveMessage)
{
	for (UScoreboardChildWidget* Child : ChildWidgets)
	{
		if (Child)
		{
			Child->SetInactiveMessageText(InactiveMessage);
		}
	}
	bShouldRepaint = true;
}

// native thunk 0x145343ef0, impl 0x1454c6d90
void UTackleballScoreboardWidget::SetManuallyRedraw(bool bManuallyRedraw)
{
	Scoreboard->WidgetComponent->SetManuallyRedraw(bManuallyRedraw);
	if (bManuallyRedraw)
	{
		Scoreboard->WidgetComponent->SetTickMode(ETickMode::Disabled);
		bShouldRepaint = true;
	}
	else
	{
		Scoreboard->WidgetComponent->SetTickMode(ETickMode::Automatic);
	}
}

// native thunk 0x145344010, impl 0x1454c8660
void UTackleballScoreboardWidget::SetRoundType(const FText& name)
{
	for (UScoreboardChildWidget* Child : ChildWidgets)
	{
		if (Child)
		{
			Child->SetRoundTypeText(name);
		}
	}
	bShouldRepaint = true;
}

// native thunk 0x145344150, impl 0x1454c9140
void UTackleballScoreboardWidget::SetTotalRoundCount(const FText& name)
{
	for (UScoreboardChildWidget* Child : ChildWidgets)
	{
		if (Child)
		{
			Child->SetTotalRoundCountText(name);
		}
	}
	bShouldRepaint = true;
}
