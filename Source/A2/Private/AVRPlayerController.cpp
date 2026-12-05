// @reconstructed
// NOTE: addr-audit 2026-12-05: Hex-Rays data refs re-resolved against the exe (+0x10 selector-base fix applied).
// NOTE: AVRPlayerController. Original source file: A2\Source\A2\Private\VR\VRPlayerController.cpp (from UE_LOG records). Log category = LogTemp.
// NOTE: Done: all 11 UFUNCTIONs (RPC _Implementation bodies = new game virtuals at slots 492..499), ctor, GetLifetimeReplicatedProps, BeginPlay (partial), EndPlay, CalcCamera, OnPossess,
// NOTE:   EOS/mothership login handlers (mothership one partial), FocusGameWindow, Tick (0x145514370), SetupInputComponent (binary slot 455, 0x145512290) with 36 input handlers,
// NOTE:   EnableSpectatorMode (0x14550F6C0, partial), SelectGrabConfigForDevice (0x1455115F0), FVRControllerState layout (A2Types.h, 0x110), unpredicted-history element (0x70), listener array (+0xC20),
// NOTE:   UpdateUnpredictedHistory (0x145513730; except the device query), LoginWithKeyResponseHandler (0x1455119a0, partial), pawn hand-off (AVRPawn 0x1454dbb40, AVRGorillaPawn 0x1454dba80),
// NOTE:   all external bindings (UImGuiManager::ToggleImGui, UInstantReplaySubsystem::SaveInstantReplay, UA2OnlineCommunicationsComponent::Start/StopPushToTalk; their bodies are TODOs in those classes).
// NOTE: Also done (01:20-02:25): station-dashboard login/roles flow (LoginWithKey, GetUserRoles, GetUserRolesResponseHandler 0x145510c40),
// NOTE:   HandleMothershipLoginFlowComplete (stock OSS identity API), the dev button-combo listener FVRDevComboListener (0x145510d80),
// NOTE:   EnableSpectatorMode (USandboxEngine::bLocalSpectatorMode), ctor engine calls (SetViewTarget, SetGenerateOverlapEvents, SetVisibility, SetVisibleFlag).
// NOTE: Left: the fork-only motion-controller query inside UpdateUnpredictedHistory (modular feature named by FName global 0x1498968E0; not stock UE 5.4),
// NOTE:   mothershipToken copy from the fork net-id type, the ImGui style body (0x14549f590; no ImGui module), OculusXR device type (0x144f050d0; not an A2 dep),
// NOTE:   listener callees (0x1454a6a70, 0x1454ebf90, 0x14550f820, 0x145514b30), FBodyInstance setter 0x143cac7e0, UA2PlayerEntity role-color setter 0x14543fde0,
// NOTE:   progression-binder call 0x14545e8b0 and AVRPawn call 0x1454e2000 in the mothership handler, UA2AuthSubsystem call 0x14541aa30.
// NOTE: Finding: push model is active for AVRPawn::VivoxParticipantID (0x141e33770 = MarkPropertyDirty(obj, NetPushId, RepIndex 0x17)).
// NOTE: Finding: input handlers use FEnhancedInputActionHandlerValueSignature (BindAction template 0x14535C510/0x14550DDF0, non-inlined copy 0x14550DD40);
// NOTE:   void() handlers use 0x14535C580/0x145491050. Trigger/grip "pressed" threshold is 0.5f. vtable slot 455 = APlayerController::SetupInputComponent.
#include "AVRPlayerController.h"
#include "AVRPawn.h"
#include "AVRGorillaPawn.h"
#include "USpectatorManager.h"
#include "UNetVarsManager.h"
#include "USandboxEngine.h"
#include "UImGuiManager.h"
#include "UInstantReplaySubsystem.h"
#include "HeadMountedDisplayTypes.h"
#include "UA2AuthSubsystem.h"
#include "UA2OnlineCommunicationsComponent.h"
#include "UA2OwningConnectionInterface.h"
#include "UGrabConfig.h"
#include "UServerSwitcherComponent.h"
#include "A2StationDashboardClient.h"
#include "UA2ProgressionBinderSystem.h"
#include "AAProgressionTypes.h"
#include "OnlineSubsystem.h"
#include "Interfaces/OnlineIdentityInterface.h"
#include "Net/Core/PushModel/PushModel.h"
#include "UA2StationDashboardSubsystem.h"
#include "Camera/CameraComponent.h"
#include "Camera/PlayerCameraManager.h"
#include "Components/SceneComponent.h"
#include "MotionControllerComponent.h"
#include "Engine/CollisionProfile.h"
#include "Engine/Engine.h"
#include "Engine/GameInstance.h"
#include "Engine/GameViewportClient.h"
#include "Engine/LocalPlayer.h"
#include "TimerManager.h"
#include "EnhancedInputSubsystems.h"
#include "EnhancedInputComponent.h"
#include "IXRTrackingSystem.h"
#include "IHeadMountedDisplay.h"
#include "Kismet/GameplayStatics.h"
#include "Framework/Application/SlateApplication.h"
#include "Widgets/SWindow.h"
#include "Net/UnrealNetwork.h"
#if PLATFORM_WINDOWS
#include "Windows/WindowsHWrapper.h"
#endif

bool AVRPlayerController::bDevInputsEnabled = false;

static_assert(sizeof(FVRControllerState) == 0x110, "FVRControllerState must match the shipping size");
static_assert(sizeof(FVRUnpredictedHistoryPoint) == 0x70, "unpredicted-history element must match the shipping size");
static_assert(offsetof(FVRControllerState, LeftHandLocation) == 0x60 && offsetof(FVRControllerState, RightHandRotation) == 0xA8, "FVRControllerState layout");
static_assert(offsetof(FVRControllerState, LeftThrusterValue) == 0xC4 && offsetof(FVRControllerState, RightGripValue) == 0xDC, "FVRControllerState layout");
static_assert(offsetof(FVRControllerState, TurnAxis) == 0xE4 && offsetof(FVRControllerState, TurnLeftHandAxis) == 0xEC, "FVRControllerState layout");

// 0x14550e030. Starts with FObjectInitializer::Get() -> default constructor.
AVRPlayerController::AVRPlayerController()
{
	maxUnpredictedHistoryPoints = 15;
	bEnableTouchEvents = false; // +0x54C &= ~4
	// TODO(ida 0x14550e030): the ctor also initialises the IImGuiDebuggable sub-object at +0x860 (float 0.02f at +0x880), zeroes FVectors at +0x9C8/+0xA58/+0xA70
	// and several TArrays/strings (all default-constructed here).
	RootComponent->bUseAttachParentBound = true; // RootComponent+0x191 |= 0x20

	vrRoot = CreateDefaultSubobject<USceneComponent>(TEXT("vrDeviceRoot"));
	vrRoot->bUseAttachParentBound = true;
	vrOffset = CreateDefaultSubobject<USceneComponent>(TEXT("vrOffset"));
	vrOffset->bUseAttachParentBound = true;
	vrCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("vrCamera"));
	vrCamera->bLockToHmd = true; // +0x251 |= 8
	vrCamera->SetActive(true, false); // vtable +0x2D0 (UActorComponent::SetActive)
	vrCamera->bUseAttachParentBound = true;
	vrCamera->bAutoActivate = false; // +0x42 &= ~4
	SetViewTarget(this); // 0x143d381f0 APlayerController::SetViewTarget(this, FViewTargetTransitionParams{0.f, VTBlend_Cubic, 2.f, false}); no-op here (PlayerCameraManager +0x350 is null in the ctor)

	rightMotionController = CreateDefaultSubobject<UMotionControllerComponent>(TEXT("RightMotionController"));
	rightMotionController->SetTrackingMotionSource(FName(TEXT("Right"))); // 0x142b038f0
	rightMotionController->SetGenerateOverlapEvents(false); // 0x1437a72b0
	rightMotionController->BodyInstance.SetInstanceNotifyRBCollision(false); // 0x143cac7e0 (bNotifyRigidBodyCollision, +0x5B bit 3)
	rightMotionController->SetCollisionProfileName(UCollisionProfile::NoCollision_ProfileName, true); // vtable +0x738; profile global qword_149A00640 (assumed NoCollision)
	rightMotionController->bUseAttachParentBound = true;
	rightMotionController->bAutoActivate = false;
	rightMotionController->SetVisibility(false); // 0x1437f2740 (bool, EVisibilityPropagation::DirtyOnly)

	leftMotionController = CreateDefaultSubobject<UMotionControllerComponent>(TEXT("LeftMotionController"));
	leftMotionController->SetTrackingMotionSource(FName(TEXT("Left")));
	leftMotionController->SetGenerateOverlapEvents(false); // 0x1437a72b0
	leftMotionController->BodyInstance.SetInstanceNotifyRBCollision(false); // 0x143cac7e0
	leftMotionController->SetCollisionProfileName(UCollisionProfile::NoCollision_ProfileName, true);
	leftMotionController->bUseAttachParentBound = true;
	leftMotionController->bAutoActivate = false;
	leftMotionController->SetVisibility(false); // 0x1437f2740

	vrRoot->SetupAttachment(RootComponent); // 0x1437f3690 (child, parent, NAME_None)
	vrOffset->SetupAttachment(vrRoot);
	vrCamera->SetupAttachment(vrOffset);
	rightMotionController->SetupAttachment(vrOffset);
	leftMotionController->SetupAttachment(vrOffset);

	onlineCommunicationsComponent = CreateDefaultSubobject<UA2OnlineCommunicationsComponent>(TEXT("CommunicationsComponent"));
	serverSwitcherComponent = CreateDefaultSubobject<UServerSwitcherComponent>(TEXT("ServerSwitcherComponent"));
	RootComponent->SetVisibleFlag(false); // 0x1437f2440: bVisible bit (+0x190 bit 3) + push-model dirty (rep index 9), no side effects
}

void AVRPlayerController::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(AVRPlayerController, mothershipId);
	DOREPLIFETIME(AVRPlayerController, mothershipToken);
}

// Button-combo matcher used by FVRDevComboListener (shipping 0x14550f150). Compares the low four bits of the left
// (+0xC0) and right (+0xD0) hand button bytes of FVRControllerState with the combo; fires once per press
// (latched until the buttons change).
struct FVRButtonCombo
{
	uint8 LeftButtons = 0;   // +0x00 (low 4 bits compared with FVRControllerState +0xC0)
	uint8 Pad1[15] = {};
	uint8 RightButtons = 0;  // +0x10 (low 4 bits compared with FVRControllerState +0xD0)
	uint8 Pad2[15] = {};
	bool bLatched = false;   // +0x20

	bool Matches(const FVRControllerState& State)
	{
		const uint8 Left = reinterpret_cast<const uint8*>(&State)[0xC0];
		const uint8 Right = reinterpret_cast<const uint8*>(&State)[0xD0];
		if (((Left ^ LeftButtons) & 0xF) != 0 || ((Right ^ RightButtons) & 0xF) != 0)
		{
			bLatched = false;
		}
		else if (!bLatched)
		{
			bLatched = true;
			return true;
		}
		return false;
	}
};

// Native controller-state listener added by BeginPlay (96 bytes, vtable 0x1485783A0, dtor 0x14550e740,
// OnControllerStateUpdated 0x145510d80). Only active while dev inputs are enabled (Client_SetDevInputsEnabled).
// Combo A (left trigger+brake, right grip+big booster) pokes a game-instance subsystem. Pressing combo B (left
// grip+brake, right trigger+big booster) three times within 2 s toggles a pawn debug mode (AVRPawn +0x1C51).
class FVRDevComboListener : public IVRControllerStateListener
{
public:
	virtual bool OnControllerStateUpdated(AVRPlayerController* PlayerController, const FVRControllerState& State, float DeltaTime) override
	{
		if (!AVRPlayerController::bDevInputsEnabled) // global 0x149C5D2C0
		{
			return false;
		}
		AVRPawn* VRPawn = Cast<AVRPawn>(PlayerController->GetPawn());

		// Shipping rewrites the combo bitfields on every call (constant bool bitfields). Only the low 4 bits matter.
		bUnknown8 = false;
		ComboA.LeftButtons = (ComboA.LeftButtons & 0x69) | 0x16;  // left trigger + brake
		ComboA.RightButtons |= 0x15;                               // right grip + big booster
		if (ComboA.Matches(State))
		{
			if (UGameInstance* GI = PlayerController->GetGameInstance()) // 0x143506b50
			{
				// TODO(ida 0x1454a6a70): GI-><subsystem, class from StaticClass_27 via 0x14391e220>-><unidentified call>(); not identified yet.
				(void)GI;
			}
			return true;
		}

		ComboB.LeftButtons |= 0x15;                                // left grip + brake
		ComboB.RightButtons = (ComboB.RightButtons & 0x69) | 0x16; // right trigger + big booster
		if (!ComboB.Matches(State))
		{
			if (PressCount >= 3 || TimeSinceLastPress <= 2.0f)
			{
				TimeSinceLastPress += DeltaTime;
			}
			else
			{
				PressCount = 0;
			}
			if (bDebugModeActive)
			{
				// TODO(ida 0x145514b30): per-frame update of the pawn debug mode (this+9, PlayerController, State).
				return true;
			}
			return false;
		}

		++PressCount;
		if (PressCount % 3 == 0)
		{
			// TODO(ida 0x1454ebf90): VRPawn-><APlayerRenderer-related call>(PressCount / 3); not identified yet.
			if (((uint32)PressCount / 3u) & 1u)
			{
				bDebugModeActive = true;
				// TODO(ida 0x145510ec8): VRPawn->+0x1C51 = true, then a VRPawn setter called with true; neither is declared on AVRPawn yet.
				TimeSinceLastPress = 0.f;
				return true;
			}
			// TODO(ida 0x14550f820): exit the pawn debug mode (this+9, PlayerController); then VRPawn->+0x1C51 = false and the same setter with false.
			PressCount = 0;
		}
		TimeSinceLastPress = 0.f;
		return true;
	}

private:
	bool bUnknown8 = false;        // +0x08 (cleared each call)
	bool bDebugModeActive = false; // +0x09
	FVRButtonCombo ComboA;         // +0x0C
	FVRButtonCombo ComboB;         // +0x30
	int32 PressCount = 0;          // +0x54
	float TimeSinceLastPress = 0.f; // +0x58
};

// 0x14550e850
void AVRPlayerController::BeginPlay()
{
	Super::BeginPlay();
	if (!IsLocalController())
	{
		SetActorTickEnabled(false);
	}
	leftMotionController->SetComponentTickEnabled(false);
	rightMotionController->SetComponentTickEnabled(false);
	bVRBegunPlay = true;
	SetIgnoreLookInput(true);

	UE_LOG(LogTemp, Display, TEXT("Enabling cursor always because this is VR and windows"));
	ConsoleCommand(TEXT("CommonUI.AlwaysShowCursor true"), true);
	FocusGameWindow();

	{
		FTimerHandle TimerHandle; // local, discarded
		GetWorldTimerManager().SetTimer(TimerHandle, FTimerDelegate::CreateUObject(this, &AVRPlayerController::BeginPlayTimerCallback),
			2.0f, false, -1.0f); // 0x143fcc4a0; rate 2.0 (0x147366f50), first delay -1.0 (0x147350034)
	}

	activeGrabConfig = NewObject<UGrabConfig>(this, grabConfigDefault.Get()); // 0x1411b4320

	UEnhancedInputLocalPlayerSubsystem* InputSubsystem = nullptr;
	if (ULocalPlayer* LocalPlayer = GetLocalPlayer())
	{
		InputSubsystem = LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>();
	}
	const FVRUnpredictedHistoryPoint DefaultHistoryPoint; // zero vectors/rotator, Timestamp -1.0, flags 0
	LeftHandUnpredictedHistory.Init(DefaultHistoryPoint, maxUnpredictedHistoryPoints);  // 0x145511520 = TArray<FVRUnpredictedHistoryPoint>::Init
	RightHandUnpredictedHistory.Init(DefaultHistoryPoint, maxUnpredictedHistoryPoints);
	UnpredictedHistoryIndex = 0;

	UImGuiManager* ImGuiManager = GetWorld()->GetSubsystem<UImGuiManager>(); // 0x1445be300
	if (InputSubsystem)
	{
		for (UInputMappingContext* Mapping : imGuiDebugKeyboardMappings)
		{
			InputSubsystem->AddMappingContext(Mapping, 1);
		}
		Cast<UEnhancedInputComponent>(InputComponent)->BindAction(ShowDebugWindow, ETriggerEvent::Started, ImGuiManager, &UImGuiManager::ToggleImGui); // 0x1445c3e50
	}

	if (GetNetMode() == NM_DedicatedServer)
	{
		leftMotionController->DestroyComponent();
		rightMotionController->DestroyComponent();
		vrCamera->DestroyComponent();
		vrOffset->DestroyComponent();
	}
	else if (UA2AuthSubsystem* AuthSubsystem = GetGameInstance()->GetSubsystem<UA2AuthSubsystem>())
	{
		if (AuthSubsystem->A2IsMothershipLoggedIn())
		{
			HandleMothershipLoginFlowComplete(true, FString());
		}
		MothershipLoginFlowCompleteHandle = AuthSubsystem->OnMothershipLoginFlowComplete.AddUObject(this, &AVRPlayerController::HandleMothershipLoginFlowComplete);
		EOSLoginFlowCompleteHandle = AuthSubsystem->OnEOSLoginFlowComplete.AddUObject(this, &AVRPlayerController::HandleEOSLoginFlowComplete);
		AuthSubsystem->Login();
		if (AuthSubsystem->A2GetEOSAccountId().Len() > 0 && GetLocalRole() == ROLE_AutonomousProxy && onlineCommunicationsComponent)
		{
			onlineCommunicationsComponent->RequestVivoxLoginToken(AuthSubsystem->A2GetEOSAccountId() + TEXT("WINDOWS"));
		}
	}

	// 0x14550f012..0x14550f024: GameInstance subsystem lookup, then netVarSystem (+0x58) byte +0x41 != 0 -> EnableSpectatorMode().
	// +0x41 is the same flag UNetVarsManager::IsNetVarSystemReady returns (0x14466a430); its exact meaning is unverified.
	if (UGameInstance* GI = GetGameInstance())
	{
		if (UNetVarsManager* NetVarsManager = GI->GetSubsystem<UNetVarsManager>())
		{
			if (NetVarsManager->IsNetVarSystemReady())
			{
				EnableSpectatorMode();
			}
		}
	}

	ControllerStateListeners.Add(new FVRDevComboListener()); // 96-byte listener, vtable 0x1485783A0
}

// 0x14550faa0
void AVRPlayerController::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (OwnedVRPawnOnServer != GetPawn() && OwnedVRPawnOnServer)
	{
		OwnedVRPawnOnServer->Destroy();
	}
	Super::EndPlay(EndPlayReason);
	UA2AuthSubsystem* AuthSubsystem = GetGameInstance()->GetSubsystem<UA2AuthSubsystem>();
	if (EOSLoginFlowCompleteHandle.IsValid())
	{
		AuthSubsystem->OnEOSLoginFlowComplete.Remove(EOSLoginFlowCompleteHandle);
	}
	if (MothershipLoginFlowCompleteHandle.IsValid())
	{
		AuthSubsystem->OnMothershipLoginFlowComplete.Remove(MothershipLoginFlowCompleteHandle);
	}
	bVRBegunPlay = false;
	for (IVRControllerStateListener* Listener : ControllerStateListeners)
	{
		delete Listener; // virtual scalar-deleting dtor (vtable slot 0, flag 1)
	}
	ControllerStateListeners.Empty();
}

// 0x14550f130
void AVRPlayerController::CalcCamera(float DeltaTime, FMinimalViewInfo& OutResult)
{
	vrCamera->GetCameraView(DeltaTime, OutResult);
}

// 0x145511b10
void AVRPlayerController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);
	if (AVRPawn* VRPawn = Cast<AVRPawn>(InPawn))
	{
		OwnedVRPawnOnServer = VRPawn;
	}
	AttachToActor(InPawn, FAttachmentTransformRules::SnapToTargetNotIncludingScale); // rules global 0x149543BB4 = {2,2,1,false}
}

// 0x145510f50
void AVRPlayerController::HandleEOSLoginFlowComplete(bool bWasSuccess, const FString& Error)
{
	if (!bWasSuccess)
	{
		UE_LOG(LogTemp, Display, TEXT("EOS Login failed for reason %s"), *Error);
	}
	UA2AuthSubsystem* AuthSubsystem = GetGameInstance()->GetSubsystem<UA2AuthSubsystem>();
	if (AuthSubsystem->A2GetEOSAccountId().Len() > 0 && GetLocalRole() == ROLE_AutonomousProxy && onlineCommunicationsComponent)
	{
		onlineCommunicationsComponent->RequestVivoxLoginToken(AuthSubsystem->A2GetEOSAccountId() + TEXT("WINDOWS"));
	}
}

// 0x145511070
void AVRPlayerController::HandleMothershipLoginFlowComplete(bool bWasSuccess, const FString& Error)
{
	if (!bWasSuccess)
	{
		UE_LOG(LogTemp, Error, TEXT("AVRPlayerController::HandleMothershipLoginFlowComplete: login failed for reason %s."), *Error);
		return;
	}
	IOnlineSubsystem* Mothership = IOnlineSubsystem::Get(FName("MOTHERSHIP")); // 0x144f41770
	if (!Mothership)
	{
		UE_LOG(LogTemp, Error, TEXT("AVRPlayerController::HandleMothershipLoginFlowComplete: unable to get mothership online subsystem."));
		return;
	}
	IOnlineIdentityPtr Identity = Mothership->GetIdentityInterface(); // vt +0x80
	if (!Identity.IsValid())
	{
		UE_LOG(LogTemp, Error, TEXT("AVRPlayerController::HandleMothershipLoginFlowComplete: could not get identity interface from mothership."));
		return;
	}
	FUniqueNetIdPtr UserId = Identity->GetUniquePlayerId(0); // vt +0xF0
	if (!UserId.IsValid())
	{
		UE_LOG(LogTemp, Error, TEXT("AVRPlayerController::HandleMothershipLoginFlowComplete: user ID is invalid."));
		return;
	}
	mothershipId = UserId->ToString(); // vt +0x30
	// TODO(ida 0x145511070): shipping copies an FString stored inside the mothership net-id object (+0x38, Meta fork's FUniqueNetId subclass)
	//   into mothershipToken. That type isn't in stock UE 5.4, so the copy isn't reconstructed; mothershipToken keeps its previous value.
	MARK_PROPERTY_DIRTY_FROM_NAME(AVRPlayerController, mothershipId, this);    // push model, rep index 15 (0x141e33770)
	MARK_PROPERTY_DIRTY_FROM_NAME(AVRPlayerController, mothershipToken, this); // rep index 16

	UWorld* World = GetWorld();
	if (!World)
	{
		UE_LOG(LogA2Progression, Warning, TEXT("AVRPawn::OnLoginFlowComplete: GetWorld() failed."));
		return;
	}
	if (UA2ProgressionBinderSystem* Binder = World->GetSubsystem<UA2ProgressionBinderSystem>())
	{
		// TODO(ida 0x14545e8b0): Binder-><non-reflected call> (guarded by its bool +0x40); not declared on UA2ProgressionBinderSystem yet.
	}
	else
	{
		UE_LOG(LogA2Progression, Warning, TEXT("AVRPawn::OnLoginFlowComplete: Unable to get the progression binder system."));
	}
	if (AVRPawn* VRPawn = Cast<AVRPawn>(GetPawn()))
	{
		if (IsValid(VRPawn))
		{
			// TODO(ida 0x1454e2000): VRPawn-><non-reflected call> (guarded by its bool +0x1ED8); not declared on AVRPawn yet.
			VRPawn->RefreshOnlineInventory();
		}
	}
}

// 0x145511ba0
void AVRPlayerController::HandleMothershipTokenRequest(bool bWasSuccess, const FString& Error)
{
	UE_LOG(LogTemp, Display, TEXT("AVRPlayerController::Client_RequestMothershipToken was called"));
	UA2AuthSubsystem* AuthSubsystem = GetGameInstance()->GetSubsystem<UA2AuthSubsystem>();
	if (!IsValid(AuthSubsystem))
	{
		UE_LOG(LogTemp, Error, TEXT("AVRPlayerController::Client_RequestMothershipToken: AuthSubsystem is invalid."));
		return;
	}
	if (MothershipTokenRequestHandle.IsValid())
	{
		AuthSubsystem->OnMothershipLoginFlowComplete.Remove(MothershipTokenRequestHandle);
	}
	if (!AuthSubsystem->A2IsMothershipLoggedIn())
	{
		UE_LOG(LogTemp, Error, TEXT("Mothership isn't logged in yet. Adding a callback to wait for login to complete."));
		// NOTE: shipping stores this handle at +0xAC0 (MothershipLoginFlowCompleteHandle), not +0xAD0 - kept as in the binary.
		MothershipLoginFlowCompleteHandle = AuthSubsystem->OnMothershipLoginFlowComplete.AddUObject(this, &AVRPlayerController::HandleMothershipTokenRequest);
		return;
	}
	Server_ValidateMothershipToken(AuthSubsystem->MothershipId, AuthSubsystem->MothershipToken);
}

// 0x145510030
void AVRPlayerController::FocusGameWindow()
{
	if (!IsLocalController() || !FSlateApplication::IsInitialized())
	{
		return;
	}
	UE_LOG(LogTemp, Display, TEXT("Focusing game window"));
	FSlateApplication::Get().SetAllUserFocusToGameViewport(EFocusCause::SetDirectly); // 0x1415c4a40(app, 2), identified by shape
	if (GEngine->GameViewport)
	{
		if (TSharedPtr<SWindow> Window = GEngine->GameViewport->GetWindow())
		{
			if (TSharedPtr<FGenericWindow> NativeWindow = Window->GetNativeWindow())
			{
				if (void* Handle = NativeWindow->GetOSWindowHandle())
				{
					UE_LOG(LogTemp, Display, TEXT("Focusing and setting foreground window to %s"), *Window->GetTitle().ToString());
#if PLATFORM_WINDOWS
					::SetForegroundWindow((HWND)Handle);
#endif
				}
			}
		}
	}
}

// native thunk 0x14537e5d0 -> vtable slot 495 (0x14550f1d0)
void AVRPlayerController::Client_OwningConnectionInteraction_Implementation(UObject* Object, const uint8 Argument)
{
	if (Object)
	{
		if (IA2OwningConnectionInterface* Interface = Cast<IA2OwningConnectionInterface>(Object))
		{
			Interface->OnClientOwningConnectionInteraction(Cast<AVRPawn>(GetPawn()), Argument);
		}
	}
}

// native thunk 0x14537e6a0 -> vtable slot 498 (0x14550f270)
void AVRPlayerController::Client_RequestMothershipToken_Implementation()
{
	HandleMothershipTokenRequest(true, FString());
}

// native thunk 0x14537e6c0 -> vtable slot 493 (0x14550f290)
void AVRPlayerController::Client_SetDevInputsEnabled_Implementation(bool bEnable)
{
	bDevInputsEnabled = bEnable;
}

// native thunk 0x14537e750 -> vtable slot 492 (0x14550f2a0)
void AVRPlayerController::Client_SetRoles_Implementation(const TArray<FRoleResponse>& Roles)
{
	StationDashboardRoles = Roles;
}

// native thunk 0x14537e880 (inlined)
FVector AVRPlayerController::GetCameraForwardVector() const
{
	return vrCamera->GetForwardVector();
}

// native thunk 0x14537e8d0 (inlined)
bool AVRPlayerController::GetThrustersOn() const
{
	return bThrustersOn;
}

// native thunk 0x14537ea30 (inlined)
void AVRPlayerController::OverrideGrabConfigThrowHistoryMaxTime(float time)
{
	activeGrabConfig->historyMaxTime = time;
}

// native thunk 0x14537eac0 -> vtable slot 499 (0x145511ee0)
void AVRPlayerController::Server_LoginToStationDashboard_Implementation(const FString& ClientAPIKey)
{
	UE_LOG(LogTemp, Log, TEXT("Login to station dashboard with key"));
	A2StationDashboardClient::LoginWithKey(ClientAPIKey, FOnLoginWithKeyResponse::CreateUObject(this, &AVRPlayerController::LoginWithKeyResponseHandler)); // 0x1454b5660
	if (OwnedVRPawnOnServer && OwnedVRPawnOnServer->entity)
	{
		// TODO(ida 0x14543fde0): UA2PlayerEntity (non-reflected) role-color setter, called with FColor::White:
		//   if (EntityHandle(+0xC8 Index, +0xCC Serial).IsValid()) { Fragment = 0x145424af0() (FMassEntityView(EntityManager 0x144e5d990,
		//   Handle).GetFragmentDataPtr(<StaticStruct 0x1452ea4c0>) via 0x144754ea0); Fragment->+0xEC = Color; 0x14543f960() (replication
		//   push: server time to +0x200/+0x204, then mark dirty) }. Needs those UA2Entity accessors declared (parked in unassigned_work).
	}
}

// 0x1455119A0 (the response is taken by value; the callee destroys it)
void AVRPlayerController::LoginWithKeyResponseHandler(FLoginServerResponse Response)
{
	UE_LOG(LogTemp, Log, TEXT("LoginWithKeyResponseHandler: %s"), *Response.user.user_id);
	StationDashboardPlayerId = Response.user.user_id;
	A2StationDashboardClient::GetUserRoles(Response.user.user_id, FOnGetUserRolesResponse::CreateUObject(this, &AVRPlayerController::GetUserRolesResponseHandler)); // 0x1454b04e0
}

// Empty in shipping (the timer's delegate points at a folded empty body).
void AVRPlayerController::BeginPlayTimerCallback()
{
}

// 0x145510C40 (roles taken by value; the callee destroys them)
void AVRPlayerController::GetUserRolesResponseHandler(TArray<FRoleResponse> Roles)
{
	UA2StationDashboardSubsystem* Dashboard = nullptr;
	if (UGameInstance* GI = GetGameInstance()) // 0x143506b50
	{
		Dashboard = GI->GetSubsystem<UA2StationDashboardSubsystem>(); // 0x145408170
	}
	if (!Dashboard || !OwnedVRPawnOnServer || !OwnedVRPawnOnServer->entity)
	{
		return;
	}

	const FColor RoleColor = Dashboard->GetPlayerRoleColor(Roles); // 0x1454aff10 (array copied)
	// TODO(ida 0x14543fde0): OwnedVRPawnOnServer->entity-><role-color setter>(RoleColor); see Server_LoginToStationDashboard.
	(void)RoleColor;

	// case-insensitive compare (0x140ff44f0, Stricmp) of FRoleResponse +0x20 with the wide literal L"Admin" at 0x1485793D0 (rule-3a audit: verified)
	const bool bIsAdmin = Roles.ContainsByPredicate([](const FRoleResponse& RoleEntry) { return RoleEntry.role_name.Equals(TEXT("Admin"), ESearchCase::IgnoreCase); });
	Client_SetDevInputsEnabled(bIsAdmin); // UHT caller 0x145368d00 (FName global 0x149C5C1A8)
	Client_SetRoles(Roles);               // UHT caller 0x145368d40
	StationDashboardRoles = Roles;        // +0xA40
}

// native thunk 0x14537eb60 -> vtable slot 494 (0x1455120f0)
void AVRPlayerController::Server_OwningConnectionInteraction_Implementation(UObject* Object, const uint8 Argument)
{
	if (Object)
	{
		if (IA2OwningConnectionInterface* Interface = Cast<IA2OwningConnectionInterface>(Object))
		{
			Interface->OnServerOwningConnectionInteraction(Cast<AVRPawn>(GetPawn()), Argument);
		}
	}
}

// native thunk 0x14537ec30 -> vtable slot 496 (0x145512190)
void AVRPlayerController::Server_SetVivoxParticipantID_Implementation(const FString& ParticipantID)
{
	VivoxParticipantId = ParticipantID;
	if (OwnedVRPawnOnServer)
	{
		// shipping 0x145501f40: Pawn->VivoxParticipantID = ParticipantID; MARK_PROPERTY_DIRTY (push model, rep index 0x17)
		OwnedVRPawnOnServer->SetVivoxParticipantID(ParticipantID);
	}
}

// native thunk 0x14537ecd0 -> vtable slot 497 (0x1455121d0). NewMothershipToken is not used by the shipping body.
void AVRPlayerController::Server_ValidateMothershipToken_Implementation(const FString& NewMothershipId, const FString& NewMothershipToken)
{
	mothershipId = NewMothershipId;
	UE_LOG(LogTemp, Display, TEXT("Mothership token validated: %s"), *NewMothershipId);
	if (UA2AuthSubsystem* AuthSubsystem = GetGameInstance()->GetSubsystem<UA2AuthSubsystem>())
	{
		// TODO(ida 0x14541aa30): AuthSubsystem->(non-reflected)(NewMothershipId). Decoded body: Friends = 0x145425ed0 =
		// IOnlineSubsystem::Get(World, "MOTHERSHIP")->GetFriendsInterface() (IOnlineSubsystem slot 5; logs off_1485610F0 if null).
		// If null: log off_148561210 (LogA2Auth?, byte_149C5CA50). Else: if NewMothershipId.Len() <= 0 log off_148561230; then
		// Friends->vtable+0x320 (slot 100)(TArray<FString>{ NewMothershipId }, -1, 0). Slot 100 of the Mothership (Meta fork)
		// friends interface is not identified; count the IOnlineFriends virtuals (delegate macros included) or find the fork class vtable.
		return;
	}
	UE_LOG(LogTemp, Error, TEXT("Server_ValidateMothershipToken: AuthSubsystem is invalid."));
}

// 0x145514370 (binary vtable slot 158)
void AVRPlayerController::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (!bVRBegunPlay || !GEngine || !GEngine->XRSystem.IsValid() || !GEngine->XRSystem->GetHMDDevice())
	{
		return;
	}
	if (!GEngine->XRSystem->GetHMDDevice()->IsHMDEnabled())
	{
		GEngine->XRSystem->GetHMDDevice()->EnableHMD(true);
	}

	if (CachedDeviceType == 200)
	{
		// TODO(ida 0x144f050d0): CachedDeviceType = (uint8)UOculusXRFunctionLibrary::GetDeviceType(); (OculusXRHMD is not a dependency of the A2 module)
		if (CachedDeviceType != 200)
		{
			SelectGrabConfigForDevice();
		}
	}

	// The camera and motion controllers have their own tick disabled (BeginPlay) and are ticked here, in this order.
	vrCamera->TickComponent(DeltaSeconds, LEVELTICK_All, nullptr);
	leftMotionController->TickComponent(DeltaSeconds, LEVELTICK_All, nullptr);
	rightMotionController->TickComponent(DeltaSeconds, LEVELTICK_All, nullptr);

	UpdateUnpredictedHistory(LeftHandUnpredictedHistory, true);
	UpdateUnpredictedHistory(RightHandUnpredictedHistory, false);
	++UnpredictedHistoryIndex;
	if (UnpredictedHistoryIndex >= maxUnpredictedHistoryPoints)
	{
		UnpredictedHistoryIndex = 0;
	}

	ControllerState.HeadLocation = vrCamera->GetRelativeLocation();
	ControllerState.HeadRotation = vrCamera->GetRelativeRotation();
	ControllerState.LeftHandLocation = leftMotionController->GetRelativeLocation();
	ControllerState.RightHandLocation = rightMotionController->GetRelativeLocation();
	ControllerState.LeftHandRotation = leftMotionController->GetRelativeRotation();
	ControllerState.RightHandRotation = rightMotionController->GetRelativeRotation();

	if (AVRPawn* VRPawn = Cast<AVRPawn>(GetPawn()))
	{
		// Keep the HMD centred on the pawn: move the tracking root against the head movement since the last frame.
		const FVector HeadDelta = ControllerState.HeadLocation - PreviousHeadLocation;
		vrRoot->SetRelativeLocationAndRotation(vrRoot->GetRelativeLocation() - HeadDelta, vrRoot->GetRelativeRotation());

		ControllerState.LeftHandLocation -= ControllerState.HeadLocation;
		ControllerState.RightHandLocation -= ControllerState.HeadLocation;

		VRPawn->SetControllerState(ControllerState, HeadDelta); // 0x1454dbb40

		if (AVRGorillaPawn* GorillaPawn = Cast<AVRGorillaPawn>(GetPawn()))
		{
			// NOTE: shipping nests this inside the AVRPawn branch although AVRGorillaPawn derives from APawn, not AVRPawn (dead code, kept as in the binary).
			GorillaPawn->SetControllerState(ControllerState, HeadDelta); // 0x1454dba80 (state by value)
		}

		PreviousHeadLocation = ControllerState.HeadLocation;
	}

	for (IVRControllerStateListener* Listener : ControllerStateListeners)
	{
		if (Listener->OnControllerStateUpdated(this, ControllerState, DeltaSeconds))
		{
			break;
		}
	}
}

// 0x1455115F0
void AVRPlayerController::SelectGrabConfigForDevice()
{
	// TODO(ida 0x144eeefe0): the %s is StaticEnum<EOculusXRDeviceType>()->GetNameStringByValue(CachedDeviceType) (OculusXRHMD is not an A2 dependency).
	const FString DeviceTypeName;
	UE_LOG(LogTemp, Display, TEXT("Found oculus headset type! %s isPC: %s"), *DeviceTypeName, TEXT("TRUE"));

	// EOculusXRDeviceType: 100..101 = Rift, 102..104 = Quest over Link, everything else = native Quest.
	TSubclassOf<UGrabConfig> GrabConfigClass;
	if (static_cast<uint8>(CachedDeviceType - 100) <= 1)
	{
		GrabConfigClass = grabConfigRift;
	}
	else if (static_cast<uint8>(CachedDeviceType - 102) <= 2)
	{
		GrabConfigClass = grabConfigQuestLink;
	}
	else
	{
		GrabConfigClass = grabConfigQuestNative;
	}
	activeGrabConfig = NewObject<UGrabConfig>(this, GrabConfigClass.Get()); // 0x1411b4320
}

// 0x145513730
void AVRPlayerController::UpdateUnpredictedHistory(TArray<FVRUnpredictedHistoryPoint>& History, bool bLeftHand)
{
	AActor* AttachParentActor = GetAttachParentActor(); // 0x1435045b0 (the possessed pawn: OnPossess attaches this controller to it)
	if (!AttachParentActor)
	{
		return;
	}

	FVector Position = FVector::ZeroVector;
	FRotator Orientation = FRotator::ZeroRotator;
	FVector LinearVelocity = FVector::ZeroVector;
	FVector AngularVelocity = FVector::ZeroVector;
	double SampleTime = 0.0; // NOTE: left uninitialised in shipping when no device answers
	ETrackingStatus TrackingStatus = ETrackingStatus::NotTracked;

	// TODO(ida 0x14551381c..0x145513d8b): device query that is not a stock UE 5.4 API (Meta fork / OculusXR modular feature):
	//   TArray<Feature*> Devices = IModularFeatures::Get().GetModularFeatureImplementations<Feature>(<FName global 0x1498968E0>);
	//   for the first non-null Device:
	//     Device->vt[+0x28](bLeftHand, Position, Orientation, LinearVelocity, AngularVelocity, SampleTime);   // unpredicted pose + velocities + time
	//     Position -= PreviousHeadLocation;
	//     TrackingStatus = Device->vt[+0x30](0, FName(bLeftHand ? TEXT("Left") : TEXT("Right")));          // = GetControllerTrackingStatus (fork layout has one extra slot)
	//     break;

	// Angular velocity from controller space into world space (attach-parent rotation * controller orientation).
	const FQuat WorldOrientation = AttachParentActor->GetActorTransform().GetRotation() * Orientation.Quaternion();
	AngularVelocity = WorldOrientation.RotateVector(AngularVelocity);

	int32& LostTrackingFrames = bLeftHand ? LeftHandLostTrackingFrames : RightHandLostTrackingFrames;
	if (TrackingStatus == ETrackingStatus::Tracked)
	{
		// Remember the hand-local velocity and the angular speed so they can be extrapolated while tracking is lost.
		if (bLeftHand)
		{
			LeftHandLocalLinearVelocity = leftMotionController->GetRelativeTransform().InverseTransformVector(LinearVelocity);
			LeftHandLostTrackingFrames = 0;
			LeftHandAngularSpeed = AngularVelocity.Size();
		}
		else
		{
			RightHandLocalLinearVelocity = rightMotionController->GetRelativeTransform().InverseTransformVector(LinearVelocity);
			RightHandLostTrackingFrames = 0;
			RightHandAngularSpeed = AngularVelocity.Size();
		}
	}
	else
	{
		if (LostTrackingFrames >= activeGrabConfig->maxLostTrackingEstimatedPoints)
		{
			return;
		}
		float SavedAngularSpeed;
		if (bLeftHand)
		{
			LinearVelocity = leftMotionController->GetRelativeTransform().TransformVector(LeftHandLocalLinearVelocity);
			++LeftHandLostTrackingFrames;
			SavedAngularSpeed = LeftHandAngularSpeed;
		}
		else
		{
			LinearVelocity = rightMotionController->GetRelativeTransform().TransformVector(RightHandLocalLinearVelocity);
			++RightHandLostTrackingFrames;
			SavedAngularSpeed = RightHandAngularSpeed;
		}
		const float SpeedScale = AngularVelocity.Size() * (1.0 / SavedAngularSpeed);
		LinearVelocity *= SpeedScale;
	}

	FVRUnpredictedHistoryPoint& Point = History[UnpredictedHistoryIndex];
	Point.LinearVelocity = LinearVelocity;
	Point.Location = Position;
	Point.Rotation = Orientation;
	Point.AngularVelocity = AngularVelocity;
	Point.Timestamp = SampleTime;
	Point.bEstimated = LostTrackingFrames > 0;
}

// 0x14550F6C0
// 0x14549f590 (A2 module, ~0x90d bytes, no direct callers besides this tail position): writes a hard-coded ImGui style preset into
// ImGui::GetStyle() (0x1444d8b30 = GImGui + 0x39F8): e.g. +0x8 = 10.0f, +0xC = 13.0f, +0x10 = 0.0f, Colors[] from ~+0xFC (0.08,0.08,0.09,1 ...).
// The name is a placeholder (alphabetical position suggests Apply*Style).
static void ApplySpectatorImGuiStyle()
{
	// TODO(ida 0x14549f590): the project has no ImGui headers/module yet (the ImGui library at 0x1444xxxxx has no project module).
	// Reconstruct the full preset once an ImGui module dependency exists (add it via C:\RE\A2\extra_module_deps.json).
}

void AVRPlayerController::EnableSpectatorMode()
{
	if (AVRPawn* VRPawn = Cast<AVRPawn>(GetPawn()))
	{
		if (USandboxEngine* SandboxEngine = GetWorld()->GetSubsystem<USandboxEngine>())
		{
			SandboxEngine->bLocalSpectatorMode = true; // +0x305
		}
		VRPawn->Server_AttemptTakeOwnershipOfSpectatorManager(this); // UHT caller 0x14534c220
		if (USpectatorManager* SpectatorManager = GetWorld()->GetSubsystem<USpectatorManager>())
		{
			SpectatorManager->SetSpectatorPostProcessOverrides(true); // 0x1454c7cf0
		}
		ApplySpectatorImGuiStyle(); // 0x14549f590
	}
}

// binary vtable slot 455 (0x145512290): APlayerController::SetupInputComponent
void AVRPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	const bool bIsVRPreview = GEngine->IsStereoscopic3D(nullptr);
	const bool bAllowMKBControls = !bIsVRPreview;
	UE_LOG(LogTemp, Display, TEXT("Running SetupInputComponent, isVRPreview: %i, allow MKB controls: %i"), bIsVRPreview, bAllowMKBControls);
	if (bAllowMKBControls)
	{
		SetShowMouseCursor(false);
		SetInputMode(FInputModeGameOnly().SetConsumeCaptureMouseDown(false));
		UGameplayStatics::SetViewportMouseCaptureMode(GetWorld(), EMouseCaptureMode::CapturePermanently_IncludingInitialMouseDown);
	}
	else
	{
		SetShowMouseCursor(true);
	}

	UEnhancedInputLocalPlayerSubsystem* InputSubsystem = nullptr;
	if (ULocalPlayer* LocalPlayer = GetLocalPlayer())
	{
		InputSubsystem = LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>();
	}
	InputSubsystem->ClearAllMappings();
	InputSubsystem->AddMappingContext(InputMappingWindowsNoVR, 0);

	UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(InputComponent);

	EnhancedInput->BindAction(inputToggleImgui, ETriggerEvent::Triggered, GetWorld()->GetSubsystem<UImGuiManager>(), &UImGuiManager::ToggleImGui); // 0x1445be300 / 0x1445c3e50
	EnhancedInput->BindAction(InputEnableSpectator, ETriggerEvent::Triggered, this, &AVRPlayerController::EnableSpectatorMode);
	EnhancedInput->BindAction(inputSaveInstantReplay, ETriggerEvent::Triggered, GetWorld()->GetSubsystem<UInstantReplaySubsystem>(), &UInstantReplaySubsystem::SaveInstantReplay); // 0x145482a40

	EnhancedInput->BindAction(inputLeftThumbsUp, ETriggerEvent::Started, this, &AVRPlayerController::OnLeftThumbsUpStarted);
	EnhancedInput->BindAction(inputLeftThumbsUp, ETriggerEvent::Completed, this, &AVRPlayerController::OnLeftThumbsUpCompleted);
	EnhancedInput->BindAction(inputRightThumbsUp, ETriggerEvent::Started, this, &AVRPlayerController::OnRightThumbsUpStarted);
	EnhancedInput->BindAction(inputRightThumbsUp, ETriggerEvent::Completed, this, &AVRPlayerController::OnRightThumbsUpCompleted);
	EnhancedInput->BindAction(inputLeftPoint, ETriggerEvent::Started, this, &AVRPlayerController::OnLeftPointStarted);
	EnhancedInput->BindAction(inputLeftPoint, ETriggerEvent::Completed, this, &AVRPlayerController::OnLeftPointCompleted);
	EnhancedInput->BindAction(inputRightPoint, ETriggerEvent::Started, this, &AVRPlayerController::OnRightPointStarted);
	EnhancedInput->BindAction(inputRightPoint, ETriggerEvent::Completed, this, &AVRPlayerController::OnRightPointCompleted);

	EnhancedInput->BindAction(inputATouch, ETriggerEvent::Started, this, &AVRPlayerController::OnATouchStarted);
	EnhancedInput->BindAction(inputBTouch, ETriggerEvent::Started, this, &AVRPlayerController::OnBTouchStarted);
	EnhancedInput->BindAction(inputXTouch, ETriggerEvent::Started, this, &AVRPlayerController::OnXTouchStarted);
	EnhancedInput->BindAction(inputYTouch, ETriggerEvent::Started, this, &AVRPlayerController::OnYTouchStarted);
	EnhancedInput->BindAction(inputATouch, ETriggerEvent::Completed, this, &AVRPlayerController::OnATouchCompleted);
	EnhancedInput->BindAction(inputBTouch, ETriggerEvent::Completed, this, &AVRPlayerController::OnBTouchCompleted);
	EnhancedInput->BindAction(inputXTouch, ETriggerEvent::Completed, this, &AVRPlayerController::OnXTouchCompleted);
	EnhancedInput->BindAction(inputYTouch, ETriggerEvent::Completed, this, &AVRPlayerController::OnYTouchCompleted);

	EnhancedInput->BindAction(inputLeftThruster, ETriggerEvent::Started, this, &AVRPlayerController::OnLeftThrusterStarted);
	EnhancedInput->BindAction(inputRightThruster, ETriggerEvent::Started, this, &AVRPlayerController::OnRightThrusterStarted);
	EnhancedInput->BindAction(inputLeftThruster, ETriggerEvent::Completed, this, &AVRPlayerController::OnLeftThrusterCompleted);
	EnhancedInput->BindAction(inputRightThruster, ETriggerEvent::Completed, this, &AVRPlayerController::OnRightThrusterCompleted);
	EnhancedInput->BindAction(inputBigBooster, ETriggerEvent::Started, this, &AVRPlayerController::OnBigBoosterStarted);
	EnhancedInput->BindAction(inputBigBooster, ETriggerEvent::Completed, this, &AVRPlayerController::OnBigBoosterCompleted);
	EnhancedInput->BindAction(inputBrake, ETriggerEvent::Started, this, &AVRPlayerController::OnBrakeStarted);
	EnhancedInput->BindAction(inputBrake, ETriggerEvent::Completed, this, &AVRPlayerController::OnBrakeCompleted);

	EnhancedInput->BindAction(inputLeftTrig, ETriggerEvent::Triggered, this, &AVRPlayerController::OnLeftTriggerTriggered);
	EnhancedInput->BindAction(inputLeftTrig, ETriggerEvent::Completed, this, &AVRPlayerController::OnLeftTriggerCompleted);
	EnhancedInput->BindAction(inputRightTrig, ETriggerEvent::Triggered, this, &AVRPlayerController::OnRightTriggerTriggered);
	EnhancedInput->BindAction(inputRightTrig, ETriggerEvent::Completed, this, &AVRPlayerController::OnRightTriggerCompleted);
	EnhancedInput->BindAction(inputLeftGrip, ETriggerEvent::Triggered, this, &AVRPlayerController::OnLeftGripTriggered);
	EnhancedInput->BindAction(inputLeftGrip, ETriggerEvent::Completed, this, &AVRPlayerController::OnLeftGripCompleted);
	EnhancedInput->BindAction(inputRightGrip, ETriggerEvent::Triggered, this, &AVRPlayerController::OnRightGripTriggered);
	EnhancedInput->BindAction(inputRightGrip, ETriggerEvent::Completed, this, &AVRPlayerController::OnRightGripCompleted);
	EnhancedInput->BindAction(inputTurn, ETriggerEvent::Triggered, this, &AVRPlayerController::OnTurnTriggered);
	EnhancedInput->BindAction(inputTurn, ETriggerEvent::Completed, this, &AVRPlayerController::OnTurnCompleted);
	EnhancedInput->BindAction(inputTurnLeftHand, ETriggerEvent::Triggered, this, &AVRPlayerController::OnTurnLeftHandTriggered);
	EnhancedInput->BindAction(inputTurnLeftHand, ETriggerEvent::Completed, this, &AVRPlayerController::OnTurnLeftHandCompleted);

	if (onlineCommunicationsComponent)
	{
		EnhancedInput->BindAction(inputPTT, ETriggerEvent::Triggered, onlineCommunicationsComponent.Get(), &UA2OnlineCommunicationsComponent::StartPushToTalk); // 0x1454438a0
		EnhancedInput->BindAction(inputPTT, ETriggerEvent::Completed, onlineCommunicationsComponent.Get(), &UA2OnlineCommunicationsComponent::StopPushToTalk); // 0x1454221b0
	}
	// NOTE: inputToggleDebugCam, inputSpawnTestBall, inputToggleLevelEditor, inputLeftStun, inputRightStun and debug are not bound in shipping.
}

// ---- EnhancedInput handlers (hand bitfields in ControllerState: left +0xC0, right +0xD0, shared +0xE0) ----

void AVRPlayerController::OnLeftThumbsUpStarted(const FInputActionValue& Value) { ControllerState.bLeftThumbsUp = true; }     // 0x1455117A0
void AVRPlayerController::OnLeftThumbsUpCompleted(const FInputActionValue& Value) { ControllerState.bLeftThumbsUp = false; }  // 0x145511990
void AVRPlayerController::OnRightThumbsUpStarted(const FInputActionValue& Value) { ControllerState.bRightThumbsUp = true; }    // 0x145511CE0
void AVRPlayerController::OnRightThumbsUpCompleted(const FInputActionValue& Value) { ControllerState.bRightThumbsUp = false; } // 0x145511ED0
void AVRPlayerController::OnLeftPointStarted(const FInputActionValue& Value) { ControllerState.bLeftPoint = true; }           // 0x145511790
void AVRPlayerController::OnLeftPointCompleted(const FInputActionValue& Value) { ControllerState.bLeftPoint = false; }        // 0x145511980
void AVRPlayerController::OnRightPointStarted(const FInputActionValue& Value) { ControllerState.bRightPoint = true; }         // 0x145511CD0
void AVRPlayerController::OnRightPointCompleted(const FInputActionValue& Value) { ControllerState.bRightPoint = false; }      // 0x145511EC0
void AVRPlayerController::OnATouchStarted(const FInputActionValue& Value) { ControllerState.bRightATouch = true; }            // 0x14550E770
void AVRPlayerController::OnATouchCompleted(const FInputActionValue& Value) { ControllerState.bRightATouch = false; }         // 0x14550E780
void AVRPlayerController::OnBTouchStarted(const FInputActionValue& Value) { ControllerState.bRightBTouch = true; }            // 0x14550E830
void AVRPlayerController::OnBTouchCompleted(const FInputActionValue& Value) { ControllerState.bRightBTouch = false; }         // 0x14550E840
void AVRPlayerController::OnXTouchStarted(const FInputActionValue& Value) { ControllerState.bLeftXTouch = true; }             // 0x145515130
void AVRPlayerController::OnXTouchCompleted(const FInputActionValue& Value) { ControllerState.bLeftXTouch = false; }          // 0x145515140
void AVRPlayerController::OnYTouchStarted(const FInputActionValue& Value) { ControllerState.bLeftYTouch = true; }             // 0x145515150
void AVRPlayerController::OnYTouchCompleted(const FInputActionValue& Value) { ControllerState.bLeftYTouch = false; }          // 0x145515160

// 0x145511810
void AVRPlayerController::OnLeftThrusterStarted(const FInputActionValue& Value)
{
	ControllerState.bLeftThruster = true;
	ControllerState.LeftThrusterValue = 1.0f;
	if (!bThrustersOn)
	{
		bThrustersOn = true;
		OnThrustersStateChanged.Broadcast(Cast<AVRPawn>(GetPawn()), true);
	}
}

// 0x145511890
void AVRPlayerController::OnLeftThrusterCompleted(const FInputActionValue& Value)
{
	ControllerState.bLeftThruster = false;
	ControllerState.LeftThrusterValue = 0.f;
	if (bThrustersOn && ControllerState.RightThrusterValue == 0.f)
	{
		bThrustersOn = false;
		OnThrustersStateChanged.Broadcast(Cast<AVRPawn>(GetPawn()), false);
	}
}

// 0x145511D50
void AVRPlayerController::OnRightThrusterStarted(const FInputActionValue& Value)
{
	ControllerState.bRightThruster = true;
	ControllerState.RightThrusterValue = 1.0f;
	if (!bThrustersOn)
	{
		bThrustersOn = true;
		OnThrustersStateChanged.Broadcast(Cast<AVRPawn>(GetPawn()), true);
	}
}

// 0x145511DD0
void AVRPlayerController::OnRightThrusterCompleted(const FInputActionValue& Value)
{
	ControllerState.bRightThruster = false;
	ControllerState.RightThrusterValue = 0.f;
	if (bThrustersOn && ControllerState.LeftThrusterValue == 0.f)
	{
		bThrustersOn = false;
		OnThrustersStateChanged.Broadcast(Cast<AVRPawn>(GetPawn()), false);
	}
}

// 0x14550F0F0 / 0x14550F100
void AVRPlayerController::OnBigBoosterStarted(const FInputActionValue& Value)
{
	ControllerState.bBigBooster = true;
	ControllerState.bRightBigBooster = true;
}

void AVRPlayerController::OnBigBoosterCompleted(const FInputActionValue& Value)
{
	ControllerState.bBigBooster = false;
	ControllerState.bRightBigBooster = false;
}

// 0x14550F110 / 0x14550F120
void AVRPlayerController::OnBrakeStarted(const FInputActionValue& Value)
{
	ControllerState.bBrake = true;
	ControllerState.bLeftBrake = true;
}

void AVRPlayerController::OnBrakeCompleted(const FInputActionValue& Value)
{
	ControllerState.bBrake = false;
	ControllerState.bLeftBrake = false;
}

// 0x145511920 / 0x145511960
void AVRPlayerController::OnLeftTriggerTriggered(const FInputActionValue& Value)
{
	ControllerState.bLeftTrigger = Value.Get<float>() > 0.5f;
	ControllerState.LeftTriggerValue = Value.Get<float>();
}

void AVRPlayerController::OnLeftTriggerCompleted(const FInputActionValue& Value)
{
	ControllerState.bLeftTrigger = false;
	ControllerState.LeftTriggerValue = 0.f;
}

// 0x145511E60 / 0x145511EA0
void AVRPlayerController::OnRightTriggerTriggered(const FInputActionValue& Value)
{
	ControllerState.bRightTrigger = Value.Get<float>() > 0.5f;
	ControllerState.RightTriggerValue = Value.Get<float>();
}

void AVRPlayerController::OnRightTriggerCompleted(const FInputActionValue& Value)
{
	ControllerState.bRightTrigger = false;
	ControllerState.RightTriggerValue = 0.f;
}

// 0x1455117B0 / 0x1455117F0
void AVRPlayerController::OnLeftGripTriggered(const FInputActionValue& Value)
{
	ControllerState.bLeftGrip = Value.Get<float>() > 0.5f;
	ControllerState.LeftGripValue = Value.Get<float>();
}

void AVRPlayerController::OnLeftGripCompleted(const FInputActionValue& Value)
{
	ControllerState.bLeftGrip = false;
	ControllerState.LeftGripValue = 0.f;
}

// 0x145511CF0 / 0x145511D30
void AVRPlayerController::OnRightGripTriggered(const FInputActionValue& Value)
{
	ControllerState.bRightGrip = Value.Get<float>() > 0.5f;
	ControllerState.RightGripValue = Value.Get<float>();
}

void AVRPlayerController::OnRightGripCompleted(const FInputActionValue& Value)
{
	ControllerState.bRightGrip = false;
	ControllerState.RightGripValue = 0.f;
}

// 0x145514AB0 / 0x145514B20
void AVRPlayerController::OnTurnTriggered(const FInputActionValue& Value)
{
	ControllerState.TurnAxis = FVector2f(Value.Get<FVector2D>());
}

void AVRPlayerController::OnTurnCompleted(const FInputActionValue& Value)
{
	ControllerState.TurnAxis = FVector2f::ZeroVector;
}

// 0x145514AE0 / 0x145514B10
void AVRPlayerController::OnTurnLeftHandTriggered(const FInputActionValue& Value)
{
	ControllerState.TurnLeftHandAxis = FVector2f(Value.Get<FVector2D>());
}

void AVRPlayerController::OnTurnLeftHandCompleted(const FInputActionValue& Value)
{
	ControllerState.TurnLeftHandAxis = FVector2f::ZeroVector;
}
