// @reconstructed
// NOTE: Done: GetSearchResults (0x1454280a0), HandleButtonPressed (0x145428580), MakeCleanStationName (0x145432900),
// NOTE:   OnApproachBoxBeginOverlap (0x145433eb0), OnApproachBoxEndOverlap (0x1454341b0).
// NOTE: Left: GetSortedStationNames (thunk 0x1452ff7e0 -> 0x1454283d0: collects the map keys (0x145407940), then mode 1 sorts with
// NOTE:   0x145408DC0, mode 0 with 0x145408B30 + a helper container 0x14540E6D0; queued for IDA), BeginPlay/EndPlay and kiosk slots
// NOTE:   227/228 (Super + TODO, queued). Who fills SessionsMap / clears bSearchInProgress is in those (search-complete handler).
// NOTE: ctor 0x14540ae10 (mc #47): RefreshTiming 5, no tick; members at +0x2D8..+0x2EF unidentified (TODO in the ctor).
// NOTE: Log text/lines from A2\Source\A2\Private\Online\A2StationBrowser.cpp (192, 200, 215), LogTemp Warning.
#include "AA2StationBrowser.h"
#include "AVRPawn.h"
#include "UA2SessionSubsystem.h"
#include "Engine/GameInstance.h"
#include "Engine/World.h"
#include "TimerManager.h"
#include "Components/PrimitiveComponent.h"

// shipping 0x14540ae10 (ictor 0x1452fbe90). Default ctor: calls AA2KioskActor() 0x1453d42f0 with `this` only.
// The subobjects (RootScene, PlayerCanInteractBox, Widget) all come from the AA2KioskActor ctor.
AA2StationBrowser::AA2StationBrowser()
{
	RefreshTiming = 5.0f;                  // +0x344 = 0x40A00000
	PrimaryActorTick.bCanEverTick = false; // +0x3A &= ~0x02
	// The rest is member default construction: TOptional ChangelistFilter (+0x2CC = 0), SearchTimerHandle (+0x2D0 = 0),
	// SessionsMap (+0x2F0..+0x33F: empty TMap, bit array MaxBits 0x80, FirstFreeIndex -1), bSearchEnabled/bSearchInProgress (word +0x340 = 0).
	// TODO(ida 0x14540ae10): +0x2D8..+0x2EF (3 qwords) are zeroed by an undeclared non-reflected member (TArray + pointer?), and the
	//   non-reflected members below the UPROPERTYs are not at their shipping offsets yet (no pads/offsetof asserts in the header).
}

void AA2StationBrowser::BeginPlay()
{
	Super::BeginPlay();
	// TODO(ida 0x1454168e0)
}

void AA2StationBrowser::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
	// TODO(ida 0x145421bd0)
}

void AA2StationBrowser::OnPlayerStoppedInteracting()
{
	Super::OnPlayerStoppedInteracting();
	// TODO(ida 0x1453ed360)
}

void AA2StationBrowser::OnPlayerStartedInteracting()
{
	Super::OnPlayerStartedInteracting();
	// TODO(ida 0x1453f7cb0)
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
	// TODO(ida 0x145408DC0 / 0x145408B30 / 0x14540E6D0): sort Names by SortingMode (1 and 0 use different predicates).
	(void)SortingMode;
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
