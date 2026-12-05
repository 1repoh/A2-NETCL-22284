// @reconstructed
// NOTE: Done: all 25 UFUNCTIONs, NativeConstruct (slot 108, 0x1454b5f50) and NativeTick (slot 110, 0x1454b5fb0, plain Super).
// NOTE: The real vtable is 0x1485259d0 (decomp/virtuals is wrong: the ctor was inlined). No native ctor body.
// NOTE: Findings: 0x1432aba80 = UInvalidationBox::InvalidateCache; 0x1432ac080 = UWidget::IsVisible; 0x1432f5140 = UWidget::Invalidate
// NOTE: (called with LayoutAndVolatility = InvalidateLayoutAndVolatility); 0x1432c0f90 = UTextBlock::SetColorAndOpacity;
// NOTE: 0x1432c0f60 = UImage::SetColorAndOpacity; 0x1432a5b80 = UImage::GetColorAndOpacity; 0x1432a6b30 = UImage::GetDynamicMaterial;
// NOTE: 0x1432c0e10 = UImage::SetBrushResourceObject; 0x143b27c70 = UMaterialInstanceDynamic::SetScalarParameterValue;
// NOTE: 0x1432c2ba0 = UWidgetComponent::SetManuallyRedraw; 0x1432c54a0 = UWidgetComponent::SetTickMode.
// NOTE: Shipping quirk kept: SetAwayTeamName checks HomePanel but invalidates AwayPanel.
#include "UScoreboardChildWidget.h"
#include "UTackleballScoreboardWidget.h"
#include "AScoreboard.h"
#include "Components/TextBlock.h"
#include "Components/Image.h"
#include "Components/InvalidationBox.h"
#include "Components/WidgetComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Engine/Texture2D.h"

// slot 108, 0x1454b5f50
void UScoreboardChildWidget::NativeConstruct()
{
	Super::NativeConstruct();
	bShouldRepaint = true;
}

// slot 110, 0x1454b5fb0 (tail-jumps to UUserWidget::NativeTick)
void UScoreboardChildWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
}

// native thunk 0x14533e000
// impl 0x1454b21c0
void UScoreboardChildWidget::InvalidateAndSetRepaint(UInvalidationBox* InvalidationBox)
{
	if (InvalidationBox)
	{
		InvalidationBox->InvalidateCache();
		bShouldRepaint = true;
	}
}

// native thunk 0x14533e3c0
// impl 0x1454c09d0
void UScoreboardChildWidget::RepaintScoreboard()
{
	InvalidateLayoutAndVolatility();
	bShouldRepaint = false;
}

// native thunk 0x14533e4e0
// impl 0x1454c2580
void UScoreboardChildWidget::SetActiveMessageText(const FText& type)
{
	if (ActiveMessage && MainInvalidation)
	{
		ActiveMessage->SetText(type);
		if (IsVisible())
		{
			InvalidateAndSetRepaint(MainInvalidation);
		}
	}
}

// native thunk 0x14533e590
// impl 0x1454c27a0
void UScoreboardChildWidget::SetArenaNameText(const FText& type)
{
	if (ArenaName && MainInvalidation)
	{
		ArenaName->SetText(type);
		if (IsVisible())
		{
			InvalidateAndSetRepaint(MainInvalidation);
		}
	}
}

// native thunk 0x14533e640
// impl 0x1454c29a0
void UScoreboardChildWidget::SetAwayColor(const FSlateColor& Color)
{
	if (AwayPlayerCountText)
	{
		AwayPlayerCountText->SetColorAndOpacity(Color);
	}
	if (AwayRoundCountText)
	{
		AwayRoundCountText->SetColorAndOpacity(Color);
	}
	if (AwayBG)
	{
		AwayBG->SetColorAndOpacity(Color.GetSpecifiedColor());
	}
	if (AwayPanel && IsVisible())
	{
		InvalidateAndSetRepaint(AwayPanel);
	}
}

// native thunk 0x14533e780
// impl 0x1454c2c70
void UScoreboardChildWidget::SetAwayRoundCountText(const FText& type)
{
	if (AwayRoundCountText && TeamSizesPanel)
	{
		AwayRoundCountText->SetText(type);
		if (IsVisible())
		{
			InvalidateAndSetRepaint(TeamSizesPanel);
		}
	}
}

// native thunk 0x14533e830
// impl 0x1454c2e70
void UScoreboardChildWidget::SetAwayScore(const FText& score)
{
	if (AwayScore && AwayPanel)
	{
		AwayScore->SetText(score);
		if (IsVisible())
		{
			InvalidateAndSetRepaint(AwayPanel);
		}
	}
}

// native thunk 0x14533e990
// impl 0x1454c3110
void UScoreboardChildWidget::SetAwayTeamImage(UTexture2D* Texture)
{
	if (AwayTeamImage && MainInvalidation)
	{
		if (!StoredAwayResource)
		{
			StoredAwayResource = AwayTeamImage->GetBrush().GetResourceObject();
		}
		AwayTeamImage->SetBrushFromTexture(Texture, false);
		if (IsVisible())
		{
			InvalidateAndSetRepaint(MainInvalidation);
		}
	}
}

// native thunk 0x14533ea20
// impl 0x1454c32f0
void UScoreboardChildWidget::SetAwayTeamImageByLogoIndex(uint8 Index)
{
	if (AwayTeamImage && MainInvalidation)
	{
		if (!AwayTeamImage->GetDynamicMaterial())
		{
			AwayTeamImage->SetBrushResourceObject(StoredAwayResource);
		}
		UMaterialInstanceDynamic* LogoMaterial = AwayTeamImage->GetDynamicMaterial();
		LogoMaterial->SetScalarParameterValue(FName(TEXT("LogoIndex")), (float)Index);
		if (IsVisible())
		{
			InvalidateAndSetRepaint(MainInvalidation);
		}
	}
}

// native thunk 0x14533eaa0
// impl 0x1454c3540
void UScoreboardChildWidget::SetAwayTeamName(const FText& name)
{
	if (AwayTeamNameText && HomePanel)
	{
		AwayTeamNameText->SetText(name);
		if (IsVisible())
		{
			InvalidateAndSetRepaint(AwayPanel);
		}
	}
}

// native thunk 0x14533ec00
// impl 0x1454c37e0
void UScoreboardChildWidget::SetAwayTeamSize(const FText& size)
{
	if (AwayPlayerCountText && TeamSizesPanel)
	{
		AwayPlayerCountText->SetText(size);
		if (IsVisible())
		{
			InvalidateAndSetRepaint(TeamSizesPanel);
		}
	}
}

// native thunk 0x14533ed60
// impl 0x1454c3b10
void UScoreboardChildWidget::SetCountdownText(const FText& time)
{
	if (CountdownText && CountdownInvalidationPanel)
	{
		CountdownText->SetText(time);
		if (IsVisible())
		{
			InvalidateAndSetRepaint(CountdownInvalidationPanel);
		}
	}
}

// native thunk 0x14533eec0
// impl 0x1454c3da0
void UScoreboardChildWidget::SetCountdownTextVisibility(bool bNewVisibility)
{
	if (CountdownText && CountdownInvalidationPanel)
	{
		CountdownText->SetVisibility(bNewVisibility ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Hidden);
		if (IsVisible())
		{
			InvalidateAndSetRepaint(CountdownInvalidationPanel);
		}
	}
}

// native thunk 0x14533f070
// impl 0x1454c4b70
void UScoreboardChildWidget::SetGoalInfo(const FText& goalInfo, int32 TeamWhoScored)
{
	if (!GoalInfoText || !GoalInfoInvalidationPanel)
	{
		return;
	}
	GoalInfoText->SetText(goalInfo);
	if (TeamScoredImage)
	{
		UImage* SourceBG = nullptr;
		bool bHasTeam = false;
		if (TeamWhoScored == 0)
		{
			TeamScoredImage->SetBrushFromTexture(ParentWidget->CustomHomeTeamTexture ? ParentWidget->CustomHomeTeamTexture : ParentWidget->HomeTeamTexture, false);
			SourceBG = ParentWidget->HomeBG;
			bHasTeam = true;
		}
		else if (TeamWhoScored == 1)
		{
			TeamScoredImage->SetBrushFromTexture(ParentWidget->CustomAwayTeamTexture ? ParentWidget->CustomAwayTeamTexture : ParentWidget->AwayTeamTexture, false);
			SourceBG = ParentWidget->AwayBG;
			bHasTeam = true;
		}
		if (bHasTeam && TeamScoredBG)
		{
			TeamScoredBG->SetColorAndOpacity(SourceBG ? SourceBG->GetColorAndOpacity() : FLinearColor::White);
		}
	}
	if (IsVisible())
	{
		InvalidateAndSetRepaint(GoalInfoInvalidationPanel);
	}
}

// native thunk 0x14533f2b0
// impl 0x1454c5110
void UScoreboardChildWidget::SetHomeColor(const FSlateColor& Color)
{
	if (HomePlayerCountText)
	{
		HomePlayerCountText->SetColorAndOpacity(Color);
	}
	if (HomeRoundCountText)
	{
		HomeRoundCountText->SetColorAndOpacity(Color);
	}
	if (HomeBG)
	{
		HomeBG->SetColorAndOpacity(Color.GetSpecifiedColor());
	}
	if (HomePanel && IsVisible())
	{
		InvalidateAndSetRepaint(HomePanel);
	}
}

// native thunk 0x14533f3f0
// impl 0x1454c53e0
void UScoreboardChildWidget::SetHomeRoundCountText(const FText& type)
{
	if (HomeRoundCountText && TeamSizesPanel)
	{
		HomeRoundCountText->SetText(type);
		if (IsVisible())
		{
			InvalidateAndSetRepaint(TeamSizesPanel);
		}
	}
}

// native thunk 0x14533f4a0
// impl 0x1454c55e0
void UScoreboardChildWidget::SetHomeScore(const FText& score)
{
	if (HomeScore && HomePanel)
	{
		HomeScore->SetText(score);
		if (IsVisible())
		{
			InvalidateAndSetRepaint(HomePanel);
		}
	}
}

// native thunk 0x14533f600
// impl 0x1454c5880
void UScoreboardChildWidget::SetHomeTeamImage(UTexture2D* Texture)
{
	if (HomeTeamImage && MainInvalidation)
	{
		if (!StoredHomeResource)
		{
			StoredHomeResource = HomeTeamImage->GetBrush().GetResourceObject();
		}
		HomeTeamImage->SetBrushFromTexture(Texture, false);
		if (IsVisible())
		{
			InvalidateAndSetRepaint(MainInvalidation);
		}
	}
}

// native thunk 0x14533f690
// impl 0x1454c5a50
void UScoreboardChildWidget::SetHomeTeamImageByLogoIndex(uint8 Index)
{
	if (HomeTeamImage && MainInvalidation)
	{
		if (!HomeTeamImage->GetDynamicMaterial())
		{
			HomeTeamImage->SetBrushResourceObject(StoredHomeResource);
		}
		UMaterialInstanceDynamic* LogoMaterial = HomeTeamImage->GetDynamicMaterial();
		LogoMaterial->SetScalarParameterValue(FName(TEXT("LogoIndex")), (float)Index);
		if (IsVisible())
		{
			InvalidateAndSetRepaint(MainInvalidation);
		}
	}
}

// native thunk 0x14533f710
// impl 0x1454c5c90
void UScoreboardChildWidget::SetHomeTeamName(const FText& name)
{
	if (HomeTeamNameText && HomePanel)
	{
		HomeTeamNameText->SetText(name);
		if (IsVisible())
		{
			InvalidateAndSetRepaint(HomePanel);
		}
	}
}

// native thunk 0x14533f870
// impl 0x1454c5f30
void UScoreboardChildWidget::SetHomeTeamSize(const FText& size)
{
	if (HomePlayerCountText && TeamSizesPanel)
	{
		HomePlayerCountText->SetText(size);
		if (IsVisible())
		{
			InvalidateAndSetRepaint(TeamSizesPanel);
		}
	}
}

// native thunk 0x14533f9d0
// impl 0x1454c61d0
void UScoreboardChildWidget::SetInactiveMessageText(const FText& type)
{
	if (InactiveGameMessage && GoalInfoInvalidationPanel)
	{
		InactiveGameMessage->SetText(type);
		if (IsVisible())
		{
			InvalidateAndSetRepaint(GoalInfoInvalidationPanel);
		}
	}
}

// native thunk 0x14533fa80
// impl 0x1454c6d20
void UScoreboardChildWidget::SetManuallyRedraw(bool bManuallyRedraw)
{
	if (ParentWidget)
	{
		ParentWidget->Scoreboard->WidgetComponent->SetManuallyRedraw(bManuallyRedraw);
		if (bManuallyRedraw)
		{
			ParentWidget->Scoreboard->WidgetComponent->SetTickMode(ETickMode::Disabled);
			ParentWidget->bShouldRepaint = true;
		}
		else
		{
			ParentWidget->Scoreboard->WidgetComponent->SetTickMode(ETickMode::Automatic);
		}
	}
}

// native thunk 0x14533fcf0
// impl 0x1454c87a0
void UScoreboardChildWidget::SetRoundTypeText(const FText& type)
{
	if (RoundTypeText && TeamSizesPanel)
	{
		RoundTypeText->SetText(type);
		if (IsVisible())
		{
			InvalidateAndSetRepaint(TeamSizesPanel);
		}
	}
}

// native thunk 0x14533fe70
// impl 0x1454c9280
void UScoreboardChildWidget::SetTotalRoundCountText(const FText& type)
{
	if (TotalRoundCountText && TeamSizesPanel)
	{
		TotalRoundCountText->SetText(type);
		if (IsVisible())
		{
			InvalidateAndSetRepaint(TeamSizesPanel);
		}
	}
}
