// @reconstructed
// NOTE: Done: GetSearchResults (0x1454280a0), HandleButtonPressed (0x145428580), MakeCleanStationName (0x145432900),
// NOTE:   OnApproachBoxBeginOverlap (0x145433eb0), OnApproachBoxEndOverlap (0x1454341b0).
// NOTE:   GetSortedStationNames (0x1454283d0: mode 1 IntroSort 0x145408dc0 with FName::Compare < 0, mode 0 IntroSort 0x145408b30 with predicate
// NOTE:   0x145410ea0 on a map copy 0x14540e6d0), BeginPlay 0x1454168e0, EndPlay 0x145421bd0, handlers 0x145436cb0 / 0x1454346c0 / 0x14542b980.
// NOTE: ctor 0x14540ae10 (mc #47): RefreshTiming 5, no tick; +0x2D8..+0x2EF are the three delegate handles bound by BeginPlay.
// NOTE: slots 227/228 are not overridden in shipping (AA2KioskActor 0x1453ed360 / 0x1453f7cb0).
// NOTE: Log text/lines from A2\Source\A2\Private\Online\A2StationBrowser.cpp (192, 200, 215), LogTemp Warning.
#include "AA2StationBrowser.h"
#include "AVRPawn.h"
#include "UA2SessionSubsystem.h"
#include "Engine/GameInstance.h"
#include "Engine/World.h"
#include "TimerManager.h"
#include "Components/PrimitiveComponent.h"
#include "Components/BoxComponent.h"
#include "UA2AuthSubsystem.h"
#include "UA2FeatureFlagSubsystem.h"
#include "Engine/Engine.h"
#include "Misc/NetworkVersion.h"
#include "Algo/Sort.h"

// Shipping layout only (editor targets use case-preserving FNames, which shift every member).
#if !WITH_CASE_PRESERVING_NAME
static_assert(STRUCT_OFFSET(AA2StationBrowser, PlatformLoginHandle) == 0x2D8 && STRUCT_OFFSET(AA2StationBrowser, SessionsMap) == 0x2F0, "AA2StationBrowser: shipping +0x2D8 / +0x2F0");
#endif

// shipping 0x14540ae10 (ictor 0x1452fbe90). Default ctor: calls AA2KioskActor() 0x1453d42f0 with `this` only.
// The subobjects (RootScene, PlayerCanInteractBox, Widget) all come from the AA2KioskActor ctor.
AA2StationBrowser::AA2StationBrowser()
{
	RefreshTiming = 5.0f;                  // +0x344 = 0x40A00000
	PrimaryActorTick.bCanEverTick = false; // +0x3A &= ~0x02
	// The rest is member default construction: TOptional ChangelistFilter (+0x2CC = 0), SearchTimerHandle (+0x2D0 = 0),
	// SessionsMap (+0x2F0..+0x33F: empty TMap, bit array MaxBits 0x80, FirstFreeIndex -1), bSearchEnabled/bSearchInProgress (word +0x340 = 0).
	// +0x2D8 / +0x2E0 / +0x2E8: PlatformLoginHandle / EOSLoginHandle / SessionSearchHandle (zeroed FDelegateHandles).
}

// 0x1454168e0
void AA2StationBrowser::BeginPlay()
{
	Super::BeginPlay(); // AA2KioskActor::BeginPlay 0x1453dc880
	bSearchEnabled = false;
	bSearchInProgress = false;

	// GEngine->GetEngineSubsystem<UA2FeatureFlagSubsystem>() (0x1453cf6c0) -> GetFeatureFlag("IsLanEventBuild") (0x145370290)
	FA2FeatureFlag LanEventFlag;
	GEngine->GetEngineSubsystem<UA2FeatureFlagSubsystem>()->GetFeatureFlag(FName(TEXT("IsLanEventBuild")), LanEventFlag);
	bool bVisible;
	if (LanEventFlag.Defined && LanEventFlag.BoolVal)
	{
		bVisible = false;
	}
	else
	{
		UA2SessionSubsystem* SessionSubsystem = GetGameInstance()->GetSubsystem<UA2SessionSubsystem>(); // 0x1453d00f0
		UA2AuthSubsystem* AuthSubsystem = GetGameInstance()->GetSubsystem<UA2AuthSubsystem>();          // 0x1453d0070
		OnClientNetCLUpdated(UA2SessionSubsystem::GetNetworkCompatibleChangelistPure(), FNetworkVersion::GetLocalNetworkVersion(true));
		PlatformLoginHandle = AuthSubsystem->OnPlatformLoginFlowComplete.AddUObject(this, &AA2StationBrowser::OnPlatformLoginComplete); // +0x90
		EOSLoginHandle = AuthSubsystem->OnEOSLoginFlowComplete.AddUObject(this, &AA2StationBrowser::OnEOSLoginComplete);                // +0x40
		SessionSearchHandle = SessionSubsystem->OnA2SessionSearchComplete.AddUObject(this, &AA2StationBrowser::OnSessionSearchComplete); // +0x48
		if (AuthSubsystem->bEOSLoggedIn) // +0x173
		{
			SetSearchText(TEXT("EOS Auth Success, Search beginning"));
			GetGameInstance()->GetSubsystem<UA2SessionSubsystem>()->FindSessions();
			bSearchEnabled = true;
			bSearchInProgress = true;
		}
		bVisible = true;
	}
	RootComponent->SetVisibility(bVisible, true); // 0x1437f2740 (propagation 2)

	PlayerCanInteractBoxComponent->OnComponentBeginOverlap.AddDynamic(this, &AA2StationBrowser::OnApproachBoxBeginOverlap); // 0x145361c20
	PlayerCanInteractBoxComponent->OnComponentEndOverlap.AddDynamic(this, &AA2StationBrowser::OnApproachBoxEndOverlap);     // 0x145361cc0
}

// 0x145421bd0
void AA2StationBrowser::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason); // AActor::EndPlay 0x1434fe890
	bSearchEnabled = false;
	bSearchInProgress = false;
	UA2SessionSubsystem* SessionSubsystem = GetGameInstance()->GetSubsystem<UA2SessionSubsystem>();
	UA2AuthSubsystem* AuthSubsystem = GetGameInstance()->GetSubsystem<UA2AuthSubsystem>();
	if (PlatformLoginHandle.IsValid())
	{
		AuthSubsystem->OnPlatformLoginFlowComplete.Remove(PlatformLoginHandle);
	}
	if (EOSLoginHandle.IsValid())
	{
		AuthSubsystem->OnEOSLoginFlowComplete.Remove(EOSLoginHandle);
	}
	if (SessionSearchHandle.IsValid())
	{
		SessionSubsystem->OnA2SessionSearchComplete.Remove(SessionSearchHandle);
	}
}

// Slots 227 / 228: the shipping vtable keeps AA2KioskActor's 0x1453ed360 / 0x1453f7cb0 (no override).
void AA2StationBrowser::OnPlayerStoppedInteracting()
{
	Super::OnPlayerStoppedInteracting();
}

void AA2StationBrowser::OnPlayerStartedInteracting()
{
	Super::OnPlayerStartedInteracting();
}

// 0x145436cb0
void AA2StationBrowser::OnPlatformLoginComplete(bool bWasSuccess, const FString& Error)
{
	SetSearchText(bWasSuccess ? TEXT("Platform Auth Success, EOS Auth pending") : TEXT("Platform Auth Failed, are you entitled to this game on this platform?"));
}

// 0x1454346c0
void AA2StationBrowser::OnEOSLoginComplete(bool bWasSuccess, const FString& Error)
{
	if (bWasSuccess)
	{
		SetSearchText(TEXT("EOS Auth Success, Search beginning"));
		GetGameInstance()->GetSubsystem<UA2SessionSubsystem>()->FindSessions();
		bSearchEnabled = true;
		bSearchInProgress = true;
	}
	else
	{
		SetSearchText(TEXT("EOS Auth failed--something is probably incorrectly configured."));
	}
}

// 0x14542b980
void AA2StationBrowser::OnSessionSearchComplete(bool bWasSuccessful, const TArray<FA2SessionSearchResult>& SearchResults)
{
	bSearchInProgress = false;
	if (!bWasSuccessful)
	{
		SetSearchText(TEXT("Station Search Failed"));
		return;
	}
	if (SearchResults.Num() == 0)
	{
		SetSearchText(TEXT("No visible stations found for this account"));
		RemoveAllStationButtons();
		return;
	}
	const TArray<FA2SessionSearchResult> Results = SearchResults; // by-value copy (0x1437e69f0)
	SetSearchText(FString::Printf(TEXT("Search complete. %d stations found."), Results.Num()));
	SessionsMap.Empty(Results.Num()); // 0x145421b40
	for (const FA2SessionSearchResult& Result : Results)
	{
		SessionsMap.Add(Result.SessionId, Result); // 0x145405ff0 (key = SessionId +0x20)
	}
	UpdateStationButtons(Results);
}

// native thunk 0x1452ff7c0, impl 0x1454280a0
void AA2StationBrowser::GetSearchResults()
{
	if (!bSearchEnabled || bSearchInProgress)
	{
		return;
	}
	SetSearchText(TEXT("Refreshing Station List..."));
	UA2SessionSubsystem* SessionSubsystem = GetGameInstance()->GetSubsystem<UA2SessionSubsystem>();
	if (SessionSubsystem != nullptr)
	{
		if (ChangelistFilter.IsSet())
		{
			SessionSubsystem->FindSessionsInCL(ChangelistFilter.GetValue());
		}
		else
		{
			SessionSubsystem->FindSessions();
		}
		bSearchInProgress = true;
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("A2Log: A2SessionSubsystem not found in AA2StationBrowser"));
	}
}

// native thunk 0x1452ff7e0, impl 0x1454283d0
TArray<FName> AA2StationBrowser::GetSortedStationNames(const TMap<FName, FA2SessionSearchResult>& ButtonNameToSessionMap, EA2StationSortingMode SortingMode)
{
	TArray<FName> Names;
	ButtonNameToSessionMap.GenerateKeyArray(Names); // 0x145407940
	if (SortingMode == EA2StationSortingMode::Name)
	{
		// 0x145408dc0: FName::Compare (0x14313ffd0) < 0
		Algo::Sort(Names, [](const FName& A, const FName& B) { return A.Compare(B) < 0; });
	}
	else if (SortingMode == EA2StationSortingMode::Population)
	{
		// 0x145408b30 with predicate 0x145410ea0 over a copy of the map (0x14540e6d0): a key missing from the map sorts first when it is B
		// (true), last when it is A (false); otherwise ascending AvailableSlots (+0x44).
		const TMap<FName, FA2SessionSearchResult> MapCopy = ButtonNameToSessionMap;
		Algo::Sort(Names, [&MapCopy](const FName& A, const FName& B)
		{
			const FA2SessionSearchResult* ResultA = MapCopy.Find(A);
			const FA2SessionSearchResult* ResultB = MapCopy.Find(B);
			if (ResultB == nullptr)
			{
				return true;
			}
			return ResultA != nullptr && ResultA->AvailableSlots < ResultB->AvailableSlots;
		});
	}
	return Names;
}

// native thunk 0x1452ffa10, impl 0x145428580
void AA2StationBrowser::HandleButtonPressed(const FString& ButtonVal)
{
	if (SessionsMap.Find(ButtonVal) == nullptr)
	{
		UE_LOG(LogTemp, Warning, TEXT("AA2StationBrowser::HandleButtonPressed(\"%s\") not found in SessionsMap."), *ButtonVal);
		return;
	}
	UE_LOG(LogTemp, Warning, TEXT("AA2StationBrowser::HandleButtonPressed(\"%s\"). Joining..."), *ButtonVal);
	UA2SessionSubsystem* SessionSubsystem = GetGameInstance()->GetSubsystem<UA2SessionSubsystem>();
	SessionSubsystem->A2JoinSession(*SessionsMap.Find(ButtonVal));
}

// native thunk 0x1452ffab0, impl 0x145432900
FString AA2StationBrowser::MakeCleanStationName(const FString& StationName)
{
	FString Result = StationName;
	Result.ReplaceCharInline(TEXT('_'), TEXT(' '));
	return Result;
}

// native thunk 0x1452ffba0, impl 0x145433eb0
void AA2StationBrowser::OnApproachBoxBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	AVRPawn* Pawn = Cast<AVRPawn>(OtherActor);
	if (!IsValid(Pawn) || !Pawn->IsLocallyControlled() || static_cast<USceneComponent*>(OtherComp) != Pawn->GetRootComponent())
	{
		return;
	}
	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().SetTimer(SearchTimerHandle, this, &AA2StationBrowser::GetSearchResults, RefreshTiming, true, 0.01f);
	}
}

// native thunk 0x1452ffe00, impl 0x1454341b0
void AA2StationBrowser::OnApproachBoxEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	AVRPawn* Pawn = Cast<AVRPawn>(OtherActor);
	if (!IsValid(Pawn) || !Pawn->IsLocallyControlled() || static_cast<USceneComponent*>(OtherComp) != Pawn->GetRootComponent())
	{
		return;
	}
	if (UWorld* World = GetWorld())
	{
		FTimerManager& TimerManager = World->GetTimerManager();
		if (TimerManager.IsTimerActive(SearchTimerHandle))
		{
			TimerManager.ClearTimer(SearchTimerHandle);
		}
	}
}
