// @reconstructed
// NOTE: done: ctor (0x1454979b0), BeginPlay (slot 118, 0x1454a1c20), TickComponent (slot 121, 0x1454cdb00), ReceiveGripAction (impl 0x1454bda80),
// NOTE:   ResetBall (impl 0x1454c0da0), the exclusion helpers (0x1454b12a0 / 0x1454a6b60 / 0x1454c6be0) and the whole grab / pledge / pull
// NOTE:   state machine: HandleCoreGrabbed 0x1454b76d0, HandleCoreReleased 0x1454b74f0, SetCoreState 0x1454c4f10, HandleDetectionDelayElapsed
// NOTE:   0x1454b90f0, StartPulse 0x1454b9480, StartHeartbeat 0x1454b9760, HandleCorePulled 0x1454b9810, HandleOuterVolumeEndOverlap 0x1454b8120,
// NOTE:   UpdateHand 0x1454a2a90, GetCoreTransform 0x1454adc10, GetHandSocketLocation 0x1454ad960, SphereOverlapsCone 0x1454b35b0,
// NOTE:   IsWithinAngle 0x1454b3c60, plus the pawn RPC tails HandleHeartBallSpawned 0x1454b0ab0 and HandleHeartBallReset 0x1454ba620.
// NOTE: log category LogHeartCoreNew (byte_149C5D060, Log / All; registered by 0x140f0b0d0).
#include "UA2HeartCoreComponent.h"
#include "UBallSpawnerComponent.h"
#include "UGrabComponent.h"
#include "UGrabbableComponent.h"
#include "UA2SoundComponent.h"
#include "UA2AnimationSubsystem.h"
#include "UA2Config.h"
#include "A2ConfigSchema.h"
#include "AVRPawn.h"
#include "AVRPlayerController.h"
#include "APlayerRenderer.h"
#include "ADiscEntity.h"
#include "Components/StaticMeshComponent.h"
#include "Curves/CurveFloat.h"
#include "Kismet/KismetMathLibrary.h"
#include "Engine/World.h"
#include "TimerManager.h"

DEFINE_LOG_CATEGORY_STATIC(LogHeartCoreNew, Log, All);

static const TCHAR* HeartCoreHandName(EControllerHand Hand)
{
	// shipping: StaticEnum<EControllerHand>() (0x1453f9b10) -> GetDisplayNameTextByValue (0x1452b7bb0) -> FText::ToString
	static FString Name;
	Name = StaticEnum<EControllerHand>()->GetDisplayNameTextByValue((int64)Hand).ToString();
	return *Name;
}

// ctor 0x1454979b0
UA2HeartCoreComponent::UA2HeartCoreComponent()
{
	DetectionDelay = 0.2f;               // +0x23C
	HandRadius = 5.5f;                   // +0x2D8 (0x40B00000)
	HeartBallSocket = FName(TEXT("HeartballVolumeSocket")); // +0x2DC
	InnerConeHeightAngle = 30.f;         // +0x338
	InnerConeLength = 20.f;              // +0x33C
	OriginOffsetDefault = FVector::ZeroVector;           // +0x340
	OriginOffsetLeanForward = FVector(0.0, 10.0, 0.0);   // +0x358
	OriginOffsetLeanSideways = FVector(20.0, 0.0, 0.0);  // +0x370
	LeanForwardAngle = 45.f;             // +0x388
	LeanSidewaysAngle = 45.f;            // +0x38C
	OuterSphereOriginOffset = FVector::ZeroVector;       // +0x390
	InnerConeOriginOffset = FVector(0.0, -10.0, 0.0);    // +0x3A8
	InnerConeWidthAngle = 30.f;          // +0x3C0
	LeftHandLocation = FVector::ZeroVector;
	RightHandLocation = FVector::ZeroVector;
	PalmAlignmentAngle = 60.f;           // +0x4E0
	MinTouchDistance = 0.f;              // +0x4E4
	OuterSphereRadius = 9.f;             // +0x4E8
	SpineLength = 35.f;                  // +0x518
	PulseScaleMaximum = 3.f;             // +0x558
	PrimaryComponentTick.bCanEverTick = true;           // byte +0x42 |= 6
	PrimaryComponentTick.bStartWithTickEnabled = true;
	PrimaryComponentTick.TickGroup = TG_PrePhysics;     // byte +0x40 = 0
}

// slot 118, 0x1454a1c20
void UA2HeartCoreComponent::BeginPlay()
{
	Super::BeginPlay(); // 0x143709dd0
	OwningPawn = Cast<AVRPawn>(GetOwner()); // +0x270
	// AddDynamic(this, &UA2HeartCoreComponent::ReceiveGripAction) on the pawn's OnGripAction (+0x1BF8, inlined AddUnique), no null check
	OwningPawn->OnGripAction.AddDynamic(this, &UA2HeartCoreComponent::ReceiveGripAction);
	HeartBallSpawner = OwningPawn->heartBallSpawner; // +0x248 <- pawn +0x11A8
	RightGrabber = OwningPawn->RightGrabber;         // +0x4F0 <- pawn +0x718
	LeftGrabber = OwningPawn->LeftGrabber;           // +0x4B8 <- pawn +0x710
	for (TMap<EControllerHand, bool>* Map : { &InInner, &InOuter, &OldInInner, &OldInOuter }) // +0x2E8, +0x3C8, +0x418, +0x468
	{
		Map->Add(EControllerHand::Right, false);
		Map->Add(EControllerHand::Left, false);
		Map->Add(EControllerHand::AnyHand, false);
	}
	AnimSys = GetWorld()->GetSubsystem<UA2AnimationSubsystem>(); // +0x250 (0x1453cfff0)
}

// slot 121, 0x1454cdb00
void UA2HeartCoreComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction); // 0x14372c3c0
	if (RightGrabber != nullptr)
	{
		RightHandLocation = GetHandSocketLocation(RightGrabber);
		const FVector Normal = RightGrabber->HandScene->GetRightVector(); // +0xD0
		UpdateHand(RightHandLocation, EControllerHand::Right, Normal, RightHandAlignedToCore);
	}
	if (LeftGrabber != nullptr)
	{
		LeftHandLocation = GetHandSocketLocation(LeftGrabber);
		const FVector Normal = -LeftGrabber->HandScene->GetRightVector();
		UpdateHand(LeftHandLocation, EControllerHand::Left, Normal, LeftHandAlignedToCore);
	}
	if (CoreState == StateActivating)
	{
		if (DetectionTimer > 0.f)
		{
			DetectionTimer -= DeltaTime;
			if (DetectionTimer <= 0.f)
			{
				HandleDetectionDelayElapsed();
			}
		}
	}
	else
	{
		DetectionTimer = DetectionDelay;
	}
	if (bPulsing)
	{
		// pulse: the chest proxy scales between its base scale and PulseScaleMaximum times it along PulseCurve, looping over the curve's range
		float Time = (float)(GetWorld()->TimeSeconds - PulseStartTime);
		float MinTime = 0.f;
		float MaxTime = 0.f;
		PulseCurve->FloatCurve.GetTimeRange(MinTime, MaxTime); // 0x1438c6f70
		if (MaxTime > 0.f) // deviation: shipping loops forever on an empty / zero-length curve
		{
			for (; Time >= MaxTime; Time -= MaxTime)
			{
			}
		}
		const double Alpha = PulseCurve->GetFloatValue(Time); // 0x1438c54b0
		const FVector Scaled = PulseBaseScale * (double)PulseScaleMaximum;
		OwningPawn->GetHeartBallProxy()->SetRelativeScale3D((Scaled - PulseBaseScale) * Alpha + PulseBaseScale);
	}
	if (OwningPawn != nullptr && AttachedAnimationInstanceId == -1)
	{
		if (APlayerRenderer* Renderer = OwningPawn->GetRenderer())
		{
			if (AnimSys != nullptr)
			{
				PulseBaseScale = Renderer->HeartBallProxy->GetRelativeScale3D(); // renderer +0x2E0, scene +0x160
				AttachedAnimationInstanceId = Renderer->AnimationInstanceId;     // renderer +0x944
				AnimSys->AttachToSocket(AttachedAnimationInstanceId, HeartBallSocket, FMatrix::Identity, this); // 0x1453623c0
			}
		}
	}
}

// native thunk 0x1452e9270, impl 0x1454bda80
void UA2HeartCoreComponent::ReceiveGripAction(AVRPawn* GripOwner, UGrabComponent* Grabber, bool ActionState)
{
	if (ExclusionVolumeCount <= 0 && Grabber)
	{
		const EControllerHand Hand = Grabber->isLeftHand ? EControllerHand::Left : EControllerHand::Right;
		if (InInner.FindChecked(Hand))
		{
			if (ActionState)
			{
				ActiveGrabber = Grabber;
				HandleCoreGrabbed(Grabber);
			}
			else
			{
				HandleCoreReleased();
			}
		}
	}
}

// native thunk 0x1452e9470, impl 0x1454c0da0
void UA2HeartCoreComponent::ResetBall() const
{
	if (ExclusionVolumeCount <= 0 && HeartBallSpawner)
	{
		HeartBallSpawner->ResetHeartBall_Server(); // 0x14530e460 (ProcessEvent NAME_ResetHeartBall_Server)
	}
}

// shipping 0x1454b12a0
void UA2HeartCoreComponent::EnterExclusionVolume()
{
	if (++ExclusionVolumeCount == 1)
	{
		SetExcluded(true);
	}
}

// shipping 0x1454a6b60
void UA2HeartCoreComponent::LeaveExclusionVolume()
{
	if (ExclusionVolumeCount <= 0 || --ExclusionVolumeCount <= 0)
	{
		bExcluded = false;
	}
}

// shipping 0x1454c6be0
void UA2HeartCoreComponent::SetExcluded(bool bNewExcluded)
{
	bExcluded = bNewExcluded;
	if (bNewExcluded)
	{
		FTimerManager& TimerManager = GetWorld()->GetTimerManager(); // 0x14403cd20
		if (TimerManager.TimerExists(StateTimerHandle)) // 0x143fc0870
		{
			TimerManager.ClearTimer(StateTimerHandle); // 0x143fcbfb0
		}
		StateTimerHandle.Invalidate();
		SoundComponent->PostAkEvent(StopAllAudioEvent, 0, FOnAkPostEventCallback());
		bPulsing = false;
		if (OwningPawn != nullptr)
		{
			OwningPawn->GetHeartBallProxy()->SetRelativeScale3D(PulseBaseScale);
		}
		SoundComponent->PostAkEvent(ResetAudioEvent, 0, FOnAkPostEventCallback());
		StopHandHaptic(EControllerHand::Left);
		StopHandHaptic(EControllerHand::Right);
	}
}

// APlayerController::StopHapticEffect 0x143d3a000 on the pawn's controller (+0x1C30), both null-checked.
void UA2HeartCoreComponent::StopHandHaptic(EControllerHand Hand) const
{
	if (OwningPawn != nullptr && OwningPawn->vrController != nullptr)
	{
		OwningPawn->vrController->StopHapticEffect(Hand);
	}
}

// shipping 0x1454c4f10
void UA2HeartCoreComponent::SetCoreState(uint8 NewState)
{
	if (CoreState != NewState)
	{
		if (bLogStateChanges)
		{
			UE_LOG(LogHeartCoreNew, Log, TEXT("HEARTCORE (%s) State Change - %d -> %d"), *GetOwner()->GetName(), CoreState, NewState);
		}
		CoreState = NewState;
	}
}

// shipping 0x1454b76d0
void UA2HeartCoreComponent::HandleCoreGrabbed(UGrabComponent* Grabber)
{
	if (bLogStateChanges)
	{
		UE_LOG(LogHeartCoreNew, Log, TEXT("HEARTCORE (%s) State Change - OnGrab - Activating"), *GetOwner()->GetName());
	}
	SetCoreState(StateActivating); // inlined
	const bool bLeft = Grabber->isLeftHand; // +0xEC
	if (bExcluded)
	{
		SoundComponent->PostAkEvent(ErrorAudioEvent, 0, FOnAkPostEventCallback());
		return;
	}
	bAudioEngaged = true;
	if (OwningPawn != nullptr && OwningPawn->vrController != nullptr)
	{
		OwningPawn->vrController->PlayHapticEffect(OnTouchHaptic, bLeft ? EControllerHand::Left : EControllerHand::Right, 1.f, false); // 0x143d2cae0
	}
	SoundComponent->PostAkEvent(StopAllAudioEvent, 0, FOnAkPostEventCallback());
	if (bLeft)
	{
		bLeftCoreHapticPlaying = false;
	}
	else
	{
		bRightCoreHapticPlaying = false;
	}
	// two one-shot timers on throwaway handles: OnGrab audio after 0.1 s, initial build-up audio after 0.2 s
	FTimerHandle GrabAudioHandle;
	GetWorld()->GetTimerManager().SetTimer(GrabAudioHandle, FTimerDelegate::CreateUObject(this, &UA2HeartCoreComponent::PlayOnGrabAudio), 0.1f, false, -1.f);
	FTimerHandle BuildupAudioHandle;
	GetWorld()->GetTimerManager().SetTimer(BuildupAudioHandle, FTimerDelegate::CreateUObject(this, &UA2HeartCoreComponent::PlayInitialBuildupAudio), 0.2f, false, -1.f);
}

// 0x1454bc370
void UA2HeartCoreComponent::PlayOnGrabAudio()
{
	SoundComponent->PostAkEvent(OnGrabAudioEvent, 0, FOnAkPostEventCallback());
}

// 0x1454bc340
void UA2HeartCoreComponent::PlayInitialBuildupAudio()
{
	SoundComponent->PostAkEvent(InitialBuildupAudioEvent, 0, FOnAkPostEventCallback());
}

// shipping 0x1454b74f0
void UA2HeartCoreComponent::HandleCoreReleased()
{
	if (bLogStateChanges)
	{
		UE_LOG(LogHeartCoreNew, Log, TEXT("HEARTCORE (%s) State Change - OnDisengage - AVAILABLE"), *GetOwner()->GetName());
	}
	SetCoreState(StateAvailable);
	ActiveGrabber = nullptr;
	DetectionTimer = -1.f;
	bPulsing = false;
	if (OwningPawn != nullptr)
	{
		OwningPawn->GetHeartBallProxy()->SetRelativeScale3D(PulseBaseScale);
	}
	SoundComponent->PostAkEvent(StopAllAudioEvent, 0, FOnAkPostEventCallback());
	StopHandHaptic(EControllerHand::Left);
	StopHandHaptic(EControllerHand::Right);
	FTimerManager& TimerManager = GetWorld()->GetTimerManager();
	if (TimerManager.TimerExists(StateTimerHandle))
	{
		TimerManager.ClearTimer(StateTimerHandle);
	}
	StateTimerHandle.Invalidate();
	if (bAudioEngaged)
	{
		bAudioEngaged = false;
		SoundComponent->PostAkEvent(DisengageAudioEvent, 0, FOnAkPostEventCallback());
	}
}

// shipping 0x1454b90f0
void UA2HeartCoreComponent::HandleDetectionDelayElapsed()
{
	if (OwningPawn != nullptr && (SpawnedHeartBall != nullptr || OwningPawn->HeartBall != nullptr) && ExclusionVolumeCount <= 0 && HeartBallSpawner != nullptr)
	{
		HeartBallSpawner->ResetHeartBall_Server(); // 0x14530e460
	}
	if (!bExcluded)
	{
		if (bLogStateChanges)
		{
			UE_LOG(LogHeartCoreNew, Log, TEXT("HEARTCORE (%s) State Change - OnPledge - ACTIVE"), *GetOwner()->GetName());
		}
		SetCoreState(StateActive);
		bAudioEngaged = true;
		SoundComponent->PostAkEvent(StopAllAudioEvent, 0, FOnAkPostEventCallback());
		GetWorld()->GetTimerManager().SetTimer(StateTimerHandle, FTimerDelegate::CreateUObject(this, &UA2HeartCoreComponent::StartPulse), 0.1f, false, -1.f);
	}
}

// 0x1454b9480
void UA2HeartCoreComponent::StartPulse()
{
	bPulsing = true;
	PulseStartTime = (float)GetWorld()->TimeSeconds;
	SoundComponent->PostAkEvent(ReadyPingAudioEvent, 0, FOnAkPostEventCallback());
	GetWorld()->GetTimerManager().SetTimer(StateTimerHandle, FTimerDelegate::CreateUObject(this, &UA2HeartCoreComponent::StartHeartbeat), 0.2f, false, -1.f);
}

// 0x1454b9760
void UA2HeartCoreComponent::StartHeartbeat()
{
	const EControllerHand Hand = ActiveGrabber != nullptr ? (ActiveGrabber->isLeftHand ? EControllerHand::Left : EControllerHand::Right) : EControllerHand::AnyHand;
	StopHandHaptic(Hand);
	SoundComponent->PostAkEvent(ReadyLoopAudioEvent, 0, FOnAkPostEventCallback());
	if (OwningPawn != nullptr && OwningPawn->vrController != nullptr)
	{
		OwningPawn->vrController->PlayHapticEffect(HeartbeatHaptic, Hand, 1.f, true);
	}
}

// shipping 0x1454b9810
void UA2HeartCoreComponent::HandleCorePulled()
{
	bAudioEngaged = false;
	bPulsing = false;
	FTimerManager& TimerManager = GetWorld()->GetTimerManager();
	if (TimerManager.TimerExists(StateTimerHandle))
	{
		TimerManager.ClearTimer(StateTimerHandle);
	}
	StateTimerHandle.Invalidate();
	if (bExcluded)
	{
		return;
	}
	if (ExclusionVolumeCount <= 0)
	{
		FVector SpawnLocation;
		if (ActiveGrabber != nullptr)
		{
			SpawnLocation = ActiveGrabber->isLeftHand ? LeftHandLocation : RightHandLocation; // +0x4C8 / +0x500
		}
		else
		{
			SpawnLocation = GetComponentLocation(); // ComponentToWorld translation +0x1F0
		}
		if (OwningPawn != nullptr)
		{
			OwningPawn->Server_SpawnHeartBall(SpawnLocation); // 0x14534ca40
		}
		if (bLogStateChanges)
		{
			UE_LOG(LogHeartCoreNew, Log, TEXT("HEARTCORE (%s) State Change - OnPull - COMPLETE"), *GetOwner()->GetName());
		}
		SetCoreState(StatePulled);
	}
	if (OwningPawn != nullptr)
	{
		OwningPawn->SetHeartCoreProxyVisible(false); // 0x145504020
		OwningPawn->GetHeartBallProxy()->SetRelativeScale3D(PulseBaseScale);
	}
	SoundComponent->PostAkEvent(StopAllAudioEvent, 0, FOnAkPostEventCallback());
	SoundComponent->PostAkEvent(PullAudioEvent1, 0, FOnAkPostEventCallback());
	SoundComponent->PostAkEvent(PullAudioEvent2, 0, FOnAkPostEventCallback());
}

// shipping 0x1454b8120
void UA2HeartCoreComponent::HandleOuterVolumeEndOverlap(EControllerHand Hand)
{
	if (ExclusionVolumeCount > 0)
	{
		if (bLogStateChanges)
		{
			UE_LOG(LogHeartCoreNew, Log, TEXT("HEARTCORE (%s) State Change - OnOuterVolumeEndOverlap -> AVAILABLE"), *GetOwner()->GetName());
		}
		SetCoreState(StateAvailable);
		return;
	}
	const EControllerHand ActiveHand = ActiveGrabber != nullptr ? (ActiveGrabber->isLeftHand ? EControllerHand::Left : EControllerHand::Right) : EControllerHand::AnyHand;
	bool bRelease = true;
	if (Hand != ActiveHand)
	{
		// the other hand keeps the core engaged while it is still inside the outer volume
		const EControllerHand OtherHand = Hand == EControllerHand::Left ? EControllerHand::Right : (Hand == EControllerHand::Right ? EControllerHand::Left : EControllerHand::AnyHand);
		const bool* OtherInOuter = InOuter.Find(OtherHand); // inlined TMap probe; shipping dereferences the result unchecked
		bRelease = !(OtherInOuter != nullptr && *OtherInOuter);
	}
	else if (CoreState == StateActive)
	{
		HandleCorePulled();
		bRelease = false;
	}
	if (bRelease)
	{
		HandleCoreReleased();
	}
	if (bLogOverlapChanges)
	{
		UE_LOG(LogHeartCoreNew, Log, TEXT("HEARTCORE (%s) Overlap - OnOuterVolumeEndOverlap"), *GetOwner()->GetName());
	}
}

// shipping 0x1454b3c60
bool UA2HeartCoreComponent::IsWithinAngle(const FVector& A, const FVector& B, float AngleDegrees)
{
	const float Dot = (float)(A | B);
	return AngleDegrees >= FMath::Acos(FMath::Clamp(Dot, -1.f, 1.f)) * 57.295776f;
}

// shipping 0x1454b35b0
bool UA2HeartCoreComponent::SphereOverlapsCone(const FVector& Center, float Radius, const FVector& Tip, const FVector& Axis, float AngleDegrees, float Length, const FVector& PlaneNormal)
{
	const FVector Offset = Center - Tip;
	const float Distance = (float)Offset.Size();
	if (Distance > Radius + Length)
	{
		return false;
	}
	const FVector Direction = (Offset - PlaneNormal * (Offset | PlaneNormal)).GetSafeNormal(); // ZeroVector fallback
	if (IsWithinAngle(Axis, Direction, AngleDegrees))
	{
		return true;
	}
	// the sphere's angular radius seen from the tip widens the cone on both sides
	const float SpreadDegrees = FMath::Asin(FMath::Clamp(Radius / Distance, -1.f, 1.f)) * 57.295776f;
	const FVector RotatedA = UKismetMathLibrary::RotateAngleAxis(Direction, SpreadDegrees, PlaneNormal);
	const FVector RotatedB = UKismetMathLibrary::RotateAngleAxis(Direction, -SpreadDegrees, PlaneNormal);
	return IsWithinAngle(Axis, RotatedA, AngleDegrees) || IsWithinAngle(Axis, RotatedB, AngleDegrees);
}

// shipping 0x1454ad960
FVector UA2HeartCoreComponent::GetHandSocketLocation(const UGrabComponent* Grabber) const
{
	static const FName HandRSocket(TEXT("HandRSocket")); // qword_149C5D070
	static const FName HandLSocket(TEXT("HandLSocket")); // qword_149C5CF18
	const FName Socket = Grabber->isLeftHand ? HandLSocket : HandRSocket;
	if (OwningPawn != nullptr && AnimSys != nullptr)
	{
		const APlayerRenderer* Renderer = OwningPawn->GetRenderer();
		// deviation: shipping passes AnimationInstanceId unchecked (-1 before the chassis is applied trips the editor's range checks)
		if (Renderer != nullptr && Renderer->AnimationInstanceId != -1)
		{
			FMatrix SocketMatrix;
			AnimSys->GetSocketMatrix(Renderer->AnimationInstanceId, Socket, 0, SocketMatrix); // 0x145371690, world space
			return SocketMatrix.GetOrigin();
		}
	}
	return FVector::ZeroVector; // FMatrix::Identity row 3
}

// shipping 0x1454adc10
FTransform UA2HeartCoreComponent::GetCoreTransform() const
{
	if (OwningPawn == nullptr)
	{
		return FTransform::Identity;
	}
	const USceneComponent* Root = OwningPawn->GetRootComponent(); // +0x1A8
	const FQuat RootRotation = Root != nullptr ? Root->GetComponentQuat() : FQuat::Identity; // ComponentToWorld rotation +0x1D0
	const FVector Up = RootRotation.RotateVector(FVector::UpVector);

	FMatrix Socket = FMatrix::Identity;
	const APlayerRenderer* Renderer = AnimSys != nullptr ? OwningPawn->GetRenderer() : nullptr;
	if (Renderer != nullptr && Renderer->AnimationInstanceId != -1) // deviation: -1 guard (see GetHandSocketLocation)
	{
		AnimSys->GetSocketMatrix(Renderer->AnimationInstanceId, HeartBallSocket, 0, Socket);
	}
	const FVector SocketY = FVector(Socket.M[1][0], Socket.M[1][1], Socket.M[1][2]).GetSafeNormal();
	const FVector SocketX = FVector(Socket.M[0][0], Socket.M[0][1], Socket.M[0][2]).GetSafeNormal();
	const float YUp = (float)(SocketY | Up);
	const float XUp = (float)(SocketX | Up);
	const FVector AxisY = (SocketY - Up * YUp).GetSafeNormal();
	const FVector AxisX = (SocketX - Up * XUp).GetSafeNormal();

	// lean: forward lean from the socket Y axis dipping below the horizon, sideways lean from the X axis tilt
	const double ForwardDegrees = (float)(FMath::Max(FMath::Asin(FMath::Clamp(-YUp, -1.f, 1.f)), 0.f) * 57.295776f);
	const double SideDegrees = (float)(FMath::Asin(FMath::Clamp(XUp, -1.f, 1.f)) * 57.295776f);
	const double ForwardAlpha = FMath::Clamp(FMath::GetRangePct(0.0, (double)LeanForwardAngle, ForwardDegrees), 0.0, 1.0);
	const double SideAlpha = FMath::Clamp(FMath::GetRangePct((double)-LeanSidewaysAngle, (double)LeanSidewaysAngle, SideDegrees), 0.0, 1.0);
	const double Side = SideAlpha + SideAlpha - 1.0;
	const FVector ForwardBlend = OriginOffsetDefault + (OriginOffsetLeanForward - OriginOffsetDefault) * ForwardAlpha;
	const FVector Offset = ForwardBlend + (OriginOffsetLeanSideways - ForwardBlend) * Side;

	const FVector Origin = Socket.GetOrigin() - AxisX * Offset.X + AxisY * Offset.Y + Up * Offset.Z;
	const FMatrix Core(FPlane(AxisX, 0.0), FPlane(AxisY, 0.0), FPlane(Up, 0.0), FPlane(Origin, 1.0));
	return UKismetMathLibrary::Conv_MatrixToTransform(Core);
}

// shipping 0x1454a2a90
void UA2HeartCoreComponent::UpdateHand(const FVector& HandLocation, EControllerHand Hand, const FVector& PalmNormal, bool& OutAligned)
{
	const FTransform Core = GetCoreTransform();
	const FVector OuterCenter = Core.TransformPosition(OuterSphereOriginOffset); // +0x390
	const float OuterDistance = (float)(HandLocation - OuterCenter).Size();
	const bool bInOuter = !(OuterDistance > (OuterSphereRadius + MinTouchDistance) + HandRadius); // +0x4E8, +0x4E4, +0x2D8
	InOuter.FindChecked(Hand) = bInOuter;
	if (InOuter.FindChecked(Hand) != OldInOuter.FindChecked(Hand))
	{
		if (bLogOverlapChanges)
		{
			if (bInOuter)
			{
				UE_LOG(LogHeartCoreNew, Log, TEXT("HEARTCORE (%s) Overlap - CheckOverlaps:OnOuterVolumeBeginOverlap - %s hand in OuterVolume"), HeartCoreHandName(Hand), *GetOwner()->GetName());
			}
			else
			{
				UE_LOG(LogHeartCoreNew, Log, TEXT("HEARTCORE (%s) Overlap - CheckOverlaps:OnOuterVolumeEndOverlap - %s hand NOT in OuterVolume"), HeartCoreHandName(Hand), *GetOwner()->GetName());
			}
		}
		if (!bInOuter)
		{
			HandleOuterVolumeEndOverlap(Hand);
		}
	}
	OldInOuter.FindChecked(Hand) = InOuter.FindChecked(Hand);

	const FQuat CoreRotation = Core.GetRotation();
	const FVector CoreY = CoreRotation.RotateVector(FVector(0.0, 1.0, 0.0));
	OutAligned = IsWithinAngle(CoreY, PalmNormal, PalmAlignmentAngle); // +0x4E0
	bool bInInner = false;
	if (OutAligned)
	{
		const FVector CoreUp = CoreRotation.RotateVector(FVector(0.0, 0.0, 1.0));      // 0x1454ae540
		const FVector ConeAxis = -CoreY;                                                // 0x1454ae750
		const FVector ConeTip = Core.TransformPosition(InnerConeOriginOffset) + CoreY * (double)InnerConeLength; // 0x1454ae8e0
		const FVector CoreSide = -CoreRotation.RotateVector(FVector(1.0, 0.0, 0.0));   // 0x1454ada80
		const bool bInWidth = SphereOverlapsCone(HandLocation, HandRadius, ConeTip, ConeAxis, InnerConeWidthAngle, InnerConeLength, CoreUp);
		bInInner = bInWidth && SphereOverlapsCone(HandLocation, HandRadius, ConeTip, ConeAxis, InnerConeHeightAngle, InnerConeLength, CoreSide);
	}
	InInner.FindChecked(Hand) = bInInner;
	if (InInner.FindChecked(Hand) != OldInInner.FindChecked(Hand))
	{
		if (bInInner)
		{
			if (bLogOverlapChanges)
			{
				UE_LOG(LogHeartCoreNew, Log, TEXT("HEARTCORE (%s) Overlap - CheckOverlaps:OnInnerVolumeBeginOverlap - %s hand in InnerVolume"), HeartCoreHandName(Hand), *GetOwner()->GetName());
			}
			if (*A2ConfigValuePtr<const bool>(UA2Config::GetConfigValues(this), A2ConfigKeys::enableHeartBall) && ExclusionVolumeCount <= 0)
			{
				if (OwningPawn != nullptr)
				{
					if (DetectionTimer <= 0.f)
					{
						DetectionTimer = DetectionDelay;
					}
					if (!bExcluded)
					{
						if (OwningPawn->vrController != nullptr)
						{
							OwningPawn->vrController->PlayHapticEffect(CoreOnHaptic, Hand, 1.f, true); // +0x530, looping
						}
						if (Hand == EControllerHand::Left)
						{
							bLeftCoreHapticPlaying = true;
						}
						else if (Hand == EControllerHand::Right)
						{
							bRightCoreHapticPlaying = true;
						}
					}
				}
				if (bLogOverlapChanges)
				{
					UE_LOG(LogHeartCoreNew, Log, TEXT("HEARTCORE (%s) Overlap - OnInnerVolumeBeginOverlap"), *GetOwner()->GetName());
				}
			}
		}
		else
		{
			if (bLogOverlapChanges)
			{
				UE_LOG(LogHeartCoreNew, Log, TEXT("HEARTCORE (%s) Overlap - CheckOverlaps:OnInnerVolumeEndOverlap - %s hand NOT in InnerVolume"), HeartCoreHandName(Hand), *GetOwner()->GetName());
			}
			if (ExclusionVolumeCount <= 0)
			{
				const EControllerHand ActiveHand = ActiveGrabber != nullptr ? (ActiveGrabber->isLeftHand ? EControllerHand::Left : EControllerHand::Right) : EControllerHand::AnyHand;
				if (Hand == ActiveHand && CoreState != StateActive)
				{
					DetectionTimer = -1.f;
				}
				if (bLogOverlapChanges)
				{
					UE_LOG(LogHeartCoreNew, Log, TEXT("HEARTCORE (%s) Overlap - OnInnerVolumeEndOverlap"), *GetOwner()->GetName());
				}
				bool* HapticPlaying = Hand == EControllerHand::Left ? &bLeftCoreHapticPlaying : (Hand == EControllerHand::Right ? &bRightCoreHapticPlaying : nullptr);
				if (HapticPlaying != nullptr && *HapticPlaying)
				{
					*HapticPlaying = false;
					StopHandHaptic(Hand);
				}
			}
			else
			{
				DetectionTimer = -1.f;
			}
		}
	}
	OldInInner.FindChecked(Hand) = InInner.FindChecked(Hand);
}

// shipping 0x1454b0ab0 (rcx = pawn HeartCoreComponent +0x11B0 unchecked, rdx = pawn HeartBall +0x1E60)
void UA2HeartCoreComponent::HandleHeartBallSpawned(ADiscEntity* Ball)
{
	if (Ball == nullptr)
	{
		return;
	}
	SpawnedHeartBall = Ball; // +0x280
	if (ActiveGrabber != nullptr && Ball->NewGrabbableComponent != nullptr) // +0x230, ball +0x4E0
	{
		ActiveGrabber->GrabOrSwap(Ball->NewGrabbableComponent); // tail jump 0x1454abe20
	}
}

// shipping 0x1454ba620
void UA2HeartCoreComponent::HandleHeartBallReset()
{
	if (bExcluded)
	{
		return;
	}
	if (OwningPawn != nullptr)
	{
		OwningPawn->SetHeartCoreProxyVisible(true); // 0x145504020
		ADiscEntity* Ball = SpawnedHeartBall != nullptr ? SpawnedHeartBall.Get() : OwningPawn->HeartBall.Get();
		if (Ball != nullptr)
		{
			Ball->ResetHeartBall(); // 0x145316740 (ProcessEvent NAME_ResetHeartBall)
		}
	}
	SoundComponent->PostAkEvent(ResetAudioEvent, 0, FOnAkPostEventCallback());
}
