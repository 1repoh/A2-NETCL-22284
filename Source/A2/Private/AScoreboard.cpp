// @reconstructed
// NOTE: Done: all 18 UFUNCTIONs. OnConfigChanged (0x1453a9580) keeps the shipping control flow; the config values come from the
// NOTE:   ModuleState Luau config table (ModuleState+0xE8, lookup 0x14463FE20: found flag +72, value handle +32/+40), which isn't
// NOTE:   reconstructed; the TryGetConfig* helpers read the module state config (ConfigRef +0xE8).
// NOTE: BeginPlay 0x1453946b0, EndPlay 0x14539e830 and Tick 0x1453c76a0 are reconstructed below.
// NOTE:   BeginPlay: Cast<UTackleballScoreboardWidget>(WidgetComponent->GetWidget()) -> ScoreboardParentWidget, wires textures/logos
// NOTE:   into it, binds two lambdas on PrefabComponent delegates +0x2A8/+0x2C0 (handles +0x378/+0x380), reads the owning AModuleSlot roster
// NOTE:   (ModuleState+0x270) -> UpdateSideboardTeamRoster, then OnConfigChanged(). EndPlay removes those handles and unregisters from
// NOTE:   ModuleState +0x1C8 / +0x80 lists. Tick toggles WidgetComponent/GameTimeComponent activity and GameTimeText visibility.
// NOTE: Left: SetTeamImageFromURL's async texture load (UNetVarImageLoaderCache 0x1453ef720 + continuation 0x1453834d0, not reconstructed);
// NOTE:   RecordForReplay's game time (UGameTimeComponent::GetGameClockMs 0x1453a11d0 is protected).
#include "AScoreboard.h"
#include "Components/StaticMeshComponent.h"
#include "AModuleSlot.h"
#include "UModuleState.h"
#include "NetVarStore.h"
#include "NetworkedVariable.h"
#include "UTackleballScoreboardWidget.h"
#include "UScoreboardChildWidget.h"
#include "UGameTimeComponent.h"
#include "UA2ReplaySystem.h"
#include "UNetVarImageLoaderCache.h"
#include "UAxTextRenderComponent.h"
#include "UScoreComponent.h"
#include "UPrefabComponent.h"
#include "Components/WidgetComponent.h"
#include "Components/WidgetSwitcher.h"
#include "Components/TextBlock.h"
#include "Engine/World.h"

namespace
{
	// ModuleState config lookup by name (ConfigRef +0xE8, FindLeaf 0x14463fe20): found flag + typed value
	const FNetworkedVariable* ConfigNode(UModuleState* ModuleState, FName Name)
	{
		if (ModuleState == nullptr || ModuleState->ConfigRef.Holder == nullptr)
		{
			return nullptr;
		}
		TOptional<FNetVarRef> Leaf = ModuleState->ConfigRef.FindLeaf(Name, false);
		if (!Leaf.IsSet())
		{
			return nullptr;
		}
		const FNetVarRef& Ref = Leaf.GetValue();
		return (Ref.Id.Local.PoolSelect == 0 ? Ref.Id.StoreData->Records0 : Ref.Id.StoreData->Records1).GetData()[Ref.Id.Local.Index]->Node;
	}
	bool TryGetConfigString(UModuleState* ModuleState, FName Name, FString& OutValue)
	{
		const FNetworkedVariable* Node = ConfigNode(ModuleState, Name);
		if (Node == nullptr || Node->Type != GNetVarTypeId_String) { return false; }
		OutValue = static_cast<const FNetworkedString*>(Node)->Value;
		return true;
	}
	bool TryGetConfigBool(UModuleState* ModuleState, FName Name, bool& OutValue)
	{
		const FNetworkedVariable* Node = ConfigNode(ModuleState, Name);
		if (Node == nullptr || Node->Type != GNetVarTypeId_Bool) { return false; }
		OutValue = static_cast<const FNetworkedBool*>(Node)->Value;
		return true;
	}
	bool TryGetConfigNumber(UModuleState* ModuleState, FName Name, float& OutValue)
	{
		const FNetworkedVariable* Node = ConfigNode(ModuleState, Name);
		if (Node == nullptr || Node->Type != GNetVarTypeId_Number) { return false; }
		OutValue = static_cast<const FNetworkedNumber*>(Node)->Value;
		return true;
	}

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

// 0x1453946b0
void AScoreboard::BeginPlay()
{
	Super::BeginPlay(); // 0x1435565a0
	AModuleSlot* Slot = Cast<AModuleSlot>(GetOwner()); // +0x148
	if (WidgetComponent != nullptr)
	{
		ScoreboardParentWidget = Cast<UTackleballScoreboardWidget>(WidgetComponent->GetWidget()); // +0x300
		if (ScoreboardParentWidget != nullptr)
		{
			ScoreboardParentWidget->Scoreboard = this;                 // widget +0x2E0
			ScoreboardParentWidget->HomeTeamTexture = HomeTeamImage;   // widget +0x300 = +0x2C8
			ScoreboardParentWidget->AwayTeamTexture = AwayTeamImage;   // widget +0x308 = +0x2D0
			for (UScoreboardChildWidget* Child : { ScoreboardParentWidget->ScoreboardUI.Get(), ScoreboardParentWidget->EmptyArena.Get(),
				ScoreboardParentWidget->ActiveMessage.Get(), ScoreboardParentWidget->PregameBoard.Get(), ScoreboardParentWidget->Goal.Get(),
				ScoreboardParentWidget->Sideboard.Get() })
			{
				if (Child != nullptr)
				{
					ScoreboardParentWidget->ChildWidgets.AddUnique(Child); // widget +0x380
				}
			}
			for (UScoreboardChildWidget* Child : ScoreboardParentWidget->ChildWidgets)
			{
				if (Child != nullptr)
				{
					Child->ParentWidget = ScoreboardParentWidget; // child +0x2F8
				}
			}
			if (Slot != nullptr)
			{
				ScoreboardParentWidget->SetArenaNameText(FText::FromString(Slot->SlotID)); // 0x145522860, slot +0x3A0
			}
			ScoreboardParentWidget->OnVisibilityChanged.AddUniqueDynamic(this, &AScoreboard::WidgetVisibilityChanged); // widget +0x1C8
		}
	}
	PrefabComponent = FindComponentByClass<UPrefabComponent>(); // +0x2E8
	// NOTE: shipping also binds two lambdas (functor vtables 0x14a5b7088 / 0x14a5b70f0) on the prefab's native game-data bind / unbind
	//   delegates (+0x2A8 / +0x2C0); this prefab component drives those steps directly (UPrefabComponent::StartPrefabData), so there is
	//   nothing to bind to. Their handles (+0x378 / +0x380) stay unset.
	if (Slot != nullptr)
	{
		// 0x1453f7a00: once the module state exists, the config change hook and the roster
		Slot->CallWhenModuleStateReady([this](UModuleState* State)
		{
			if (State != nullptr)
			{
				State->OnMulticastConfigChanged.AddUniqueDynamic(this, &AScoreboard::OnConfigChanged); // State +0x80
				UpdateSideboardTeamRoster(State->TeamDisplayStringValues); // State +0x270 (0x14542bae0)
			}
		});
	}
	OnConfigChanged();
	if (ScoreboardParentWidget != nullptr && ScoreboardParentWidget->bShouldRepaint) // widget +0x390
	{
		WidgetComponent->RequestRedraw(); // vtable +0xAB0
		ScoreboardParentWidget->RepaintScoreboard();
	}
}

// 0x14539e830
void AScoreboard::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason); // 0x14355e890
	if (ScoreboardParentWidget != nullptr)
	{
		ScoreboardParentWidget->OnVisibilityChanged.RemoveDynamic(this, &AScoreboard::WidgetVisibilityChanged);
	}
	if (AModuleSlot* Slot = Cast<AModuleSlot>(GetOwner()))
	{
		if (Slot->ModuleState != nullptr)
		{
			Slot->ModuleState->OnMulticastConfigChanged.RemoveDynamic(this, &AScoreboard::OnConfigChanged);
		}
	}
}

// 0x1453c76a0
void AScoreboard::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds); // 0x14557f760
	if (IsHidden()) // +0x60 bit 7
	{
		if (ScoreboardParentWidget != nullptr && ScoreboardParentWidget->IsVisible())
		{
			ScoreboardParentWidget->SetVisibility(ESlateVisibility::Hidden); // vtable +0x2C8, 2
		}
		return;
	}
	if (ScoreboardParentWidget != nullptr && !ScoreboardParentWidget->IsVisible())
	{
		ScoreboardParentWidget->SetVisibility(ESlateVisibility::SelfHitTestInvisible); // 3
	}
	if (GameTimeComponent != nullptr && !GameTimeComponent->IsComponentTickEnabled())
	{
		GameTimeComponent->SetComponentTickEnabled(true);
	}
	if (ScoreboardParentWidget == nullptr)
	{
		return;
	}
	if (ScoreboardParentWidget->Sideboard != nullptr) // the side board shows no clock
	{
		GameTimeText->SetHiddenInGame(true);
		if (ScoreboardParentWidget->bShouldRepaint)
		{
			WidgetComponent->RequestRedraw();
			ScoreboardParentWidget->RepaintScoreboard();
		}
		return;
	}
	if (GameTimeText == nullptr || GameTimeComponent == nullptr || ScoreComponent == nullptr)
	{
		return;
	}
	const float Clock = (float)GameTimeComponent->GetGameClockMs(); // 0x1453a11d0
	if (Clock != StoredGameTime) // +0x348
	{
		StoredGameTime = Clock;
		GameTimeText->SetText(GameTimeComponent->GetGameTime());
	}
	const FText Countdown = FText::AsNumber(GameTimeComponent->StoredSecondaryTimerSecond); // +0x4D0
	if (GameTimeComponent->IsCountdownRunning() && !Countdown.EqualTo(StoredCountdownSeconds))
	{
		StoredCountdownSeconds = Countdown; // +0x338
		if (!ScoreboardParentWidget->IsCountdownTextVisible())
		{
			ScoreboardParentWidget->SetCountdownTextVisibility(true);
		}
		ScoreboardParentWidget->SetCountdownText(StoredCountdownSeconds);
	}
	else if (!GameTimeComponent->IsCountdownRunning() && ScoreboardParentWidget->IsCountdownTextVisible())
	{
		ScoreboardParentWidget->SetCountdownTextVisibility(false);
	}
	// score sides follow the game time's swap flag (+0x4D8)
	const TArray<int32>& Points = ScoreComponent->TeamPoints; // +0x598
	const int32 First = Points.IsValidIndex(0) ? Points[0] : 0;
	const int32 Second = Points.IsValidIndex(1) ? Points[1] : 0;
	const int32 HomeScore = GameTimeComponent->bSwapScoreSides ? Second : First;
	const int32 AwayScore = GameTimeComponent->bSwapScoreSides ? First : Second;
	if (HomeScore != StoredHomeScore) // +0x330
	{
		StoredHomeScore = HomeScore;
		ScoreboardParentWidget->SetHomeScore(FText::AsNumber(HomeScore));
		ScoreboardParentWidget->HomeTeamScored(); // 0x1453a21a0
	}
	if (AwayScore != StoredAwayScore) // +0x334
	{
		StoredAwayScore = AwayScore;
		ScoreboardParentWidget->SetAwayScore(FText::AsNumber(AwayScore));
		ScoreboardParentWidget->AwayTeamScored(); // 0x1453a2050
	}
	if (ScoreboardParentWidget->bShouldRepaint)
	{
		WidgetComponent->RequestRedraw();
		ScoreboardParentWidget->RepaintScoreboard();
	}
	RecordForReplay(HomeScore, AwayScore); // the inlined replay record (world +0x838 UA2ReplaySystem)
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
		ReplaySystem->RecordGameTime((float)GameTimeComponent->GetGameClockMs()); // 0x1453a11d0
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
	// shipping queues a task (0x140fa1a10) whose body (0x14538f400) requests the texture (0x1453ef720) with a continuation (0x1453834d0)
	// that applies it to the home (0) or away image
	if (Cache == nullptr)
	{
		return;
	}
	TWeakObjectPtr<AScoreboard> WeakThis(this);
	Cache->RequestTexture(URL, [WeakThis, TeamIndex](UTexture* Texture)
	{
		AScoreboard* Self = WeakThis.Get();
		UTexture2D* Image = Cast<UTexture2D>(Texture);
		if (Self == nullptr || Image == nullptr)
		{
			return;
		}
		if (TeamIndex == 0)
		{
			Self->SetHomeTeamImage(Image);
		}
		else
		{
			Self->SetAwayTeamImage(Image);
		}
	});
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

// 0x145389a50
AScoreboard::AScoreboard()
{
	StoredHomeScore = -1;     // qword +0x330 = -1 (ctor 0x145389a50)
	StoredAwayScore = -1;     // +0x334
	StoredHomeTeamSize = -1;  // qword +0x34C = -1
	StoredAwayTeamSize = -1;  // +0x350
	PrimaryActorTick.bCanEverTick = true; // +0x3A = (+0x3A & 0xFB) | 2
	PrimaryActorTick.bStartWithTickEnabled = false;
	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("RootComp")); // +0x2F0
	SetRootComponent(SceneRoot);
	ScoreboardMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ScoreboardMesh")); // +0x310
	ScoreboardMesh->SetupAttachment(SceneRoot);
	GameTimeText = CreateDefaultSubobject<UAxTextRenderComponent>(TEXT("A2GameTimeText")); // +0x318
	GameTimeText->SetupAttachment(SceneRoot);
	WidgetComponent = CreateDefaultSubobject<UWidgetComponent>(TEXT("WidgetComponent")); // +0x308
	WidgetComponent->SetupAttachment(SceneRoot);
}
