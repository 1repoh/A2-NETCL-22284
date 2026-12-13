// @reconstructed
// NOTE: done: ctor, BeginPlay 0x145417f60 (IsLanEventBuild feature flag 0x1453cf6c0/0x145370290, auth/session bindings), EndPlay 0x145421e10,
// NOTE:   Tick, GetSearchResults, HandleButtonPressed, handlers 0x145436d00 / 0x145434750 / 0x14542bd70 (key spawn/refresh).
// NOTE: finding: GetSearchResults = UA2SessionSubsystem::FindSessions (impl 0x145423c60) / FindSessionsInCL (0x145423fd0);
// NOTE:   HandleButtonPressed -> A2JoinSession (impl 0x145412c30). Log source ServerBrowser.cpp:256.
#include "AServerBrowser.h"
#include "UAxTextRenderComponent.h"
#include "UA2SessionSubsystem.h"
#include "UA2AuthSubsystem.h"
#include "Components/SceneComponent.h"
#include "Engine/GameInstance.h"
#include "Misc/NetworkVersion.h"
#include "TimerManager.h"
#include "AKeypadButton.h"
#include "UA2FeatureFlagSubsystem.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "Materials/MaterialInterface.h"

AServerBrowser::AServerBrowser()
{
	PrimaryActorTick.bCanEverTick = false; // byte +0x3A &= ~2 (ctor 0x14540d360)
	stepDistance = 30.f;   // +0x2F8
	RefreshTiming = 5.f;

	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("RootComp"));

	HeaderTextRenderer = CreateDefaultSubobject<UAxTextRenderComponent>(TEXT("Status_Header"));
	HeaderTextRenderer->SetupAttachment(RootComponent);
	HeaderTextRenderer->SetText(FText::FromString(TEXT("Waiting for Platform Auth")));
	HeaderTextRenderer->SetHorizontalAlignment(EHTA_Center);
	HeaderTextRenderer->SetVerticalAlignment(EVRTA_TextCenter); // 1
	HeaderTextRenderer->SetRelativeLocationAndRotation(FVector(0.0, 0.0, 90.0), HeaderTextRenderer->GetRelativeRotation());
	HeaderTextRenderer->SetRelativeScale3D(FVector(1.0, 1.0, 1.0));
	HeaderTextRenderer->RenderCullDistanceInMeters = 30.f; // +0x560

	ClientNetCLTextRenderer = CreateDefaultSubobject<UAxTextRenderComponent>(TEXT("CL_Header"));
	ClientNetCLTextRenderer->SetupAttachment(RootComponent);
	ClientNetCLTextRenderer->SetText(FText::FromString(FString::Printf(TEXT("Client Net CL %d\nClient Checksum %d"),
		FNetworkVersion::GetNetworkCompatibleChangelist(), FNetworkVersion::GetLocalNetworkVersion(true))));
	ClientNetCLTextRenderer->SetHorizontalAlignment(EHTA_Right);
	ClientNetCLTextRenderer->SetVerticalAlignment(EVRTA_TextBottom); // 2
	ClientNetCLTextRenderer->SetRelativeLocationAndRotation(FVector(0.0, 0.0, 55.0), ClientNetCLTextRenderer->GetRelativeRotation());
	ClientNetCLTextRenderer->SetRelativeScale3D(FVector(1.0, 1.0, 1.0));
	ClientNetCLTextRenderer->RenderCullDistanceInMeters = 30.f; // +0x560
}

void AServerBrowser::BeginPlay()
{
	Super::BeginPlay();

	bReadyToSearch = false;
	bSearchInProgress = false;

	// GEngine->GetEngineSubsystem<UA2FeatureFlagSubsystem>() (0x1453cf6c0) -> GetFeatureFlag("IsLanEventBuild") (0x145370290)
	FA2FeatureFlag LanEventFlag;
	GEngine->GetEngineSubsystem<UA2FeatureFlagSubsystem>()->GetFeatureFlag(FName(TEXT("IsLanEventBuild")), LanEventFlag);
	const bool bIsLanEventBuild = LanEventFlag.Defined && LanEventFlag.BoolVal;
	if (bIsLanEventBuild)
	{
		RootComponent->SetVisibility(false, true);
		ClientNetCLTextRenderer->SetComponentTickEnabled(false);
		ClientNetCLTextRenderer->SetVisibility(false, false);
		ClientNetCLTextRenderer->SetText(FText::FromString(FString("")));
		HeaderTextRenderer->SetComponentTickEnabled(false);
		HeaderTextRenderer->SetVisibility(false, false);
		HeaderTextRenderer->SetText(FText::FromString(FString("")));
	}
	else
	{
		UGameInstance* GameInstance = GetGameInstance();
		UA2SessionSubsystem* SessionSubsystem = GameInstance->GetSubsystem<UA2SessionSubsystem>();
		UA2AuthSubsystem* AuthSubsystem = GetGameInstance()->GetSubsystem<UA2AuthSubsystem>();
		ClientNetCLTextRenderer->SetText(FText::FromString(FString::Printf(TEXT("Client Net CL %d\nClient Checksum %d"),
			FNetworkVersion::GetNetworkCompatibleChangelist(), FNetworkVersion::GetLocalNetworkVersion(true))));
		AuthDelegateHandleA = AuthSubsystem->OnPlatformLoginFlowComplete.AddUObject(this, &AServerBrowser::OnPlatformLoginComplete); // +0x90
		AuthDelegateHandleB = AuthSubsystem->OnEOSLoginFlowComplete.AddUObject(this, &AServerBrowser::OnEOSLoginComplete);           // +0x40
		SessionSearchDelegateHandle = SessionSubsystem->OnA2SessionSearchComplete.AddUObject(this, &AServerBrowser::OnSessionSearchComplete); // +0x48
		if (AuthSubsystem->bEOSLoggedIn) // +0x173: already logged in
		{
			OnEOSLoginComplete(true, FString(TEXT("")));
		}
		RootComponent->SetVisibility(true, true);
	}

	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().SetTimer(SearchTimerHandle, FTimerDelegate::CreateUObject(this, &AServerBrowser::GetSearchResults), RefreshTiming, true, -1.0f);
	}
}

void AServerBrowser::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);

	bReadyToSearch = false;
	bSearchInProgress = false;
	// 0x145421e10
	UA2SessionSubsystem* SessionSubsystem = GetGameInstance()->GetSubsystem<UA2SessionSubsystem>();
	UA2AuthSubsystem* AuthSubsystem = GetGameInstance()->GetSubsystem<UA2AuthSubsystem>();
	if (AuthDelegateHandleA.IsValid())
	{
		AuthSubsystem->OnPlatformLoginFlowComplete.Remove(AuthDelegateHandleA);
	}
	if (AuthDelegateHandleB.IsValid())
	{
		AuthSubsystem->OnEOSLoginFlowComplete.Remove(AuthDelegateHandleB);
	}
	if (SessionSearchDelegateHandle.IsValid())
	{
		SessionSubsystem->OnA2SessionSearchComplete.Remove(SessionSearchDelegateHandle);
	}
}

// vtable slot 158, shipping 0x1454451b0
void AServerBrowser::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (bReadyToSearch && !bSearchInProgress)
	{
		RefreshAccumulator += DeltaSeconds;
		if (RefreshAccumulator > RefreshTiming)
		{
			RefreshAccumulator = 0.f;
			HeaderTextRenderer->SetText(FText::FromString(TEXT("Refreshing Station List...")));
			UA2SessionSubsystem* SessionSubsystem = GetGameInstance()->GetSubsystem<UA2SessionSubsystem>();
			if (bSearchSpecificChangelist)
			{
				SessionSubsystem->FindSessionsInCL(SearchChangelist);
			}
			else
			{
				SessionSubsystem->FindSessions();
			}
			bSearchInProgress = true;
		}
	}
}

// native thunk 0x14533db70, impl 0x145428160
void AServerBrowser::GetSearchResults()
{
	if (bReadyToSearch && !bSearchInProgress)
	{
		HeaderTextRenderer->SetText(FText::FromString(TEXT("Refreshing Station List...")));
		if (UA2SessionSubsystem* SessionSubsystem = GetGameInstance()->GetSubsystem<UA2SessionSubsystem>())
		{
			if (bSearchSpecificChangelist)
			{
				SessionSubsystem->FindSessionsInCL(SearchChangelist);
			}
			else
			{
				SessionSubsystem->FindSessions();
			}
			bSearchInProgress = true;
		}
		else
		{
			UE_LOG(LogTemp, Warning, TEXT("A2Log: A2SessionSubsystem not found in ServerBrowser"));
		}
	}
}

// native thunk 0x14533dcd0, impl 0x145428960
void AServerBrowser::HandleButtonPressed(const FString& buttonVal)
{
	if (SessionsByButtonValue.Contains(buttonVal))
	{
		UA2SessionSubsystem* SessionSubsystem = GetGameInstance()->GetSubsystem<UA2SessionSubsystem>();
		const FA2SessionSearchResult* Result = SessionsByButtonValue.Find(buttonVal);
		SessionSubsystem->A2JoinSession(*Result);
	}
}

// 0x145436d00
void AServerBrowser::OnPlatformLoginComplete(bool bWasSuccess, const FString& Error)
{
	HeaderTextRenderer->SetText(FText::FromString(bWasSuccess ? TEXT("Platform Auth Success, EOS Auth pending")
		: TEXT("Platform Auth Failed, are you entitled to this game on this platform?")));
}

// 0x145434750
void AServerBrowser::OnEOSLoginComplete(bool bWasSuccess, const FString& Error)
{
	if (bWasSuccess)
	{
		HeaderTextRenderer->SetText(FText::FromString(TEXT("EOS Auth Success, Search beginning")));
		GetGameInstance()->GetSubsystem<UA2SessionSubsystem>()->FindSessions();
		bReadyToSearch = true;
		bSearchInProgress = true;
	}
	else
	{
		HeaderTextRenderer->SetText(FText::FromString(TEXT("EOS Auth failed--something is probably incorrectly configured.")));
	}
}

// 0x14542bd70
void AServerBrowser::OnSessionSearchComplete(bool bWasSuccessful, const TArray<FA2SessionSearchResult>& SearchResults)
{
	bSearchInProgress = false;
	if (!bWasSuccessful)
	{
		HeaderTextRenderer->SetText(FText::FromString(TEXT("Station Search Failed")));
		return;
	}
	if (SearchResults.Num() == 0)
	{
		HeaderTextRenderer->SetText(FText::FromString(TEXT("No visible Stations found for this account")));
		for (AKeypadButton* Key : Keys)
		{
			Key->Destroy(false, true); // 0x1434fb6e0
		}
		Keys.Empty();
		return;
	}

	HeaderTextRenderer->SetText(FText::FromString(TEXT("Search Complete. Stations found:")));
	SessionsByButtonValue.Empty(SearchResults.Num()); // 0x145421b40
	for (const FA2SessionSearchResult& Result : SearchResults)
	{
		SessionsByButtonValue.Add(Result.SessionId, Result); // 0x145405ff0 (key = SessionId)
	}

	// Existing keys, last to first: keys whose session is gone are destroyed; the others get the refreshed label.
	TSet<FString> ExistingSessionIds;
	for (int32 Index = Keys.Num() - 1; Index >= 0; --Index)
	{
		AKeypadButton* Key = Keys[Index];
		const FA2SessionSearchResult* Result = SessionsByButtonValue.Find(Key->CallbackText); // +0x330
		if (Result == nullptr)
		{
			Key->Destroy(false, true);
			Keys.Remove(Key);
			continue;
		}
		ExistingSessionIds.Add(Key->CallbackText);
		const FA2SessionSearchResult Session = *Result;
		const FString Label = FString::Printf(TEXT("%s | %d/%d"), *Session.Name, Session.TotalSlots - Session.AvailableSlots, Session.TotalSlots);
		if (Key->buttonText != nullptr)
		{
			Key->ButtonTextString = Label; // +0x320
			Key->buttonText->SetText(FText::FromString(Label));
		}
		UMaterialInterface* TextMaterial = HeaderTextRenderer->GetMaterial(0); // vtable +0x638
		if (Key->buttonText != nullptr)
		{
			Key->buttonText->SetMaterial(0, TextMaterial); // vtable +0x668
		}
	}

	// New sessions get a key stacked above the others.
	int32 NumKeys = Keys.Num();
	for (const FA2SessionSearchResult& Session : SearchResults)
	{
		if (ExistingSessionIds.Contains(Session.SessionId))
		{
			continue;
		}
		const FVector Location(0.0, 0.0, (float)NumKeys * stepDistance + (double)NumKeys * 5.0);
		FActorSpawnParameters SpawnParams;
		AKeypadButton* Key = GetWorld()->SpawnActor<AKeypadButton>(AKeypadButton::StaticClass(), Location, FRotator::ZeroRotator, SpawnParams); // 0x143abc570
		Key->buttonMesh->SetCullDistance(3000.0f);
		Keys.Add(Key);
		Key->SetOwner(this);                            // vtable +0x4D8
		Key->buttonMesh->SetStaticMesh(buttonBaseMesh); // vtable +0xA68
		Key->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform, NAME_None); // 0x1434f60f0
		const FString Label = FString::Printf(TEXT("%s | %d/%d"), *Session.Name, Session.TotalSlots - Session.AvailableSlots, Session.TotalSlots);
		if (Key->buttonText != nullptr)
		{
			Key->ButtonTextString = Label;
			Key->buttonText->SetText(FText::FromString(Label));
		}
		UMaterialInterface* TextMaterial = HeaderTextRenderer->GetMaterial(0);
		if (Key->buttonText != nullptr)
		{
			Key->buttonText->SetMaterial(0, TextMaterial);
		}
		Key->CallbackText = Session.SessionId; // +0x330
		Key->OnLocalButtonPressedNative.BindUFunction(this, FName(TEXT("HandleButtonPressed"))); // +0x2C0
		UAxTextRenderComponent* Text = Key->buttonText;
		const FVector TextLocation = Text->GetRelativeLocation();
		Text->SetRelativeLocationAndRotation(FVector(TextLocation.X + 11.0, TextLocation.Y, TextLocation.Z + stepDistance * 0.5f),
			Text->GetRelativeRotation()); // 0x1437ef950 (rotation normalized to a quaternion, unchanged)
		++NumKeys;
	}

	// Keys whose CallbackText matches no result (FindByPredicate 0x145406700, SessionId == CallbackText) are removed.
	const TArray<TObjectPtr<AKeypadButton>> KeysCopy = Keys;
	for (AKeypadButton* Key : KeysCopy)
	{
		if (SearchResults.FindByPredicate([Key](const FA2SessionSearchResult& Result) { return Result.SessionId == Key->CallbackText; }) == nullptr)
		{
			Keys.Remove(Key);
			Key->Destroy(false, true);
		}
	}
}
