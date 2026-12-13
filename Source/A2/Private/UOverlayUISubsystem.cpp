// @reconstructed
// NOTE: done: HandleOnConsoleMessage (impl 0x145468df0), Initialize (slot 88, 0x14546a630), Deinitialize (slot 89, Super only), GetStatId,
// NOTE:   Tick (FTickableGameObject sub-vtable, 0x1454885d0), ReloadOverlay 0x14547b280, ShowOverlay 0x145484750 (+ HTTP lambda
// NOTE:   0x145458eb0), HideOverlay 0x145468e20, OnOverlayServerUp 0x145459f70.
// NOTE: log category LogSpectatorOverlay (global 0x149c5cd88), source Spectator\Overlays\OverlayUISubsystem.cpp:67.
#include "UOverlayUISubsystem.h"
#include "UA2ReplaySystem.h"
#include "WebBrowser.h"
#include "JsonObjectConverter.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/Pawn.h"
#include "Components/SceneComponent.h"
#include "UBrowserWidget.h"
#include "USpectatorManagerSettings.h"
#include "UA2GameUserSettings.h"
#include "Blueprint/UserWidget.h"
#include "Engine/GameInstance.h"
#include "Engine/World.h"
#include "HttpModule.h"
#include "Interfaces/IHttpRequest.h"
#include "Interfaces/IHttpResponse.h"

DEFINE_LOG_CATEGORY_STATIC(LogSpectatorOverlay, Log, All);

// slot 88, 0x14546a630
void UOverlayUISubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection); // 0x1414129a0 (bInitialized +0x38 = 1)
	bOverlayActive = false;        // +0x40
}

// slot 89, 0x1454619e0 (tail-jumps to the parent)
void UOverlayUISubsystem::Deinitialize()
{
	Super::Deinitialize();
}

// FTickableGameObject sub-vtable, 0x1454885d0 (this = the tickable at +0x30)
void UOverlayUISubsystem::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime); // the tickable's own empty base (0x140f9a450 slot)
	if (!Browser || !Browser->IsVisible() || !bOverlayActive)
	{
		return;
	}
	UWorld* World = GetWorld();
	World->GetSubsystem<UA2ReplaySystem>()->GetLiveFrame(LatestFrame); // 0x145358580 -> 0x145465700
	// The live frame is converted to JSON (FReplayFrame::StaticStruct 0x14531b6c0, UStructToJsonObjectString 0x14400c1b0, pretty print)
	// and the string is dropped unused, as in shipping.
	FString FrameJson;
	FJsonObjectConverter::UStructToJsonObjectString(FReplayFrame::StaticStruct(), &LatestFrame, FrameJson, 0, 0, 0, nullptr, true);

	FLocalPlayerData2 PlayerData; // default from the global 0x14953C2E0 (zero vector)
	if (APlayerController* PlayerController = World->GetFirstPlayerController()) // 0x14403b600
	{
		if (USceneComponent* Root = PlayerController->GetPawn() ? PlayerController->GetPawn()->GetRootComponent() : nullptr) // +0x2D8 -> +0x1A8
		{
			PlayerData.position = Root->GetComponentLocation(); // ComponentToWorld translation +0x1F0
		}
	}
	FString PlayerJson;
	if (FJsonObjectConverter::UStructToJsonObjectString(FLocalPlayerData2::StaticStruct(), &PlayerData, PlayerJson, 0, 0, 0, nullptr, true))
	{
		Browser->ExecuteJavascript(FString(TEXT("window.overlayConnector.event('localPlayerData', ")) + PlayerJson + FString(TEXT(");"))); // 0x1451ae7d0
	}
}

TStatId UOverlayUISubsystem::GetStatId() const
{
	RETURN_QUICK_DECLARE_CYCLE_STAT(UOverlayUISubsystem, STATGROUP_Tickables);
}

// native thunk 0x145330710, impl 0x145468df0
void UOverlayUISubsystem::HandleOnConsoleMessage(const FString& Message, const FString& Source, int32 Line)
{
	UE_LOG(LogSpectatorOverlay, Log, TEXT("%s"), *Message);
}

// 0x14547b280
void UOverlayUISubsystem::ReloadOverlay()
{
	if (Browser) // +0x48
	{
		Browser->LoadURL(Browser->GetUrl()); // 0x14514e890 / 0x14514ef40
	}
}

// 0x145484750
void UOverlayUISubsystem::ShowOverlay()
{
	UE_LOG(LogSpectatorOverlay, Warning, TEXT("Adding Overlay UI"));
	const USpectatorManagerSettings* Settings = GetDefault<USpectatorManagerSettings>();
	UA2GameUserSettings* GameUserSettings = Cast<UA2GameUserSettings>(UGameUserSettings::GetGameUserSettings());
	if (Settings->BrowserWidget == nullptr || !Settings->BrowserWidget->IsChildOf(UBrowserWidget::StaticClass())) // CDO +0x40
	{
		UE_LOG(LogSpectatorOverlay, Error, TEXT("Browser widget not set for spectator UI"));
		return;
	}
	// shipping does not null-check GameUserSettings
	if (GameUserSettings->SpectatorOverlayUrl.Len() <= 1) // +0x148 (shipping only logs, then requests anyway)
	{
		UE_LOG(LogSpectatorOverlay, Error, TEXT("No OverlayUrl set"));
	}
	const FString Url = GameUserSettings->SpectatorOverlayUrl;
	UE_LOG(LogSpectatorOverlay, Warning, TEXT("Making request to %s to check if server is running"), *Url);
	TSharedRef<IHttpRequest, ESPMode::ThreadSafe> Request = FHttpModule::Get().CreateRequest(); // vt+0x40
	Request->SetURL(Url);                                                                          // vt+0x68
	// lambda instance vtable 0x14856dfc8, body 0x145458eb0 (captures this)
	Request->OnProcessRequestComplete().BindLambda([this](FHttpRequestPtr, FHttpResponsePtr, bool bConnectedSuccessfully)
	{
		if (bConnectedSuccessfully)
		{
			UE_LOG(LogSpectatorOverlay, Warning, TEXT("Success! UI server is up."));
			OnOverlayServerUp(); // 0x145459f70
		}
		else
		{
			UE_LOG(LogSpectatorOverlay, Warning, TEXT("Failure! UI server is not up."));
		}
	});
	Request->ProcessRequest(); // vt+0xD0
}

// 0x145468e20
void UOverlayUISubsystem::HideOverlay()
{
	if (Browser)
	{
		Browser->ExecuteJavascript(TEXT("window.overlayConnector.event('hide', true);")); // 0x1451ae7d0
		Browser->SetVisibility(ESlateVisibility::Hidden); // vt+0x2C8 (2)
		bOverlayActive = false;
	}
}

// 0x145459f70
void UOverlayUISubsystem::OnOverlayServerUp()
{
	const USpectatorManagerSettings* Settings = GetDefault<USpectatorManagerSettings>();
	UA2GameUserSettings* GameUserSettings = Cast<UA2GameUserSettings>(UGameUserSettings::GetGameUserSettings());
	if (Browser)
	{
		if (Browser->GetUrl() != GameUserSettings->SpectatorOverlayUrl)
		{
			Browser->LoadURL(GameUserSettings->SpectatorOverlayUrl);
			UE_LOG(LogSpectatorOverlay, Error, TEXT("Overlay URL was wrong"));
		}
		else
		{
			UE_LOG(LogSpectatorOverlay, Error, TEXT("Overlay URL was right"));
		}
		Browser->SetVisibility(ESlateVisibility::Visible);
		bOverlayActive = true;
		return;
	}
	UWorld* World = GetWorld();                                               // 0x143f835a0
	UGameInstance* GameInstance = World ? World->GetGameInstance() : nullptr; // 0x14391e0e0
	UBrowserWidget* Widget = nullptr;
	if (GameInstance)
	{
		TSubclassOf<UUserWidget> WidgetClass = Settings->BrowserWidget.Get(); // CDO +0x40
		Widget = Cast<UBrowserWidget>(CreateWidget<UUserWidget>(GameInstance, WidgetClass)); // 0x1432ee910
	}
	if (Widget)
	{
		Widget->AddToViewport(0); // 0x1432ebd40
		Browser = Widget->Browser; // +0x2E0
		Browser->LoadURL(GameUserSettings->SpectatorOverlayUrl);
		Browser->SetVisibility(ESlateVisibility::Visible);
		Browser->OnConsoleMessage.AddDynamic(this, &UOverlayUISubsystem::HandleOnConsoleMessage); // +0x198
	}
	else
	{
		UE_LOG(LogSpectatorOverlay, Error, TEXT("Error creating browser widget"));
	}
	bOverlayActive = true;
}
