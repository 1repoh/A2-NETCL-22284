// @reconstructed
// NOTE: addr-audit 2026-12-05: Hex-Rays data refs re-resolved against the exe (+0x10 selector-base fix applied).
// NOTE: StartPushToTalk/StopPushToTalk declarations by the AVRPlayerController helper.
// NOTE: bin3: ctor, BeginPlay/EndPlay (partial), ReceiveChannelJoinTokens storage, ReceiveVivoxLoginToken, RequestVivoxLoginToken,
// NOTE:   UpdateVivoxPositionalSettings. Real vtable 0x148492b08. The Vivox calls go through UA2VOIPSubsystem (+0x190), whose
// NOTE:   native API is not reconstructed yet: 0x145431f60 (disconnect/logout), 0x1454322c0 (login with token),
// NOTE:   0x145433210 (make login token), 0x145432a40 (make channel join token), 0x14541bd20 (join channel), 0x1454439b0 (start PTT).
// NOTE: 2026-12-07: TickComponent (except its async Vivox push), ForceVivoxReconnect, the a2.ChangeVoipPositionalSettings command done;
// NOTE:   Vivox SDK calls (login/logout/join/PTT) are TODO(vivox) (plugin to be added); RequestChannelJoinTokens / RequestVivoxLoginToken need UA2VOIPSubsystem's token
// NOTE:   generators 0x145432a40 / 0x145433210 and the +0x70 delegate (UA2VOIPSubsystem is not owned here).
#include "UA2OnlineCommunicationsComponent.h"
#include "UA2VOIPSubsystem.h"
#include "UA2AuthSubsystem.h"
#include "HAL/IConsoleManager.h"
#include "GameFramework/Actor.h"
#include "Engine/GameInstance.h"
#include "AVRPlayerController.h"
#include "AVRPawn.h"
#include "ASpectatorCameraManagerPawn.h"
#include "ALevelEditorPawn.h"
#include "Camera/CameraComponent.h"
#include "DrawDebugHelpers.h"
#include "Engine/World.h"

// Shipping category 0x149c5cab8 (LogA2VOIPSubsystem, defined file-static in UA2VOIPSubsystem.cpp).
DEFINE_LOG_CATEGORY_STATIC(LogA2VOIP, Log, All);

// 0x14540dc20
UA2OnlineCommunicationsComponent::UA2OnlineCommunicationsComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	DrawDebug = false;
	SetIsReplicatedByDefault(true);
}

// 0x145418580
void UA2OnlineCommunicationsComponent::BeginPlay()
{
	Super::BeginPlay();

	AActor* Owner = GetOwner();
	VOIPSubsystem = Owner->GetGameInstance()->GetSubsystem<UA2VOIPSubsystem>();

	USceneComponent* Root = Owner->GetRootComponent();
	LastOwnerLocation = Root ? Root->GetComponentLocation() : FVector::ZeroVector;
	LastOwnerForward = Root ? Root->GetForwardVector() : FVector::ForwardVector;
	LastOwnerUp = Root ? Root->GetUpVector() : FVector::UpVector;

	// TODO(vivox 0x145405b60): VOIPSubsystemDelegateHandle = VOIPSubsystem-><Vivox channel-join result multicast at +0x70, TArray of
	//   16-byte delegates, not declared in UA2VOIPSubsystem.h>.AddUObject(this, 0x145437d20). Handler shape 0x145437d20(bool bSuccess,
	//   uint8 State, const FString& Error): bSuccess && State == 1 -> bUnknown128 (+0x128) = true, VOIPSubsystem JoinChannel 0x14541bd20(
	//   ChannelIds[0] (+0x150), JoinTokens[0] (+0x180), false); !bSuccess -> Error "Vivox Channel Join returned error: %s" (LogA2VOIPSubsystem).
	AVRPlayerController* PlayerController = Cast<AVRPlayerController>(Owner);
	if (PlayerController != nullptr && PlayerController->IsLocalPlayerController() // +0x328 bit 1 (bIsPlayerController) and vtable +0x7A8
		&& IConsoleManager::Get().FindConsoleObject(TEXT("a2.ChangeVoipPositionalSettings")) == nullptr) // vtable +0xF8
	{
		// vtable +0x98 RegisterConsoleCommand(Name, Help, FConsoleCommandWithArgsDelegate, ECVF_Default); lambda instance vtable 0x148568090,
		// body 0x145411420: four arguments (Atoi, Atoi, Atod, Atoi) forwarded to the UpdateVivoxPositionalSettings server RPC (stub 0x1452eed10).
		PositionalSettingsCommand = IConsoleManager::Get().RegisterConsoleCommand(TEXT("a2.ChangeVoipPositionalSettings"),
			TEXT("Usage: a2.ChangeVoipPositionalSettings AudibleDistance ConversationDistance FadeIntensity FadeModel (0=InverseByDistance, 1=LinearByDistance, 2=ExponentialByDistance)"),
			FConsoleCommandWithArgsDelegate::CreateLambda([this](const TArray<FString>& Args)
			{
				if (Args.Num() >= 4)
				{
					UpdateVivoxPositionalSettings(FCString::Atoi(*Args[0]), FCString::Atoi(*Args[1]), FCString::Atod(*Args[2]), FCString::Atoi(*Args[3]));
				}
			}),
			ECVF_Default);
	}
}

// 0x145421f70
void UA2OnlineCommunicationsComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
	// TODO(vivox): VOIPSubsystem logout 0x145431f60: if the VivoxCore ILoginSession (subsystem +0x160, vt+0x30 State) == 2 (LoggedIn): sets
	// subsystem +0x108 = 1; for each IChannelSession at +0x110 / +0x118 / +0xE0 whose vt+0x20 State == 2 (Connected): unbinds this from its
	// event (+0x20), vt+0x58 Disconnect(false), login session vt+0x68 DeleteChannelSession(channel vt+0x48 Channel()), clears the pointer;
	// then login session vt+0x118 Logout().
	// TODO(vivox 0x140fed760): if (VOIPSubsystemDelegateHandle.IsValid()) VOIPSubsystem-><native multicast at +0x70>.Remove(VOIPSubsystemDelegateHandle);
	IConsoleManager::Get().UnregisterConsoleObject(PositionalSettingsCommand, true); // vtable +0xB0 (unconditional in shipping)
}

// 0x145445330
void UA2OnlineCommunicationsComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction); // 0x14372c3c0
	if (DrawDebug && VOIPSubsystem != nullptr)
	{
		// 0x143921120 on the subsystem's world, twice in shipping. Read as FlushPersistentDebugLines (INFERRED, not verified).
		FlushPersistentDebugLines(VOIPSubsystem->GetWorld());
	}
	if (!bUnknown128) // +0x128
	{
		return;
	}
	const double Now = GetWorld()->GetTimeSeconds(); // 0x14391f810
	const bool bPositionUpdated = Now - LastPositionUpdateTime > (double)UnknownFloatCC; // +0xD8 / +0xCC
	if (bPositionUpdated)
	{
		AVRPlayerController* PlayerController = Cast<AVRPlayerController>(GetOwner()); // +0x98
		UCameraComponent* Camera = PlayerController ? PlayerController->FindComponentByClass<UCameraComponent>() : nullptr; // 0x143505790
		if (PlayerController != nullptr && Camera != nullptr && PlayerController->GetPawn() != nullptr) // +0x2D8
		{
			APawn* Pawn = PlayerController->GetPawn();
			FVector Velocity = FVector::ZeroVector;
			if (AVRPawn* VRPawn = Cast<AVRPawn>(Pawn))
			{
				Velocity = VRPawn->PawnVelocity; // +0xDF0
			}
			LastPositionUpdateTime = GetWorld()->GetTimeSeconds();
			// 0.1 s of velocity lookahead (double constant 0x147366ee8 = (double)0.1f)
			FVector Location = Camera->GetComponentLocation() + Velocity * (double)0.1f;
			FVector Forward = Camera->GetForwardVector(); // 0x143791400
			FVector Up = Camera->GetUpVector();
			if (Pawn->IsA<ASpectatorCameraManagerPawn>() || Pawn->IsA<ALevelEditorPawn>())
			{
				// spectators and the level editor use the pawn root (+0x1A8) instead of the camera (zero / forward / up axes without one)
				USceneComponent* Root = Pawn->GetRootComponent();
				Location = Root ? Root->GetComponentLocation() : FVector::ZeroVector;
				Forward = Root ? Root->GetForwardVector() : FVector::ForwardVector;
				Up = Root ? Root->GetUpVector() : FVector::UpVector;
			}
			LastOwnerLocation = Location; // +0xE0
			LastOwnerForward = Forward;   // +0xF8
			LastOwnerUp = Up;             // +0x110
		}
	}
	if (VOIPSubsystem != nullptr)
	{
		// NOTE: shipping then queues AsyncTask(ENamedThreads 0xFF, [this, bPositionUpdated] { 0x1454798a0 }) (TFunction vtable 0x14733b590).
		// IDA folds 0x1454798a0 into 0x145478020 (wrong function bounds), so its body was not decoded; it consumes LastOwner* through the
		// subsystem's Vivox channel session. TODO(vivox): decode 0x1454798a0 (fix the IDA bounds of 0x145478020) once the plugin exists.
		(void)bPositionUpdated;
	}
}

// native thunk 0x14401eba0
void UA2OnlineCommunicationsComponent::ForceVivoxReconnect_Implementation()
{
	// slot 149, 0x1454243f0
	if (VOIPSubsystem != nullptr)
	{
		bUnknown128 = false;
		// TODO(vivox): VOIPSubsystem logout 0x145431f60 first (see EndPlay).
		UA2AuthSubsystem* AuthSubsystem = GetOwner()->GetGameInstance()->GetSubsystem<UA2AuthSubsystem>(); // owner +0x98, 0x1453d0070
		RequestVivoxLoginToken(AuthSubsystem->EOSAccountId + TEXT("WINDOWS")); // +0x120, RPC stub 0x1452ee650
	}
}

// native thunk 0x1452efa40
void UA2OnlineCommunicationsComponent::ReceiveChannelJoinTokens_Implementation(const FString& spatialJoinToken, const FString& spatialChannelId, const FString& pTTJoinToken, const FString& pTTChannelId, const FString& echoJoinToken, const FString& echoChannelId)
{
	// slot 151, 0x14543a690
	ChannelIds[0] = spatialChannelId;
	ChannelIds[1] = echoChannelId;
	ChannelIds[2] = pTTChannelId;
	JoinTokens[0] = spatialJoinToken;
	JoinTokens[1] = echoJoinToken;
	JoinTokens[2] = pTTJoinToken;
	// TODO(vivox): join one channel through VOIPSubsystem 0x14541bd20(ChannelId, JoinToken, true) (VivoxCore ILoginSession
	// GetChannelSession(ChannelId) + IChannelSession::BeginConnect(audio, text=false, switchTransmission, JoinToken, callback)). Index = <0x141111e50(0x1410ba460(), L"...")> (selects which channel to join);
	//   VOIPSubsystem-><JoinChannel 0x14541bd20>(ChannelIds[Index], JoinTokens[Index], true);
}

// native thunk 0x1452efca0
void UA2OnlineCommunicationsComponent::ReceiveVivoxLoginToken_Implementation(const FString& LoginToken)
{
	// slot 154, 0x14543b8a0
	if (!bLoginTokenReceived)
	{
		bLoginTokenReceived = true;
		// TODO(vivox): VOIPSubsystem login 0x1454322c0: warns "Tried log in to VIVOX but we don't know..." when Issuer (+0xF0) / Domain (+0xD0)
		// are empty; clears +0x108; AccountId(Issuer, UA2AuthSubsystem::EOSAccountId + "WINDOWS", Domain) (VivoxCore AccountId ctor 0x145083280);
		// LoginSession(+0x160) = IClient(+0x158) vt+0x18 GetLoginSession(AccountId); vt+0xE8 SetTransmissionMode(2, ...); vt+0x50
		// BeginLogin(Server +0x128, LoginToken, callback lambda 0x148568760 capturing the subsystem); binds the session state event (+0x38,
		// handler 0x145435230) into +0x100; then IClient vt+0x28 (object) vt+0x58(true) and IClient vt+0x30 (object) vt+0x28(IClient vt+0x30 vt+0x8 result) - meaning not decoded. Then: LoginStateChangedHandle = VOIPSubsystem-><native multicast at +0x58>.AddUObject(this, <0x145437d80>);
		// then VOIPSubsystem-><Login 0x1454322c0>(LoginToken).
	}
}

// native thunk 0x1452efd40
void UA2OnlineCommunicationsComponent::RequestChannelJoinTokens_Implementation(const FString& AccountId)
{
	// slot 153, 0x14543c570: three VOIPSubsystem join tokens (0x145432a40(AccountId, ChannelName)) for the spatial, echo and PTT
	// channels, each logged at Warning in the VOIP log category, then the ReceiveChannelJoinTokens client RPC.
	// The channel ids come from the inlined GetStationChannelURL, which only logs (Warning, twice per call in shipping) and returns ""
	// outside a dedicated server; the three tokens are made for "" in the order echo, PTT, spatial.
	FString ChannelIds3[3];
	FString Tokens[3];
	for (int32 Index = 0; Index < 3; ++Index)
	{
		UE_LOG(LogA2VOIP, Warning, TEXT("Tried to get Station Channel URL, but we're not running a dedicated server."));
		UE_LOG(LogA2VOIP, Warning, TEXT("Tried to get Station Channel URL, but we're not running a dedicated server."));
		ChannelIds3[Index] = FString();
		// TODO(vivox 0x145432a40): Tokens[Index] = VOIPSubsystem->MakeJoinToken(AccountId, ChannelIds3[Index]) (Vivox access token: vxa "join",
		//   issuer +0x138, key +0xF0, exp = UtcNow - 1970-01-01 in seconds + 90, serial +0x14C (post-increment), from = user URI of AccountId,
		//   to = channel URI; generator 0x14544d9b0 = the Vivox SDK token helper). Empty until the Vivox plugin is added.
	}
	ReceiveChannelJoinTokens(Tokens[2], ChannelIds3[2], Tokens[1], ChannelIds3[1], Tokens[0], ChannelIds3[0]); // client RPC stub 0x1452ee2e0
}

bool UA2OnlineCommunicationsComponent::RequestChannelJoinTokens_Validate(const FString& AccountId)
{
	return true;
}

// native thunk 0x1452efe00
void UA2OnlineCommunicationsComponent::RequestVivoxLoginToken_Implementation(const FString& AccountId)
{
	// slot 156, 0x14543c7b0
	// TODO(vivox 0x145433210): LoginToken = VOIPSubsystem->MakeLoginToken(AccountId) (Vivox access token: vxa "login" (FString global
	//   0x149c5cac8), issuer +0x138, key +0xF0, exp = UtcNow - 1970-01-01 in seconds + 90, serial +0x14C (post-increment), subject "" ,
	//   from = "" (user URI), generator 0x14544d9b0 = the Vivox SDK token helper). Empty until the Vivox plugin is added.
	const FString LoginToken;
	ReceiveVivoxLoginToken(LoginToken); // client RPC stub 0x1452ee5a0
}

bool UA2OnlineCommunicationsComponent::RequestVivoxLoginToken_Validate(const FString& AccountId)
{
	return true;
}

// native thunk 0x1452f0550
void UA2OnlineCommunicationsComponent::UpdateVivoxPositionalSettings_Implementation(const int32 AudibleDistnace, const int32 ConversationDistance, const double FadeIntenisty, const int32 FadeModel)
{
	// slot 150, 0x14544bc30
	VOIPSubsystem->AudibleDistance = AudibleDistnace;
	VOIPSubsystem->AudioFadeIntensityByDistance = FadeIntenisty;
	VOIPSubsystem->ConversationalDistance = ConversationDistance;
	VOIPSubsystem->FadeModel = FadeModel;                    // +0xE8
	VOIPSubsystem->OnPositionalSettingsChanged.Broadcast(); // +0x88, 0x140fda4b0
}

// shipping 0x1454438a0
void UA2OnlineCommunicationsComponent::StartPushToTalk(const FInputActionValue& Value)
{
	// TODO(vivox 0x1454438a0): if (<native Vivox client at +0x190>) {
	//   if (Cast<AVRPlayerController>(<owner at +0x98>) && 0x145511460(owner, FString(...)) ) 0x1454439b0(<+0x190>);   // transmit to the owner's channel
	//   if (<game-instance subsystem 0x1453cf6c0(GEngine world ctx)>) { query FName("global_voip") via 0x145370290; if found and enabled, 0x1454439b0(<+0x190>); } }
}

// shipping 0x1454221b0
void UA2OnlineCommunicationsComponent::StopPushToTalk(const FInputActionValue& Value)
{
	// TODO(vivox 0x1454221b0): if the native Vivox client at +0x190 is logged in (+0x148 == 1) and its login session (+0x160, vt+0x30) and channel session (+0x110, vt+0x20)
	//   are both in state 2 (connected): clear +0x120, stop audio transmission (vt calls +0x28/+0x48 with false) and set the transmission mode to none (+0xE8).
}
