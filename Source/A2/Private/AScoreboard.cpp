// @reconstructed
// NOTE: Done: all 18 UFUNCTIONs. OnConfigChanged (0x1453a9580) keeps the shipping control flow; the config values come from the
// NOTE:   ModuleState Luau config table (ModuleState+0xE8, lookup 0x14463FE20: found flag +72, value handle +32/+40), which isn't
// NOTE:   reconstructed, so TryGetConfig* below are TODO stand-ins that report "not found".
// NOTE: Left: BeginPlay (0x1453946b0), EndPlay (0x14539e830), Tick (0x1453c76a0) are declared with Super + TODO (queued for IDA).
// NOTE:   BeginPlay: Cast<UTackleballScoreboardWidget>(WidgetComponent->GetWidget()) -> ScoreboardParentWidget, wires textures/logos
// NOTE:   into it, binds two lambdas on PrefabComponent delegates +0x2A8/+0x2C0 (handles +0x378/+0x380), reads the owning AModuleSlot roster
// NOTE:   (ModuleState+0x270) -> UpdateSideboardTeamRoster, then OnConfigChanged(). EndPlay removes those handles and unregisters from
// NOTE:   ModuleState +0x1C8 / +0x80 lists. Tick toggles WidgetComponent/GameTimeComponent activity and GameTimeText visibility.
// NOTE: Left: SetTeamImageFromURL's async texture load (UNetVarImageLoaderCache 0x1453ef720 + continuation 0x1453834d0, not reconstructed);
// NOTE:   RecordForReplay's game time (UGameTimeComponent::GetGameClockMs 0x1453a11d0 is protected).
#include "AScoreboard.h"
#include "AModuleSlot.h"
#include "UModuleState.h"
#include "UTackleballScoreboardWidget.h"
#include "UScoreboardChildWidget.h"
#include "UGameTimeComponent.h"
#include "UA2ReplaySystem.h"
#include "UNetVarImageLoaderCache.h"
#include "Components/WidgetComponent.h"
#include "Components/WidgetSwitcher.h"
#include "Components/TextBlock.h"
#include "Engine/World.h"

namespace
{
	// TODO(ida 0x14463FE20): ModuleState Luau config-table lookup by name (found flag + value). Not reconstructed yet.
	bool TryGetConfigString(UModuleState* /*ModuleState*/, FName /*Name*/, FString& /*OutValue*/) { return false; }
	bool TryGetConfigBool(UModuleState* /*ModuleState*/, FName /*Name*/, bool& /*OutValue*/) { return false; }
	bool TryGetConfigNumber(UModuleState* /*ModuleState*/, FName /*Name*/, float& /*OutValue*/) { return false; }

	// shipping: empty name -> Default; longer than 12 chars -> first 9 chars + "..."
	FString FormatTeamName(FString Name, const TCHAR* Default)
	{
		if (Name.Len() < 1)
		{
			Name = Default;
		}
		if (Name.Len() > 12)
		{
			Name = Name.Left(9) + FString(TEXT("..."));
		}
		return Name;
	}
}

void AScoreboard::BeginPlay()
{
	Super::BeginPlay();
	// TODO(ida 0x1453946b0): widget/prefab wiring, roster + OnConfigChanged() (see NOTE).
}

void AScoreboard::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
	// TODO(ida 0x14539e830): remove the PrefabComponent delegate handles (+0x378/+0x380) and unregister from ModuleState lists.
}

void AScoreboard::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	// TODO(ida 0x1453c76a0): widget-component / game-time activation and GameTimeText visibility.
}

// native thunk 0x1453392e0, impl 0x1453a07c0
FSlateColor AScoreboard::GetAwayTeamColors() const
{
	return ScoreboardParentWidget->GetAwayTeamColors();
}

// native thunk 0x145339660, impl 0x1453a0de0
FSlateColor AScoreboard::GetHomeTeamColors() const
{
	return ScoreboardParentWidget->GetHomeTeamColors();
}

// native thunk 0x1453399b0, impl 0x1453a9580
void AScoreboard::OnConfigChanged()
{
	if (ScoreboardParentWidget == nullptr)
	{
		return;
	}
	AModuleSlot* Slot = Cast<AModuleSlot>(GetOwner());
	if (Slot == nullptr)
	{
		return;
	}

	FString Name;
	if (TryGetConfigString(Slot->ModuleState, FName("Team0Name"), Name))
	{
		ScoreboardParentWidget->SetHomeTeamName(FText::FromString(FormatTeamName(Name, TEXT("Home"))));
	}
	if (TryGetConfigString(Slot->ModuleState, FName("Team1Name"), Name))
	{
		ScoreboardParentWidget->SetAwayTeamName(FText::FromString(FormatTeamName(Name, TEXT("Away"))));
	}

	bool bUseBestOf = false;
	const bool bFoundBestOf = TryGetConfigBool(Slot->ModuleState, FName("bUseBestOf"), bUseBestOf);
	ScoreboardParentWidget->SetRoundType(FText::FromString(FString((bFoundBestOf && bUseBestOf) ? TEXT("Best of ") : TEXT("Rounds: "))));

	float RoundsPerMatch = 0.f;
	if (TryGetConfigNumber(Slot->ModuleState, FName("RoundsPerMatch"), RoundsPerMatch))
	{
		ScoreboardParentWidget->SetTotalRoundCount(FText::AsNumber((int32)RoundsPerMatch));
	}
	else
	{
		ScoreboardParentWidget->SetTotalRoundCount(FText::AsNumber(1));
	}

	FString URL;
	if (TryGetConfigString(Slot->ModuleState, FName("Team0ImageURL"), URL))
	{
		if (URL.Len() < 1)
		{
			ScoreboardParentWidget->CustomHomeTeamTexture = nullptr;
			ScoreboardParentWidget->SetHomeTeamImageByLogoIndex(ScoreboardParentWidget->HomeTeamLogoIndex);
			return; // shipping returns here (Team1ImageURL is not processed)
		}
		StoredHomeTeamImageURL = URL;
		if (StoredHomeTeamImageURL.Len() > 0)
		{
			SetTeamImageFromURL(0, StoredHomeTeamImageURL);
		}
	}
	else
	{
		if (StoredHomeTeamImageURL.Len() > 0)
		{
			ScoreboardParentWidget->SetHomeTeamImageByLogoIndex(ScoreboardParentWidget->HomeTeamLogoIndex);
		}
		StoredHomeTeamImageURL.Empty();
	}

	if (TryGetConfigString(Slot->ModuleState, FName("Team1ImageURL"), URL))
	{
		if (URL.Len() > 0)
		{
			StoredAwayTeamImageURL = URL;
			if (StoredAwayTeamImageURL.Len() > 0)
			{
				SetTeamImageFromURL(1, StoredAwayTeamImageURL);
			}
		}
		else
		{
			ScoreboardParentWidget->CustomAwayTeamTexture = nullptr;
			ScoreboardParentWidget->SetAwayTeamImageByLogoIndex(ScoreboardParentWidget->AwayTeamLogoIndex);
		}
		return;
	}
	if (StoredAwayTeamImageURL.Len() > 0)
	{
		ScoreboardParentWidget->SetAwayTeamImageByLogoIndex(ScoreboardParentWidget->AwayTeamLogoIndex);
	}
	StoredAwayTeamImageURL.Empty();
}

// native thunk 0x145339ee0, impl 0x1453b43a0
void AScoreboard::RecordForReplay(int32 HomeScore, int32 AwayScore)
{
	UA2ReplaySystem* ReplaySystem = GetWorld()->GetSubsystem<UA2ReplaySystem>();
	if (ReplaySystem != nullptr && GameTimeComponent != nullptr)
	{
		// TODO(ida 0x1453a11d0): ReplaySystem->RecordGameTime((float)GameTimeComponent->GetGameClockMs()); (GetGameClockMs is protected)
		ReplaySystem->RecordTeam1Score(HomeScore); // inlined setter 0x143B637C0 (+0x134)
		ReplaySystem->RecordTeam2Score(AwayScore);
	}
}

// native thunk 0x145339fd0, impl 0x1453ba7e0
void AScoreboard::ResetGoalInfoText()
{
	if (ScoreboardParentWidget != nullptr)
	{
		ScoreboardParentWidget->SetGoalInfo(FText(), 0);
	}
}

// native thunk 0x14533a030, impl 0x1453bddd0
void AScoreboard::SetAwayTeamColors(const FSlateColor& Color)
{
	// shipping rebuilds an FSlateColor from the specified colour's RGB with alpha 255.0 (0x437F0000)
	const FLinearColor Specified = Color.GetSpecifiedColor();
	ScoreboardParentWidget->SetAwayColor(FSlateColor(FLinearColor(Specified.R, Specified.G, Specified.B, 255.0f)));
}

// native thunk 0x14533a0d0, impl 0x1453bde50
void AScoreboard::SetAwayTeamImage(UTexture2D* Texture)
{
	if (ScoreboardParentWidget != nullptr)
	{
		ScoreboardParentWidget->SetAwayTeamImage(Texture);
	}
}

// native thunk 0x14533a160, impl 0x1453bde70
void AScoreboard::SetAwayTeamImageByLogoIndex(uint8 Index)
{
	if (ScoreboardParentWidget != nullptr)
	{
		ScoreboardParentWidget->SetAwayTeamImageByLogoIndex(Index); // = AwayTeamLogoIndex = Index; 0x1454C33B0
	}
}

// native thunk 0x14533a1e0, impl 0x1453bf060
void AScoreboard::SetHomeTeamColors(const FSlateColor& Color) const
{
	const FLinearColor Specified = Color.GetSpecifiedColor();
	ScoreboardParentWidget->SetHomeColor(FSlateColor(FLinearColor(Specified.R, Specified.G, Specified.B, 255.0f)));
}

// native thunk 0x14533a280, impl 0x1453bf0e0
void AScoreboard::SetHomeTeamImage(UTexture2D* Texture)
{
	if (ScoreboardParentWidget != nullptr)
	{
		ScoreboardParentWidget->SetHomeTeamImage(Texture);
	}
}

// native thunk 0x14533a310, impl 0x1453bf100
void AScoreboard::SetHomeTeamImageByLogoIndex(uint8 Index)
{
	if (ScoreboardParentWidget != nullptr)
	{
		ScoreboardParentWidget->SetHomeTeamImageByLogoIndex(Index); // = HomeTeamLogoIndex = Index; 0x1454C5B10
	}
}

// native thunk 0x14533a800, impl 0x1453c0af0
void AScoreboard::SetTeamImageFromURL(const int32 TeamIndex, const FString& URL)
{
	UNetVarImageLoaderCache* Cache = GetWorld()->GetSubsystem<UNetVarImageLoaderCache>();
	// TODO(ida 0x1453c0af0): shipping queues a task (0x140FA1A10, thread arg 0) capturing {this, Cache, TeamIndex, URL}. Its body
	// (0x14538f400) requests the texture from Cache (0x1453ef720) and attaches a continuation (0x1453834d0) capturing {this, TeamIndex}
	// that applies it to the home/away image. UNetVarImageLoaderCache's API isn't reconstructed yet.
	(void)Cache;
	(void)TeamIndex;
	(void)URL;
}

// native thunk 0x14533a8e0, impl 0x1453c0d50
void AScoreboard::SetWidgetIndex(int32 Index)
{
	if (ScoreboardParentWidget != nullptr && ScoreboardParentWidget->ScoreboardSwitcher != nullptr)
	{
		ScoreboardParentWidget->ScoreboardSwitcher->SetActiveWidgetIndex(Index);
		ScoreboardParentWidget->InvalidateAndSetRepaint(ScoreboardParentWidget->InvalidationPanel);
		ScoreboardParentWidget->WidgetChanged(Index);
		WidgetComponent->RequestRenderUpdate();
	}
}

// native thunk 0x14533aa60, impl 0x1453cb840
void AScoreboard::UpdateScoreboardGoalInfoText(const FText& GoalInfo, const int32 TeamWhoScored)
{
	if (ScoreboardParentWidget != nullptr)
	{
		ScoreboardParentWidget->SetGoalInfo(GoalInfo, TeamWhoScored);
	}
}

// native thunk 0x14533ab60, impl 0x1453cb8a0
void AScoreboard::UpdateScoreboardTeamSizesText(const TArray<int32>& NewTeamSizes)
{
	if (NewTeamSizes.Num() != 2 || ScoreboardParentWidget == nullptr)
	{
		return;
	}
	const int32 HomeSize = NewTeamSizes[0];
	const int32 AwaySize = NewTeamSizes[1];
	if (HomeSize == StoredHomeTeamSize && AwaySize == StoredAwayTeamSize)
	{
		return;
	}
	StoredHomeTeamSize = HomeSize;
	StoredAwayTeamSize = AwaySize;
	ScoreboardParentWidget->SetHomeTeamSize(FText::AsNumber(HomeSize));
	ScoreboardParentWidget->SetAwayTeamSize(FText::AsNumber(AwaySize));

	bPlayersInArena = HomeSize != 0 || AwaySize != 0;
	if (AModuleSlot* Slot = Cast<AModuleSlot>(GetOwner()))
	{
		// shipping reads the game-running flag inline (ModuleState +0x628 ref, bool +0x38) = UModuleState::GetIsGameRunning
		if (!Slot->ModuleState->GetIsGameRunning())
		{
			SetWidgetIndex(bPlayersInArena ? 1 : 3);
		}
	}
}

// native thunk 0x14533ac50, impl 0x1453cbae0
void AScoreboard::UpdateSideboardTeamRoster(const TArray<FString>& NewTeamRoster)
{
	if (NewTeamRoster.Num() != 2 || ScoreboardParentWidget == nullptr)
	{
		return;
	}
	const FString HomeRoster = NewTeamRoster[0];
	const FString AwayRoster = NewTeamRoster[1];
	if (UScoreboardChildWidget* Sideboard = ScoreboardParentWidget->Sideboard)
	{
		if (Sideboard->HomeTeamRosterText != nullptr)
		{
			Sideboard->HomeTeamRosterText->SetText(FText::FromString(HomeRoster));
		}
		if (ScoreboardParentWidget->Sideboard->AwayTeamRosterText != nullptr)
		{
			ScoreboardParentWidget->Sideboard->AwayTeamRosterText->SetText(FText::FromString(AwayRoster));
		}
	}
}

// native thunk 0x14533ad30, impl 0x1453cbff0
void AScoreboard::WidgetVisibilityChanged(ESlateVisibility NewVis)
{
	if (NewVis == ESlateVisibility::HitTestInvisible && ScoreboardParentWidget != nullptr)
	{
		WidgetComponent->RequestRenderUpdate();
		ScoreboardParentWidget->RepaintScoreboard(); // 0x1454C0A10
	}
}
