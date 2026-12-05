// @reconstructed
// NOTE: done: ctor, BeginPlay (main flow), EndPlay, Tick, GetSearchResults, HandleButtonPressed.
// NOTE: left: the three native-delegate handlers bound in BeginPlay (0x145436d00, 0x145434750 on UA2AuthSubsystem
// NOTE:   native delegates at +0x90/+0x40; 0x14542bd70 on UA2SessionSubsystem native delegate at +0x48) are not
// NOTE:   reconstructed (they presumably set bReadyToSearch, fill SessionsByButtonValue and spawn Keys); the subsystems'
// NOTE:   native delegates aren't modeled yet. "IsLanEventBuild" config lookup (0x1453cf6c0/0x145370290) is a TODO.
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

AServerBrowser::AServerBrowser()
{
	PrimaryActorTick.bCanEverTick = true;
	stepDistance = 20.f;
	RefreshTiming = 5.f;

	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("RootComp"));

	HeaderTextRenderer = CreateDefaultSubobject<UAxTextRenderComponent>(TEXT("Status_Header"));
	HeaderTextRenderer->SetupAttachment(RootComponent);
	HeaderTextRenderer->SetText(FText::FromString(TEXT("Waiting for Platform Auth")));
	HeaderTextRenderer->SetHorizontalAlignment(EHTA_Center);
	HeaderTextRenderer->SetVerticalAlignment(EVRTA_TextTop);
	HeaderTextRenderer->SetRelativeLocationAndRotation(FVector(0.0, 0.0, 90.0), HeaderTextRenderer->GetRelativeRotation());
	HeaderTextRenderer->SetRelativeScale3D(FVector(1.0, 1.0, 1.0));
	HeaderTextRenderer->RenderCullDistanceInMeters = 20.f;

	ClientNetCLTextRenderer = CreateDefaultSubobject<UAxTextRenderComponent>(TEXT("CL_Header"));
	ClientNetCLTextRenderer->SetupAttachment(RootComponent);
	ClientNetCLTextRenderer->SetText(FText::FromString(FString::Printf(TEXT("Client Net CL %d\\nClient Checksum %d"),
		FNetworkVersion::GetNetworkCompatibleChangelist(), FNetworkVersion::GetLocalNetworkVersion(true))));
	ClientNetCLTextRenderer->SetHorizontalAlignment(EHTA_Right);
	ClientNetCLTextRenderer->SetVerticalAlignment(EVRTA_TextCenter);
	ClientNetCLTextRenderer->SetRelativeLocationAndRotation(FVector(0.0, 0.0, 55.0), ClientNetCLTextRenderer->GetRelativeRotation());
	ClientNetCLTextRenderer->SetRelativeScale3D(FVector(1.0, 1.0, 1.0));
	ClientNetCLTextRenderer->RenderCullDistanceInMeters = 20.f;
}

void AServerBrowser::BeginPlay()
{
	Super::BeginPlay();

	bReadyToSearch = false;
	bSearchInProgress = false;

	// TODO(ida 0x1453cf6c0 / 0x145370290): reads config bool "IsLanEventBuild"; assumed false here.
	const bool bIsLanEventBuild = false;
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
		ClientNetCLTextRenderer->SetText(FText::FromString(FString::Printf(TEXT("Client Net CL %d\\nClient Checksum %d"),
			FNetworkVersion::GetNetworkCompatibleChangelist(), FNetworkVersion::GetLocalNetworkVersion(true))));
		// TODO(ida 0x145417f60): AuthDelegateHandleA = AuthSubsystem native delegate (+0x90).AddUObject(this, 0x145436d00);
		//   AuthDelegateHandleB = AuthSubsystem native delegate (+0x40).AddUObject(this, 0x145434750);
		//   SessionSearchDelegateHandle = SessionSubsystem native delegate (+0x48).AddUObject(this, 0x14542bd70);
		//   if AuthSubsystem byte +0x173 is set (already logged in), calls handler 0x145434750(this, true, FString("")).
		(void)SessionSubsystem;
		(void)AuthSubsystem;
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
	// TODO(ida 0x145421e10): removes AuthDelegateHandleA / AuthDelegateHandleB from UA2AuthSubsystem native delegates
	// (+0x90 / +0x40) and SessionSearchDelegateHandle from UA2SessionSubsystem (+0x48), each only if valid.
}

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
