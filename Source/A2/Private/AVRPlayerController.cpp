// @reconstructed
// NOTE: addr-audit 2026-12-05: Hex-Rays data refs re-resolved against the exe (+0x10 selector-base fix applied).
// NOTE: AVRPlayerController. Original source file: A2\Source\A2\Private\VR\VRPlayerController.cpp (from UE_LOG records). Log category = LogTemp.
// NOTE: Done: all 11 UFUNCTIONs (RPC _Implementation bodies = new game virtuals at slots 492..499), ctor, GetLifetimeReplicatedProps, BeginPlay (partial), EndPlay, CalcCamera, OnPossess,
// NOTE:   EOS/mothership login handlers (mothership one partial), FocusGameWindow, Tick (0x145514370), SetupInputComponent (binary slot 455, 0x145512290) with 36 input handlers,
// NOTE:   EnableSpectatorMode (0x14550F6C0, partial), SelectGrabConfigForDevice (0x1455115F0), FVRControllerState layout (A2Types.h, 0x110), unpredicted-history element (0x70), listener array (+0xC20),
// NOTE:   UpdateUnpredictedHistory (0x145513730; except the device query), LoginWithKeyResponseHandler (0x1455119a0, partial), pawn hand-off (AVRPawn 0x1454dbb40, AVRGorillaPawn 0x1454dba80),
// NOTE:   all external bindings (UImGuiManager::ToggleImGui, UInstantReplaySubsystem::SaveInstantReplay, UA2OnlineCommunicationsComponent::Start/StopPushToTalk; bodies owned by those classes).
// NOTE: mc #51 (17:xx): GetThrowVelocity 0x145510660 + GetHandAcceleration 0x145510350 (used by AVRPawn IsHandPaddling/IsHandCarving/IsHandMovingAlongSurface),
// NOTE:   ThrowDampenTime (+0x880), ctor fixes (camera subobject is "vrCameraHMD"; last call is SetUsingAbsoluteRotation(false)), dev-combo listener
// NOTE:   (OnDebugMovementToggled 0x14534BE90 + bSkipSmoothQuatTurn, GetRenderer call, UA2GameViewportClient cast), spectator ImGui style 0x14549f590.
// NOTE: Also done (01:20-02:25): station-dashboard login/roles flow (LoginWithKey, GetUserRoles, GetUserRolesResponseHandler 0x145510c40),
// NOTE:   HandleMothershipLoginFlowComplete (stock OSS identity API), the dev button-combo listener FVRDevComboListener (0x145510d80),
// NOTE:   EnableSpectatorMode (USandboxEngine::bLocalSpectatorMode), ctor engine calls (SetViewTarget, SetGenerateOverlapEvents, SetVisibility, SetVisibleFlag).
// NOTE: Left: the fork-only motion-controller query inside UpdateUnpredictedHistory (modular feature named by FName global 0x1498968E0; not stock UE 5.4),
// NOTE:   mothershipToken copy from the Mothership net-id type (plugin absent), OculusXR device type/name (0x144f050d0/0x144eeefe0; plugin absent),
// NOTE:   listener callee 0x1454a6a70 (UA2GameViewportClient; since inlined), and cross-owner members (0x145514b30/0x14550f820 done 2026-12-07):
// NOTE:   UA2PlayerEntity::SetRoleColor 0x14543fde0, UA2ProgressionBinderSystem 0x14545e8b0, AVRPawn 0x1454e2000, UA2AuthSubsystem 0x14541aa30.
// NOTE: Finding: push model is active for AVRPawn::VivoxParticipantID (0x141e33770 = MarkPropertyDirty(obj, NetPushId, RepIndex 0x17)).
// NOTE: Finding: input handlers use FEnhancedInputActionHandlerValueSignature (BindAction template 0x14535C510/0x14550DDF0, non-inlined copy 0x14550DD40);
// NOTE:   void() handlers use 0x14535C580/0x145491050. Trigger/grip "pressed" threshold is 0.5f. vtable slot 455 = APlayerController::SetupInputComponent.
#include "AVRPlayerController.h"
#include "AVRPawn.h"
#include "UA2PlayerEntity.h"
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
#include "UA2GameViewportClient.h"
#include "imgui.h" // ImGuiLibrary (public dependency of A2ImGui): ApplySpectatorImGuiStyle
#include "Camera/CameraComponent.h"
#include "Camera/PlayerCameraManager.h"
#include "Components/SceneComponent.h"
#include "MotionControllerComponent.h"
#include "IMotionController.h"
#include "Features/IModularFeatures.h"
#include "GameFramework/WorldSettings.h"
#include "Engine/CollisionProfile.h"
#include "Engine/Engine.h"
#include "Engine/GameInstance.h"
#include "Engine/GameViewportClient.h"
#include "Engine/LocalPlayer.h"
#include "TimerManager.h"
#include "APlayerRenderer.h"
#include "UA2GameInstance.h"
#include "UA2AnimationSubsystem.h"
#include "UA2AnimationSubsystemDataAsset.h"
#include "Animation/Skeleton.h"
#include "Engine/SkinnedAsset.h"
#include "Engine/SkeletalMeshSocket.h"
#include "Engine/DataTable.h"
#include "EnhancedInputSubsystems.h"
#include "EnhancedInputComponent.h"
#include "IXRTrackingSystem.h"
#include "IHeadMountedDisplay.h"
#include "Kismet/GameplayStatics.h"
#include "Framework/Application/SlateApplication.h"
#include "Widgets/SWindow.h"
#include "Net/UnrealNetwork.h"
#include "OculusXRFunctionLibrary.h"
#if PLATFORM_WINDOWS
#include "Windows/WindowsHWrapper.h"
#endif

bool AVRPlayerController::bDevInputsEnabled = false;

static_assert(sizeof(FVRControllerState) == 0x110, "FVRControllerState must match the shipping size");
static_assert(sizeof(FVRUnpredictedHistoryPoint) == 0x70, "unpredicted-history element must match the shipping size");
static_assert(offsetof(FVRControllerState, LeftHandLocation) == 0x60 && offsetof(FVRControllerState, RightHandRotation) == 0xA8, "FVRControllerState layout");
static_assert(offsetof(FVRControllerState, LeftThrusterValue) == 0xC4 && offsetof(FVRControllerState, RightGripValue) == 0xDC, "FVRControllerState layout");
static_assert(offsetof(FVRControllerState, TurnAxis) == 0xE4 && offsetof(FVRControllerState, TurnLeftHandAxis) == 0xEC, "FVRControllerState layout");
// ThrowDampenTime is shipping +0x880, vrRoot +0x888 (relative check: the base end differs between engine builds).
static_assert(STRUCT_OFFSET(AVRPlayerController, vrRoot) - STRUCT_OFFSET(AVRPlayerController, ThrowDampenTime) == 0x8, "AVRPlayerController::ThrowDampenTime must sit 8 bytes before vrRoot (+0x880)");

// 0x14550e030. Starts with FObjectInitializer::Get() -> default constructor.
AVRPlayerController::AVRPlayerController()
{
	maxUnpredictedHistoryPoints = 15;
	bEnableTouchEvents = false; // +0x54C &= ~4
	// The rest of the ctor prologue is member initialisation, all expressed by default member initialisers: IImGuiDebuggable base
	// (+0x860 vtable, +0x868 registration, +0x870 self pointer, +0x878 null), ThrowDampenTime 0.02f (+0x880), ZeroVector at +0x9C8/+0xA58/+0xA70,
	// null TArrays/FStrings, UnpredictedHistoryIndex 0, bVRBegunPlay false, CachedDeviceType 200 (+0xAD8), ControllerState zeroed, bThrustersOn false.
	RootComponent->bUseAttachParentBound = true; // RootComponent+0x191 |= 0x20

	vrRoot = CreateDefaultSubobject<USceneComponent>(TEXT("vrDeviceRoot"));
	vrRoot->bUseAttachParentBound = true;
	vrOffset = CreateDefaultSubobject<USceneComponent>(TEXT("vrOffset"));
	vrOffset->bUseAttachParentBound = true;
	vrCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("vrCameraHMD")); // FName literal 0x1485783C0 "vrCameraHMD" (lea at 0x14550e2c0)
	vrCamera->bLockToHmd = true; // +0x251 |= 8
	vrCamera->SetActive(true, false); // vtable +0x2D0 (UActorComponent::SetActive)
	vrCamera->bUseAttachParentBound = true;
	// +0x42 &= ~4 is PrimaryComponentTick.bStartWithTickEnabled (FTickFunction bitfield; bit 0x02 there is bCanEverTick), not bAutoActivate
	// (+0x92 bit 0x04). The controller ticks vrCamera and the motion controllers itself (Tick). A deactivated UMotionControllerComponent never
	// polls tracking (its TickComponent is gated on IsActive()), which froze both hands.
	vrCamera->PrimaryComponentTick.bStartWithTickEnabled = false;
	// 0x14550e239: byte +0x360 = 0 (esi zeroed at 0x14550e052) = bAutoManageActiveCameraTarget. Without it APlayerController::OnPossess
	// (0x143d2b180) makes the pawn the view target, CalcCamera's vrCamera is never asked for a view, the HMD pose never reaches vrCamera,
	// and HeadDelta / the controller state stay frozen.
	bAutoManageActiveCameraTarget = false;
	SetViewTarget(this); // 0x143d381f0 APlayerController::SetViewTarget(this, FViewTargetTransitionParams{0.f, VTBlend_Cubic, 2.f, false}); no-op here (PlayerCameraManager +0x350 is null in the ctor)

	rightMotionController = CreateDefaultSubobject<UMotionControllerComponent>(TEXT("RightMotionController"));
	rightMotionController->SetTrackingMotionSource(FName(TEXT("Right"))); // 0x142b038f0
	rightMotionController->SetGenerateOverlapEvents(false); // 0x1437a72b0
	rightMotionController->BodyInstance.SetInstanceNotifyRBCollision(false); // 0x143cac7e0 (bNotifyRigidBodyCollision, +0x5B bit 3)
	rightMotionController->SetCollisionProfileName(UCollisionProfile::NoCollision_ProfileName, true); // vtable +0x738; profile global qword_149A00640 (assumed NoCollision)
	rightMotionController->bUseAttachParentBound = true;
	rightMotionController->PrimaryComponentTick.bStartWithTickEnabled = false; // +0x42 &= ~4
	rightMotionController->SetVisibility(false); // 0x1437f2740 (bool, EVisibilityPropagation::DirtyOnly)

	leftMotionController = CreateDefaultSubobject<UMotionControllerComponent>(TEXT("LeftMotionController"));
	leftMotionController->SetTrackingMotionSource(FName(TEXT("Left")));
	leftMotionController->SetGenerateOverlapEvents(false); // 0x1437a72b0
	leftMotionController->BodyInstance.SetInstanceNotifyRBCollision(false); // 0x143cac7e0
	leftMotionController->SetCollisionProfileName(UCollisionProfile::NoCollision_ProfileName, true);
	leftMotionController->bUseAttachParentBound = true;
	leftMotionController->PrimaryComponentTick.bStartWithTickEnabled = false; // +0x42 &= ~4
	leftMotionController->SetVisibility(false); // 0x1437f2740

	vrRoot->SetupAttachment(RootComponent); // 0x1437f3690 (child, parent, NAME_None)
	vrOffset->SetupAttachment(vrRoot);
	vrCamera->SetupAttachment(vrOffset);
	rightMotionController->SetupAttachment(vrOffset);
	leftMotionController->SetupAttachment(vrOffset);

	onlineCommunicationsComponent = CreateDefaultSubobject<UA2OnlineCommunicationsComponent>(TEXT("CommunicationsComponent"));
	serverSwitcherComponent = CreateDefaultSubobject<UServerSwitcherComponent>(TEXT("ServerSwitcherComponent"));
	RootComponent->SetUsingAbsoluteRotation(false); // 0x1437f2440: +0x190 bit 3 = bAbsoluteRotation (stock bitfield order: bComponentToWorldUpdated,
	                                                // bSkipUpdateOverlaps, bAbsoluteLocation, bAbsoluteRotation, ...) + push-model dirty (rep index 9)
}

// vtable slot 62, shipping 0x1455102c0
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

// ---- Manual hand adjustment (VRPlayerControllerDevInput.inl). Shared lookup of 0x145514b30 / 0x14550f820: the pawn's player skeleton
// (renderer CurrentSkinnedMesh +0x968, vtable +0x410 = USkinnedAsset::GetSkeleton) and its animation data asset: the cosmetic mesh row
// (UA2GameInstance +0x1E0 CosmeticMeshMetadataTable, FindRow 0x145406e40 by CosmeticData.MeshNameMetadata (+0x1E08), context "", no
// warning) -> AnimAssetName (+0x98) -> UA2AnimationSubsystem manager DataAssetRecords (0x145370010 / 0x145370050) -> DataAsset.
// Shipping dereferences every step unchecked; the guards below only return early where shipping would crash.
static bool FindManualHandAdjustmentTargets(AVRPlayerController* PlayerController, USkeleton*& OutSkeleton, UA2AnimationSubsystemDataAsset*& OutDataAsset)
{
	AVRPawn* VRPawn = Cast<AVRPawn>(PlayerController->GetPawn()); // +0x2D8
	UWorld* World = VRPawn != nullptr ? VRPawn->GetWorld() : nullptr;
	APlayerRenderer* Renderer = VRPawn != nullptr ? VRPawn->GetRenderer() : nullptr;
	if (World == nullptr || Renderer == nullptr || Renderer->CurrentSkinnedMesh == nullptr)
	{
		return false;
	}
	OutSkeleton = Renderer->CurrentSkinnedMesh->GetSkeleton();
	UA2AnimationSubsystem* AnimationSubsystem = World->GetSubsystem<UA2AnimationSubsystem>(); // 0x1453cfff0
	UA2GameInstance* GameInstance = Cast<UA2GameInstance>(World->GetGameInstance());          // 0x1453ea390
	UDataTable* Table = GameInstance != nullptr ? GameInstance->CosmeticMeshMetadataTable.Get() : nullptr;
	const FA2CosmeticMeshMetadata* Row = Table != nullptr ? Table->FindRow<FA2CosmeticMeshMetadata>(VRPawn->CosmeticData.MeshNameMetadata, TEXT(""), false) : nullptr;
	if (OutSkeleton == nullptr || AnimationSubsystem == nullptr || AnimationSubsystem->AnimationManager == nullptr || Row == nullptr)
	{
		return false;
	}
	FA2AnimationSubsystemImpl* Manager = AnimationSubsystem->AnimationManager;
	const int32 Index = Manager->FindDataAssetIndex(nullptr, Row->AnimAssetName);
	OutDataAsset = Index >= 0 ? Manager->DataAssetRecords[Index].DataAsset : nullptr;
	return OutDataAsset != nullptr;
}

// 0x145514b30 FVRDevComboListener::UpdateManualHandAdjustment (this = listener +9; bMirror = listener +0xA). While a hand's grip is
// held its turn axes rotate that hand socket of the player skeleton, otherwise they move it.
static void UpdateManualHandAdjustment(bool& bMirror, AVRPlayerController* PlayerController, const FVRControllerState& State, float DeltaTime)
{
	USkeleton* Skeleton = nullptr;
	UA2AnimationSubsystemDataAsset* DataAsset = nullptr;
	if (!FindManualHandAdjustmentTargets(PlayerController, Skeleton, DataAsset))
	{
		return;
	}
	// Function-local static latches 0x149C5D358 / 0x149C5D370 (thread-safe statics): left trigger only / right trigger only (low 4 bits of
	// the hand button bytes +0xC0 / +0xD0) toggle the mirror flag once per press. A left toggle skips the right check that frame.
	static uint8 LeftLatchButtons = 0;
	static bool bLeftLatched = false;
	static uint8 RightLatchButtons = 0;
	static bool bRightLatched = false;
	LeftLatchButtons = (LeftLatchButtons & 0x7D) | 0x02;
	RightLatchButtons = (RightLatchButtons & 0x7D) | 0x02;
	const uint8 LeftButtons = reinterpret_cast<const uint8*>(&State)[0xC0];
	const uint8 RightButtons = reinterpret_cast<const uint8*>(&State)[0xD0];
	bool bToggledLeft = false;
	if (((LeftLatchButtons ^ LeftButtons) & 0xF) != 0)
	{
		bLeftLatched = false;
	}
	else if (!bLeftLatched)
	{
		bLeftLatched = true;
		bMirror = !bMirror;
		bToggledLeft = true;
	}
	if (!bToggledLeft)
	{
		if (((RightLatchButtons ^ RightButtons) & 0xF) != 0)
		{
			bRightLatched = false;
		}
		else if (!bRightLatched)
		{
			bRightLatched = true;
			bMirror = !bMirror;
		}
	}

	for (int32 Hand = 0; Hand < 2; ++Hand)
	{
		const bool bGrip = ((Hand != 0 ? RightButtons : LeftButtons) & 1) != 0;
		USkeletalMeshSocket* Socket = Skeleton->FindSocket(Hand != 0 ? DataAsset->RightHandSocket : DataAsset->LeftHandSocket); // +0x108 / +0x100, 0x1436268d0
		if (Socket == nullptr)
		{
			continue; // shipping writes through the result unchecked
		}
		// (shipping also looks the socket's BoneName up in the reference skeleton's name map; the index is unused)
		float AxisX = Hand != 0 ? State.TurnAxis.X : State.TurnLeftHandAxis.X; // +0xE4 / +0xEC
		const float AxisY = Hand != 0 ? State.TurnAxis.Y : State.TurnLeftHandAxis.Y;
		if (bGrip)
		{
			const double Scale = (double)(DeltaTime * 10.0f);
			const FRotator Delta(bMirror ? 0.0 : AxisX * Scale, AxisY * Scale, bMirror ? AxisX * Scale : 0.0); // (Pitch, Yaw, Roll)
			// FRotator::Quaternion 0x1430f9650 on both, inline quaternion product (socket * delta), FQuat::Rotator 0x1430d95c0
			Socket->RelativeRotation = (Socket->RelativeRotation.Quaternion() * Delta.Quaternion()).Rotator(); // +0x50
		}
		else
		{
			double Up = 0.0;
			if (bMirror)
			{
				if (Hand == 0)
				{
					AxisX = -AxisX;
				}
			}
			else
			{
				Up = AxisX;
				AxisX = 0.0f;
			}
			const FVector Move(-(double)AxisY * DeltaTime, (double)AxisX * DeltaTime, Up * DeltaTime);
			Socket->RelativeRotation.RotateVector(Move); // 0x1430... (result unused in shipping: the unrotated delta is added)
			Socket->RelativeLocation += Move; // +0x38
		}
	}
}

// 0x14550f820 FVRDevComboListener::ExitManualHandAdjustment: clears the debug flag (done by the caller) and logs both hand sockets.
static void LogManualHandAdjustment(AVRPlayerController* PlayerController)
{
	USkeleton* Skeleton = nullptr;
	UA2AnimationSubsystemDataAsset* DataAsset = nullptr;
	if (!FindManualHandAdjustmentTargets(PlayerController, Skeleton, DataAsset))
	{
		return;
	}
	UE_LOG(LogTemp, Log, TEXT("-----------------------------Manual Hand Adjustment-----------------------------"));
	for (int32 Hand = 0; Hand < 2; ++Hand)
	{
		const USkeletalMeshSocket* Socket = Skeleton->FindSocket(Hand != 0 ? DataAsset->RightHandSocket : DataAsset->LeftHandSocket);
		UE_LOG(LogTemp, Log, TEXT("%s"), Hand != 0 ? TEXT("Right Hand:") : TEXT("Left Hand:"));
		if (Socket != nullptr)
		{
			UE_LOG(LogTemp, Log, TEXT("    Position: %f %f %f"), Socket->RelativeLocation.X, Socket->RelativeLocation.Y, Socket->RelativeLocation.Z);
			UE_LOG(LogTemp, Log, TEXT("    Rotation: %f %f %f"), Socket->RelativeRotation.Roll, Socket->RelativeRotation.Pitch, Socket->RelativeRotation.Yaw); // +0x60, +0x50, +0x58
		}
	}
	UE_LOG(LogTemp, Log, TEXT("-----------------------------End Manual Hand Adjustment-----------------------------"));
}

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
			// 0x143506b50 GetGameInstance, 0x14391e220 UGameInstance::GetGameViewportClient (WorldContext->GameViewport); no GI null check in shipping.
			if (UA2GameViewportClient* ViewportClient = Cast<UA2GameViewportClient>(PlayerController->GetGameInstance()->GetGameViewportClient()))
			{
				// 0x1454a6a70 (UA2GameViewportClient member, inlined here): b = (b - 1) & 1 on +0x430, i.e. toggle the perf HUD.
				ViewportClient->bPerfHUDEnabled = !ViewportClient->bPerfHUDEnabled;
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
				UpdateManualHandAdjustment(bMirrorHandAdjustment, PlayerController, State, DeltaTime); // 0x145514b30(this+9, ...)
				return true;
			}
			return false;
		}

		++PressCount;
		if (PressCount % 3 == 0)
		{
			VRPawn->GetRenderer(); // 0x1454EBF90 (AVRPawn::GetRenderer impl), result unused in shipping; no VRPawn null check in shipping
			if (((uint32)PressCount / 3u) & 1u)
			{
				bDebugModeActive = true;
				VRPawn->bSkipSmoothQuatTurn = true;  // +0x1C51
				VRPawn->OnDebugMovementToggled(true); // UHT event caller 0x14534BE90 (FName 0x149C5B798, sorted right before OnGrabBoosted's 0x149C5B7A0)
				TimeSinceLastPress = 0.f;
				return true;
			}
			// 0x14550f820 FVRDevComboListener::ExitManualHandAdjustment(this+9, PlayerController): its first statement clears the flag;
			bDebugModeActive = false;
			LogManualHandAdjustment(PlayerController); // the rest of 0x14550f820: LogTemp Log dump of both hand sockets
			VRPawn->bSkipSmoothQuatTurn = false;
			VRPawn->OnDebugMovementToggled(false);
			PressCount = 0;
		}
		TimeSinceLastPress = 0.f;
		return true;
	}

private:
	bool bUnknown8 = false;        // +0x08 (cleared each call)
	bool bDebugModeActive = false; // +0x09
	bool bMirrorHandAdjustment = false; // +0x0A (toggled by the trigger-only latches of 0x145514b30)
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
	// Deviation (not in shipping 0x145...BeginPlay): shipping ran on the OculusXR plugin (DefaultEngine.ini XrApi = OVRPluginOpenXR), whose
	// default tracking origin is eye level, and never sets one. UE's OpenXR plugin defaults to floor level; since Tick feeds the first
	// frame's HeadDelta (head height minus a zero PreviousHeadLocation) to the pawn as movement, a floor origin launches the pawn ~1.7 m up.
	if (IsLocalController() && GEngine && GEngine->XRSystem.IsValid())
	{
		GEngine->XRSystem->SetTrackingOrigin(EHMDTrackingOrigin::Local);
	}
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
			if (false && NetVarsManager->IsNetVarSystemReady()) // TEMP: spectator disabled locally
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
	// TODO(mothership 0x145511070, HandleMothershipLoginFlowComplete): shipping then copy-assigns the FString at +0x38 of the Mothership net-id object (data +0x38, num +0x40; the
	//   OnlineSubsystemMothership FUniqueNetId subclass) to mothershipToken (+0xA20). That plugin/type is not in the project (no
	//   Plugins/OnlineSubsystemMothership; plugin parity pending), so the copy is not reconstructed; mothershipToken keeps its previous value.
	//   Receives: the login flow completion (identity GetUniquePlayerId(0) = the Mothership FUniqueNetId; its ToString() = mothershipId, its
	//   +0x38 FString = the access token). Not stubbed or faked on purpose (auth path); implement with the Mothership plugin.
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
		Binder->ClientReadPersistentData(); // 0x14545e8b0
	}
	else
	{
		UE_LOG(LogA2Progression, Warning, TEXT("AVRPawn::OnLoginFlowComplete: Unable to get the progression binder system."));
	}
	if (AVRPawn* VRPawn = Cast<AVRPawn>(GetPawn()))
	{
		if (IsValid(VRPawn))
		{
			VRPawn->ClientReadSettingsAndSafetyPersistentData(); // 0x1454e2000 (mc #54)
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
		OwnedVRPawnOnServer->entity->SetRoleColor(FColor::White); // 0x14543fde0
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
	OwnedVRPawnOnServer->entity->SetRoleColor(RoleColor); // 0x14543fde0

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
		// TODO(mothership 0x14541aa30, from Server_ValidateMothershipToken slot 497 0x1455121d0): AuthSubsystem->(non-reflected)(NewMothershipId). Decoded body: Friends = 0x145425ed0 =
		// IOnlineSubsystem::Get(World, "MOTHERSHIP")->GetFriendsInterface() (IOnlineSubsystem slot 5; logs off_1485610F0 if null).
		// If null: log off_148561210 (LogA2Auth?, byte_149C5CA50). Else: if NewMothershipId.Len() <= 0 log off_148561230; then
		// Friends->vtable+0x320 (slot 100)(TArray<FString>{ NewMothershipId }, -1, 0). Slot 100 of the Mothership (Meta fork)
		// friends interface is not identified (Sends: one-element user-id list {NewMothershipId}, local user -1, flag 0; no callback bound).
		// Implement with the Mothership plugin.
		return;
	}
	UE_LOG(LogTemp, Error, TEXT("Server_ValidateMothershipToken: AuthSubsystem is invalid."));
}

namespace
{
	// Deviation (not shipping code): shipping always ran on the Meta XR plugin (OVRPlugin), whose "Left"/"Right" controller pose uses
	// its Default alignment (DefaultEngine.ini ControllerPoseAlignment = Default). On any other XR system (stock OpenXR, e.g. SteamVR)
	// "Left"/"Right" is the OpenXR grip pose, which OculusXRInput defines as Default * FPose(-60 deg about Y, (-4, 0, -3) cm)
	// (OculusXRInput.cpp, grip branch). Carving, hand collision and grabbing are tuned for the Default pose, so the grip pose is converted back.
	bool A2UsesOpenXRGripPose()
	{
		return GEngine != nullptr && GEngine->XRSystem.IsValid() && GEngine->XRSystem->GetSystemName() != FName(TEXT("OculusXRHMD"));
	}

	void A2GripPoseToOculusDefaultPose(FQuat& InOutRotation, FVector& InOutLocation, double WorldToMeters)
	{
		const FQuat GripOffsetRotation(FVector(0.0, 1.0, 0.0), -FMath::DegreesToRadians(60.0));
		const FVector GripOffsetLocation = FVector(-0.04, 0.0, -0.03) * WorldToMeters;
		// Grip = Default * Offset  =>  Default.Rotation = Grip.Rotation * Offset.Rotation^-1, Default.Location = Grip.Location - Default.Rotation(Offset.Location)
		const FQuat DefaultRotation = InOutRotation * GripOffsetRotation.Inverse();
		InOutLocation = InOutLocation - DefaultRotation.RotateVector(GripOffsetLocation);
		InOutRotation = DefaultRotation;
	}

	void A2ConvertMotionControllerToOculusDefaultPose(UMotionControllerComponent* MotionController, double WorldToMeters)
	{
		FQuat Rotation = MotionController->GetRelativeRotation().Quaternion();
		FVector Location = MotionController->GetRelativeLocation();
		A2GripPoseToOculusDefaultPose(Rotation, Location, WorldToMeters);
		MotionController->SetRelativeLocationAndRotation(Location, Rotation);
	}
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

	// Shipping retries every tick until the Oculus runtime reports a type. Under OpenXR the call only logs "Not Implemented" and never
	// resolves, so there it is asked once.
	static bool bDeviceTypeAskedOnOpenXR = false;
	if (CachedDeviceType == 200 && !(A2UsesOpenXRGripPose() && bDeviceTypeAskedOnOpenXR))
	{
		bDeviceTypeAskedOnOpenXR = A2UsesOpenXRGripPose();
		CachedDeviceType = (uint8)UOculusXRFunctionLibrary::GetDeviceType(); // 0x144f050d0
		if (CachedDeviceType != 200)
		{
			SelectGrabConfigForDevice();
		}
	}

	// The camera and motion controllers have their own tick disabled (BeginPlay) and are ticked here, in this order.
	vrCamera->TickComponent(DeltaSeconds, LEVELTICK_All, nullptr);
	leftMotionController->TickComponent(DeltaSeconds, LEVELTICK_All, nullptr);
	rightMotionController->TickComponent(DeltaSeconds, LEVELTICK_All, nullptr);
	if (A2UsesOpenXRGripPose()) // deviation, see A2GripPoseToOculusDefaultPose
	{
		const double WorldToMeters = GetWorld()->GetWorldSettings()->WorldToMeters;
		A2ConvertMotionControllerToOculusDefaultPose(leftMotionController, WorldToMeters);
		A2ConvertMotionControllerToOculusDefaultPose(rightMotionController, WorldToMeters);
	}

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
	const FString DeviceTypeName = StaticEnum<EOculusXRDeviceType>()->GetNameStringByValue(CachedDeviceType); // 0x144eeefe0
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

	// 0x14551381c..0x145513d8b: shipping asks the first modular-feature device (OculusXR fork, vtable +0x28 / +0x30) for the UNPREDICTED
	// controller pose, linear / angular velocity and sample time, then subtracts PreviousHeadLocation from the position. The stock UE 5.4
	// equivalent is IMotionController::GetControllerOrientationAndPositionForTime at the current time (OpenXR implements it). Units are
	// converted to what the callers expect: linear velocity in metres/s in tracking space (GetThrowVelocity callers scale by 100 and rotate
	// by the actor), angular velocity in radians/s in controller space (rotated to world below), SampleTime in seconds.
	{
		const FName MotionSource(bLeftHand ? TEXT("Left") : TEXT("Right"));
		const float WorldToMeters = GetWorld() && GetWorld()->GetWorldSettings() ? GetWorld()->GetWorldSettings()->WorldToMeters : 100.f;
		const double Now = FPlatformTime::Seconds();
		TArray<IMotionController*> Devices = IModularFeatures::Get().GetModularFeatureImplementations<IMotionController>(IMotionController::GetModularFeatureName());
		for (IMotionController* Device : Devices)
		{
			if (Device == nullptr)
			{
				continue;
			}
			bool bTimeWasUsed = false;
			bool bProvidedLinearVelocity = false;
			bool bProvidedAngularVelocity = false;
			bool bProvidedLinearAcceleration = false;
			FVector TrackingAngularVelocity = FVector::ZeroVector;
			FVector LinearAcceleration = FVector::ZeroVector;
			// The query time must be in the OpenXR runtime clock (ToXrTime only scales ticks); FPlatformTime::Seconds is not, so a zero
			// timespan is passed, which makes OpenXR return the latest pose and velocities for the current display time.
			if (!Device->GetControllerOrientationAndPositionForTime(0, MotionSource, FTimespan::Zero(), bTimeWasUsed, Orientation, Position,
				bProvidedLinearVelocity, LinearVelocity, bProvidedAngularVelocity, TrackingAngularVelocity, bProvidedLinearAcceleration, LinearAcceleration,
				WorldToMeters))
			{
				continue;
			}
			LinearVelocity = bProvidedLinearVelocity ? LinearVelocity / WorldToMeters : FVector::ZeroVector;
			AngularVelocity = bProvidedAngularVelocity ? Orientation.Quaternion().UnrotateVector(TrackingAngularVelocity) : FVector::ZeroVector;
			if (A2UsesOpenXRGripPose()) // deviation: same Default-pose conversion as the motion controllers (Tick)
			{
				FQuat PoseRotation = Orientation.Quaternion();
				A2GripPoseToOculusDefaultPose(PoseRotation, Position, WorldToMeters);
				Orientation = PoseRotation.Rotator();
			}
			SampleTime = Now;
			Position -= PreviousHeadLocation;
			TrackingStatus = Device->GetControllerTrackingStatus(0, MotionSource);
			break;
		}
	}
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

// 0x145510660 (VRPlayerController.cpp:1533..1582)
void AVRPlayerController::GetThrowVelocity(double TimeFromPast, bool bLeftHand, bool bApplyDampening, FVector& OutLinearVelocity, FVector& OutAngularVelocity)
{
	OutLinearVelocity = FVector::ZeroVector;  // 0x1494BC2E0
	OutAngularVelocity = FVector::ZeroVector;
	const TArray<FVRUnpredictedHistoryPoint> History = bLeftHand ? LeftHandUnpredictedHistory : RightHandUnpredictedHistory; // shipping copies the array (+0x9E0 / +0x9F0)

	double LatestTime = -1.0;
	for (const FVRUnpredictedHistoryPoint& Point : History)
	{
		LatestTime = FMath::Max(Point.Timestamp, LatestTime); // maxsd
	}
	const double OldestTime = LatestTime - TimeFromPast;
	const double OldestTimeToDampen = LatestTime - ThrowDampenTime; // +0x880
	if (TimeFromPast > ThrowDampenTime)
	{
		if (bApplyDampening)
		{
			UE_LOG(LogTemp, Display, TEXT("THROW: Starting throw calculation, timeFromPast is %f, oldestTime is %f, oldestTimeToDampen is %f"), TimeFromPast, OldestTime, OldestTimeToDampen);
		}
	}
	else
	{
		bApplyDampening = false;
	}

	FVector MaxLinearVelocity = FVector::ZeroVector;
	int32 NumAdded = 0;
	// Shipping iterates maxUnpredictedHistoryPoints (+0xA04), not History.Num(), and indexes the copy without a range check.
	for (int32 Index = 0; Index < maxUnpredictedHistoryPoints; ++Index)
	{
		const FVRUnpredictedHistoryPoint& Point = History.GetData()[Index];
		if (OldestTime > Point.Timestamp)
		{
			continue;
		}
		GetAttachParentActor(); // 0x1435045b0; result unused in shipping
		float Influence = 1.0f;
		if (bApplyDampening)
		{
			if (ThrowDampenTime == 0.0)
			{
				UE_LOG(LogTemp, Error, TEXT("THROW: max - min == 0!"));
			}
			const double Scaled = (Point.Timestamp - OldestTimeToDampen) / ThrowDampenTime * 0.5;
			const double Reduction = Scaled >= 0.0 ? FMath::Min(Scaled, 0.5) : 0.0;
			Influence = (float)(1.0 - Reduction);
			UE_LOG(LogTemp, Display, TEXT("THROW: Timestamp: %f, influence: %f"), Point.Timestamp, Influence);
		}
		OutLinearVelocity += (double)Influence * Point.LinearVelocity;
		OutAngularVelocity += Point.AngularVelocity;
		if (Point.LinearVelocity.Size() > MaxLinearVelocity.Size())
		{
			MaxLinearVelocity = Point.LinearVelocity;
		}
		++NumAdded;
	}
	if (bApplyDampening)
	{
		UE_LOG(LogTemp, Display, TEXT("THROW: Finished, added %i"), NumAdded);
	}
	if (NumAdded > 1)
	{
		const double Scale = 1.0 / (double)NumAdded;
		OutLinearVelocity *= Scale;
		OutAngularVelocity *= Scale;
	}
	OutLinearVelocity = OutLinearVelocity.GetSafeNormal() * MaxLinearVelocity.Size(); // inlined GetSafeNormal (==1 / < 1e-8 / InvSqrt)
}

// 0x145510350
void AVRPlayerController::GetHandAcceleration(bool bLeftHand, FVector& OutLinearAcceleration, FVector& OutAngularAcceleration)
{
	const TArray<FVRUnpredictedHistoryPoint>& History = bLeftHand ? LeftHandUnpredictedHistory : RightHandUnpredictedHistory; // +0x9E0 / +0x9F0, by reference
	const FVRUnpredictedHistoryPoint* Points = History.GetData(); // no range checks in shipping

	// Newest sample: the last index whose timestamp is >= 0 and >= the current best (ties move forward).
	int32 NewestIndex = 0;
	for (int32 Index = 0; Index < History.Num(); ++Index)
	{
		if (Points[Index].Timestamp >= 0.0 && Points[Index].Timestamp >= Points[NewestIndex].Timestamp)
		{
			NewestIndex = Index;
		}
	}
	int32 PreviousIndex = NewestIndex - 1;
	if (PreviousIndex < 0)
	{
		PreviousIndex = maxUnpredictedHistoryPoints - 1; // +0xA04
	}

	const FVRUnpredictedHistoryPoint& Newest = Points[NewestIndex];
	const FVRUnpredictedHistoryPoint& Previous = Points[PreviousIndex];
	const double DeltaTime = Newest.Timestamp - Previous.Timestamp;
	if (DeltaTime <= UE_SMALL_NUMBER || Newest.Timestamp <= 0.0 || Previous.Timestamp <= 0.0) // 0x147357438 = (double)1e-8f
	{
		OutLinearAcceleration = FVector::ZeroVector;
		OutAngularAcceleration = FVector::ZeroVector;
		return;
	}
	const double InvDeltaTime = 1.0 / DeltaTime;
	OutLinearAcceleration = InvDeltaTime * (Newest.LinearVelocity - Previous.LinearVelocity);
	OutAngularAcceleration = InvDeltaTime * (Newest.AngularVelocity - Previous.AngularVelocity);
}

// 0x14550F6C0
// 0x14549f590 (A2 module, 0x90d bytes; only reached from EnableSpectatorMode's tail position): writes a hard-coded style preset into
// ImGui::GetStyle() (0x1444d8b30 = GImGui + 0x39F8). Statements are in shipping store order (offsets mapped to ImGuiStyle fields of the
// project's Dear ImGui 1.90.6 docking + A2 LayoutAlign patch; Colors[ImGuiCol_Text] is not touched). Name is a placeholder.
static void ApplySpectatorImGuiStyle()
{
	if (ImGui::GetCurrentContext() == nullptr) { return; }
	ImGuiStyle& Style = ImGui::GetStyle();
	Style.Colors[ImGuiCol_ModalWindowDimBg].x = 0.0f;
	Style.Colors[ImGuiCol_ModalWindowDimBg].y = 0.0f;
	Style.Colors[ImGuiCol_ModalWindowDimBg].z = 0.0f;
	Style.Colors[ImGuiCol_ModalWindowDimBg].w = 0.0f;
	Style.WindowPadding.x = 10.0f;
	Style.WindowPadding.y = 13.0f;
	Style.WindowRounding = 0.0f;
	Style.FramePadding.x = 10.0f;
	Style.FramePadding.y = 6.0f;
	Style.CellPadding.x = 4.0f;
	Style.CellPadding.y = 2.0f;
	Style.TouchExtraPadding.x = 0.0f;
	Style.ItemSpacing.x = 12.0f;
	Style.ItemSpacing.y = 7.0f;
	Style.ItemInnerSpacing.x = 11.0f;
	Style.ItemInnerSpacing.y = 4.0f;
	Style.TouchExtraPadding.y = 0.0f;
	Style.IndentSpacing = 20.0f;
	Style.ScrollbarSize = 14.0f;
	Style.GrabMinSize = 10.0f;
	Style.WindowBorderSize = 1.0f;
	Style.ChildBorderSize = 1.0f;
	Style.PopupRounding = 0.0f;
	Style.PopupBorderSize = 1.0f;
	Style.FrameRounding = 2.0f;
	Style.FrameBorderSize = 0.0f;
	Style.TabRounding = 4.0f;
	Style.TabBorderSize = 0.0f;
	Style.WindowMenuButtonPosition = ImGuiDir_Left;
	Style.ChildRounding = 0.0f;
	Style.ScrollbarRounding = 9.0f;
	Style.GrabRounding = 0.0f;
	Style.WindowTitleAlign.x = 0.0f;
	Style.WindowTitleAlign.y = 0.5f;
	Style.ColorButtonPosition = ImGuiDir_Right;
	Style.ButtonTextAlign.x = 0.5f;
	Style.ButtonTextAlign.y = 0.5f;
	Style.SelectableTextAlign.x = 0.0f;
	Style.SelectableTextAlign.y = 0.0f;
	Style.SeparatorTextBorderSize = 3.0f;
	Style.SeparatorTextAlign.x = 0.0f;
	Style.SeparatorTextAlign.y = 0.5f;
	Style.SeparatorTextPadding.x = 20.0f;
	Style.SeparatorTextPadding.y = 5.0f;
	Style.Colors[ImGuiCol_TextDisabled].x = 0.5f;
	Style.Colors[ImGuiCol_TextDisabled].y = 0.5f;
	Style.Colors[ImGuiCol_TextDisabled].z = 0.5f;
	Style.Colors[ImGuiCol_TextDisabled].w = 1.0f;
	Style.Colors[ImGuiCol_WindowBg].x = 0.08f;
	Style.Colors[ImGuiCol_WindowBg].y = 0.08f;
	Style.Colors[ImGuiCol_WindowBg].z = 0.09f;
	Style.Colors[ImGuiCol_WindowBg].w = 1.0f;
	Style.Colors[ImGuiCol_ChildBg].x = 0.08f;
	Style.Colors[ImGuiCol_ChildBg].y = 0.08f;
	Style.Colors[ImGuiCol_ChildBg].z = 0.09f;
	Style.Colors[ImGuiCol_ChildBg].w = 1.0f;
	Style.Colors[ImGuiCol_PopupBg].x = 0.08f;
	Style.Colors[ImGuiCol_PopupBg].y = 0.08f;
	Style.Colors[ImGuiCol_PopupBg].z = 0.08f;
	Style.Colors[ImGuiCol_PopupBg].w = 0.94f;
	Style.Colors[ImGuiCol_Border].x = 0.43f;
	Style.Colors[ImGuiCol_Border].y = 0.43f;
	Style.Colors[ImGuiCol_Border].z = 0.5f;
	Style.Colors[ImGuiCol_Border].w = 0.5f;
	Style.Colors[ImGuiCol_BorderShadow].x = 0.0f;
	Style.Colors[ImGuiCol_BorderShadow].y = 0.0f;
	Style.Colors[ImGuiCol_BorderShadow].z = 0.0f;
	Style.Colors[ImGuiCol_BorderShadow].w = 0.0f;
	Style.Colors[ImGuiCol_FrameBg].x = 0.18f;
	Style.Colors[ImGuiCol_FrameBg].y = 0.18f;
	Style.Colors[ImGuiCol_FrameBg].z = 0.18f;
	Style.Colors[ImGuiCol_FrameBg].w = 1.0f;
	Style.Colors[ImGuiCol_FrameBgHovered].x = 0.33f;
	Style.Colors[ImGuiCol_FrameBgHovered].y = 0.33f;
	Style.Colors[ImGuiCol_FrameBgHovered].z = 0.39f;
	Style.Colors[ImGuiCol_FrameBgHovered].w = 0.4f;
	Style.Colors[ImGuiCol_FrameBgActive].x = 0.5f;
	Style.Colors[ImGuiCol_FrameBgActive].y = 0.5f;
	Style.Colors[ImGuiCol_FrameBgActive].z = 0.59f;
	Style.Colors[ImGuiCol_FrameBgActive].w = 0.67f;
	Style.Colors[ImGuiCol_TitleBg].x = 0.08f;
	Style.Colors[ImGuiCol_TitleBg].y = 0.08f;
	Style.Colors[ImGuiCol_TitleBg].z = 0.09f;
	Style.Colors[ImGuiCol_TitleBg].w = 1.0f;
	Style.Colors[ImGuiCol_TitleBgActive].x = 0.28f;
	Style.Colors[ImGuiCol_TitleBgActive].y = 0.27f;
	Style.Colors[ImGuiCol_TitleBgActive].z = 0.37f;
	Style.Colors[ImGuiCol_TitleBgActive].w = 1.0f;
	Style.Colors[ImGuiCol_TitleBgCollapsed].x = 0.0f;
	Style.Colors[ImGuiCol_TitleBgCollapsed].y = 0.0f;
	Style.Colors[ImGuiCol_TitleBgCollapsed].z = 0.0f;
	Style.Colors[ImGuiCol_TitleBgCollapsed].w = 0.51f;
	Style.Colors[ImGuiCol_MenuBarBg].x = 0.14f;
	Style.Colors[ImGuiCol_MenuBarBg].y = 0.14f;
	Style.Colors[ImGuiCol_MenuBarBg].z = 0.14f;
	Style.Colors[ImGuiCol_MenuBarBg].w = 1.0f;
	Style.Colors[ImGuiCol_ScrollbarBg].x = 0.02f;
	Style.Colors[ImGuiCol_ScrollbarBg].y = 0.02f;
	Style.Colors[ImGuiCol_ScrollbarBg].z = 0.02f;
	Style.Colors[ImGuiCol_ScrollbarBg].w = 0.53f;
	Style.Colors[ImGuiCol_ScrollbarGrab].x = 0.31f;
	Style.Colors[ImGuiCol_ScrollbarGrab].y = 0.31f;
	Style.Colors[ImGuiCol_ScrollbarGrab].z = 0.31f;
	Style.Colors[ImGuiCol_ScrollbarGrab].w = 1.0f;
	Style.Colors[ImGuiCol_ScrollbarGrabHovered].x = 0.41f;
	Style.Colors[ImGuiCol_ScrollbarGrabHovered].y = 0.41f;
	Style.Colors[ImGuiCol_ScrollbarGrabHovered].z = 0.41f;
	Style.Colors[ImGuiCol_ScrollbarGrabHovered].w = 1.0f;
	Style.Colors[ImGuiCol_ScrollbarGrabActive].x = 0.51f;
	Style.Colors[ImGuiCol_ScrollbarGrabActive].y = 0.51f;
	Style.Colors[ImGuiCol_ScrollbarGrabActive].z = 0.51f;
	Style.Colors[ImGuiCol_ScrollbarGrabActive].w = 1.0f;
	Style.Colors[ImGuiCol_CheckMark].x = 0.55f;
	Style.Colors[ImGuiCol_CheckMark].y = 0.51f;
	Style.Colors[ImGuiCol_CheckMark].z = 1.0f;
	Style.Colors[ImGuiCol_CheckMark].w = 1.0f;
	Style.Colors[ImGuiCol_SliderGrab].x = 0.55f;
	Style.Colors[ImGuiCol_SliderGrab].y = 0.51f;
	Style.Colors[ImGuiCol_SliderGrab].z = 1.0f;
	Style.Colors[ImGuiCol_SliderGrab].w = 1.0f;
	Style.Colors[ImGuiCol_SliderGrabActive].x = 0.6f;
	Style.Colors[ImGuiCol_SliderGrabActive].y = 0.59f;
	Style.Colors[ImGuiCol_SliderGrabActive].z = 0.81f;
	Style.Colors[ImGuiCol_SliderGrabActive].w = 1.0f;
	Style.Colors[ImGuiCol_Button].x = 0.51f;
	Style.Colors[ImGuiCol_Button].y = 0.5f;
	Style.Colors[ImGuiCol_Button].z = 0.69f;
	Style.Colors[ImGuiCol_Button].w = 0.41f;
	Style.Colors[ImGuiCol_ButtonHovered].x = 0.51f;
	Style.Colors[ImGuiCol_ButtonHovered].y = 0.5f;
	Style.Colors[ImGuiCol_ButtonHovered].z = 0.69f;
	Style.Colors[ImGuiCol_ButtonHovered].w = 1.0f;
	Style.Colors[ImGuiCol_ButtonActive].x = 0.51f;
	Style.Colors[ImGuiCol_ButtonActive].y = 0.5f;
	Style.Colors[ImGuiCol_ButtonActive].z = 0.69f;
	Style.Colors[ImGuiCol_ButtonActive].w = 1.0f;
	Style.Colors[ImGuiCol_Header].x = 0.51f;
	Style.Colors[ImGuiCol_Header].y = 0.5f;
	Style.Colors[ImGuiCol_Header].z = 0.69f;
	Style.Colors[ImGuiCol_Header].w = 0.29f;
	Style.Colors[ImGuiCol_HeaderHovered].x = 0.51f;
	Style.Colors[ImGuiCol_HeaderHovered].y = 0.5f;
	Style.Colors[ImGuiCol_HeaderHovered].z = 0.69f;
	Style.Colors[ImGuiCol_HeaderHovered].w = 0.8f;
	Style.Colors[ImGuiCol_HeaderActive].x = 0.33f;
	Style.Colors[ImGuiCol_HeaderActive].y = 0.33f;
	Style.Colors[ImGuiCol_HeaderActive].z = 0.39f;
	Style.Colors[ImGuiCol_HeaderActive].w = 0.53f;
	Style.Colors[ImGuiCol_Separator].x = 0.59f;
	Style.Colors[ImGuiCol_Separator].y = 0.59f;
	Style.Colors[ImGuiCol_Separator].z = 0.69f;
	Style.Colors[ImGuiCol_Separator].w = 0.5f;
	Style.Colors[ImGuiCol_SeparatorHovered].x = 0.1f;
	Style.Colors[ImGuiCol_SeparatorHovered].y = 0.4f;
	Style.Colors[ImGuiCol_SeparatorHovered].z = 0.75f;
	Style.Colors[ImGuiCol_SeparatorHovered].w = 0.78f;
	Style.Colors[ImGuiCol_SeparatorActive].x = 0.1f;
	Style.Colors[ImGuiCol_SeparatorActive].y = 0.4f;
	Style.Colors[ImGuiCol_SeparatorActive].z = 0.75f;
	Style.Colors[ImGuiCol_SeparatorActive].w = 1.0f;
	Style.Colors[ImGuiCol_ResizeGrip].x = 0.26f;
	Style.Colors[ImGuiCol_ResizeGrip].y = 0.59f;
	Style.Colors[ImGuiCol_ResizeGrip].z = 0.98f;
	Style.Colors[ImGuiCol_ResizeGrip].w = 0.2f;
	Style.Colors[ImGuiCol_ResizeGripHovered].x = 0.26f;
	Style.Colors[ImGuiCol_ResizeGripHovered].y = 0.59f;
	Style.Colors[ImGuiCol_ResizeGripHovered].z = 0.98f;
	Style.Colors[ImGuiCol_ResizeGripHovered].w = 0.67f;
	Style.Colors[ImGuiCol_ResizeGripActive].x = 0.26f;
	Style.Colors[ImGuiCol_ResizeGripActive].y = 0.59f;
	Style.Colors[ImGuiCol_ResizeGripActive].z = 0.98f;
	Style.Colors[ImGuiCol_ResizeGripActive].w = 0.95f;
	Style.Colors[ImGuiCol_Tab].x = 0.74f;
	Style.Colors[ImGuiCol_Tab].y = 0.72f;
	Style.Colors[ImGuiCol_Tab].z = 1.0f;
	Style.Colors[ImGuiCol_Tab].w = 0.35f;
	Style.Colors[ImGuiCol_TabHovered].x = 0.74f;
	Style.Colors[ImGuiCol_TabHovered].y = 0.72f;
	Style.Colors[ImGuiCol_TabHovered].z = 1.0f;
	Style.Colors[ImGuiCol_TabHovered].w = 0.72f;
	Style.Colors[ImGuiCol_TabActive].x = 0.74f;
	Style.Colors[ImGuiCol_TabActive].y = 0.72f;
	Style.Colors[ImGuiCol_TabActive].z = 1.0f;
	Style.Colors[ImGuiCol_TabActive].w = 0.75f;
	Style.Colors[ImGuiCol_TabUnfocused].x = 0.17f;
	Style.Colors[ImGuiCol_TabUnfocused].y = 0.17f;
	Style.Colors[ImGuiCol_TabUnfocused].z = 0.27f;
	Style.Colors[ImGuiCol_TabUnfocused].w = 0.97f;
	Style.Colors[ImGuiCol_TabUnfocusedActive].x = 0.51f;
	Style.Colors[ImGuiCol_TabUnfocusedActive].y = 0.5f;
	Style.Colors[ImGuiCol_TabUnfocusedActive].z = 0.69f;
	Style.Colors[ImGuiCol_TabUnfocusedActive].w = 0.55f;
	Style.Colors[ImGuiCol_DockingPreview].x = 0.26f;
	Style.Colors[ImGuiCol_DockingPreview].y = 0.59f;
	Style.Colors[ImGuiCol_DockingPreview].z = 0.98f;
	Style.Colors[ImGuiCol_DockingPreview].w = 0.7f;
	Style.Colors[ImGuiCol_DockingEmptyBg].x = 0.2f;
	Style.Colors[ImGuiCol_DockingEmptyBg].y = 0.2f;
	Style.Colors[ImGuiCol_DockingEmptyBg].z = 0.2f;
	Style.Colors[ImGuiCol_DockingEmptyBg].w = 1.0f;
	Style.Colors[ImGuiCol_PlotLines].x = 0.61f;
	Style.Colors[ImGuiCol_PlotLines].y = 0.61f;
	Style.Colors[ImGuiCol_PlotLines].z = 0.61f;
	Style.Colors[ImGuiCol_PlotLines].w = 1.0f;
	Style.Colors[ImGuiCol_PlotLinesHovered].x = 1.0f;
	Style.Colors[ImGuiCol_PlotLinesHovered].y = 0.43f;
	Style.Colors[ImGuiCol_PlotLinesHovered].z = 0.35f;
	Style.Colors[ImGuiCol_PlotLinesHovered].w = 1.0f;
	Style.Colors[ImGuiCol_PlotHistogram].x = 0.9f; // +0x38C..: strcpy("fff?333?")
	Style.Colors[ImGuiCol_PlotHistogram].y = 0.7f;
	Style.Colors[ImGuiCol_PlotHistogram].z = 0.0f; // strcpy terminator + byte +0x395 + word +0x396
	Style.Colors[ImGuiCol_PlotHistogram].w = 1.0f;
	Style.Colors[ImGuiCol_PlotHistogramHovered].x = 1.0f;
	Style.Colors[ImGuiCol_PlotHistogramHovered].y = 0.6f;
	Style.Colors[ImGuiCol_PlotHistogramHovered].z = 0.0f;
	Style.Colors[ImGuiCol_PlotHistogramHovered].w = 1.0f;
	Style.Colors[ImGuiCol_TableHeaderBg].x = 0.19f;
	Style.Colors[ImGuiCol_TableHeaderBg].y = 0.19f;
	Style.Colors[ImGuiCol_TableHeaderBg].z = 0.2f;
	Style.Colors[ImGuiCol_TableHeaderBg].w = 1.0f;
	Style.Colors[ImGuiCol_TableBorderStrong].x = 0.31f;
	Style.Colors[ImGuiCol_TableBorderStrong].y = 0.31f;
	Style.Colors[ImGuiCol_TableBorderStrong].z = 0.35f;
	Style.Colors[ImGuiCol_TableBorderStrong].w = 1.0f;
	Style.Colors[ImGuiCol_TableBorderLight].x = 0.23f;
	Style.Colors[ImGuiCol_TableBorderLight].y = 0.23f;
	Style.Colors[ImGuiCol_TableBorderLight].z = 0.25f;
	Style.Colors[ImGuiCol_TableBorderLight].w = 1.0f;
	Style.Colors[ImGuiCol_TableRowBg].x = 0.08f;
	Style.Colors[ImGuiCol_TableRowBg].y = 0.08f;
	Style.Colors[ImGuiCol_TableRowBg].z = 0.09f;
	Style.Colors[ImGuiCol_TableRowBg].w = 1.0f;
	Style.Colors[ImGuiCol_TableRowBgAlt].x = 1.0f;
	Style.Colors[ImGuiCol_TableRowBgAlt].y = 1.0f;
	Style.Colors[ImGuiCol_TableRowBgAlt].z = 1.0f;
	Style.Colors[ImGuiCol_TableRowBgAlt].w = 0.06f;
	Style.Colors[ImGuiCol_TextSelectedBg].x = 0.26f;
	Style.Colors[ImGuiCol_TextSelectedBg].y = 0.59f;
	Style.Colors[ImGuiCol_TextSelectedBg].z = 0.98f;
	Style.Colors[ImGuiCol_TextSelectedBg].w = 0.35f;
	Style.Colors[ImGuiCol_DragDropTarget].x = 1.0f;
	Style.Colors[ImGuiCol_DragDropTarget].y = 1.0f;
	Style.Colors[ImGuiCol_DragDropTarget].z = 0.0f;
	Style.Colors[ImGuiCol_DragDropTarget].w = 0.9f;
	Style.Colors[ImGuiCol_NavHighlight].x = 0.26f;
	Style.Colors[ImGuiCol_NavHighlight].y = 0.59f;
	Style.Colors[ImGuiCol_NavHighlight].z = 0.98f;
	Style.Colors[ImGuiCol_NavHighlight].w = 1.0f;
	Style.Colors[ImGuiCol_NavWindowingHighlight].x = 1.0f;
	Style.Colors[ImGuiCol_NavWindowingHighlight].y = 1.0f;
	Style.Colors[ImGuiCol_NavWindowingHighlight].z = 1.0f;
	Style.Colors[ImGuiCol_NavWindowingHighlight].w = 0.7f;
	Style.Colors[ImGuiCol_NavWindowingDimBg].x = 0.8f;
	Style.Colors[ImGuiCol_NavWindowingDimBg].y = 0.8f;
	Style.Colors[ImGuiCol_NavWindowingDimBg].z = 0.8f;
	Style.Colors[ImGuiCol_NavWindowingDimBg].w = 0.2f;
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
	// Shipping adds +0x8D0 only (the BP fills it per platform; on Quest the OVR plugin supplies controller input). Deviation for PC VR over
	// stock OpenXR: the BP value is the mouse/keyboard-only A2_InputMapping_WINDOWSNOVR, so in VR the full context (OculusTouch bindings,
	// +0x8C0 A2_InputMappingContext_ALL) is used instead. OpenXR also needs it listed in DefaultInput.ini DefaultMappingContexts.
	InputSubsystem->AddMappingContext(bIsVRPreview && InputMappingAllInputs ? InputMappingAllInputs.Get() : InputMappingWindowsNoVR.Get(), 0);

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

FString GA2StationDashboardClientKey; // shipping qword_149C5CED8 (dtor 0x1472c83b0)

// shipping 0x14550e790
void AVRPlayerController::LoginToStationDashboardFromClient()
{
	UGameInstance* GI = GetGameInstance(); // 0x143506b50
	UA2StationDashboardSubsystem* Dashboard = GI ? GI->GetSubsystem<UA2StationDashboardSubsystem>() : nullptr; // 0x145408170
	if (Dashboard == nullptr)
	{
		// log record 0x148578B18 (verbosity Warning)
		UE_LOG(LogTemp, Warning, TEXT("Could not get station dashboard subsystem. Will not be authenticated on the game server."));
		return;
	}
	if (GA2StationDashboardClientKey == TEXT("")) // Stricmp with the empty literal
	{
		// log record 0x148578BF8 (verbosity Warning)
		UE_LOG(LogTemp, Warning, TEXT("No dashboard api key. Will not be authenticated on the game server."));
	}
	Server_LoginToStationDashboard(GA2StationDashboardClientKey); // UHT caller 0x145378a30
}
