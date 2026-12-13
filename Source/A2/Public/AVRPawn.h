// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "AA2ToolBase.h"
#include "Engine/HitResult.h"
#include "Engine/NetSerialization.h"
#include "Engine/TimerHandle.h"
#include "GameFramework/Pawn.h"
#include "GameplayTagContainer.h"
#include "InputCoreTypes.h"
#include "Layout/WidgetPath.h"
#include "SandboxEngineTypes.h"
#include "UImGuiDebuggable.h"
#include "ULuauPlugin.h"
#include "UObject/NoExportTypes.h"
#include "UTicketHolder.h"
#include "NetVarRef.h"
#include "AVRPawn.generated.h"

class AA2ToolBase;
class AActor;
class AArenaSignUpDrone;
class ABallSimManager;
class AController;
class ADiscEntity;
class AModuleSlot;
class APartyBoxActor;
class APawn;
class APlayerController;
class APlayerRenderer;
class ATeamChangeActor;
class ATicketManager;
class AVRPlayerController;
class UA2GravityComponent;
class UA2HeartCoreComponent;
class UA2LODComponent;
class UA2OutOfBoundsComponent;
class UA2PlayerEntity;
class UA2PlayerQuestComponent;
class UA2SoundComponent;
class UAkAudioEvent;
class UAkRtpc;
class UAxHeadlessClientController;
class UBallSpawnerComponent;
class UBasicBoostComponent;
class UCurveFloat;
class UGrabComponent;
class UGrabbableComponent;
class UGrabbableSocketComponent;
class UHapticFeedbackEffect_Base;
class ULuauVM;
class UNetEventsBridge;
class UNetVarsBridge;
class UObject;
class UPhysicalMaterial;
class UPrimitiveComponent;
class USceneComponent;
class USphereComponent;
class UStaticMeshComponent;
class UWidgetInteractionComponent;
class UWorld;
class UA2PhysicsSync;

/** Non-reflected size-limited float sample history used by AVRPawn (shipping layout {int32 MaxSamples; TArray<float> Samples}). */
struct FA2PawnFloatSampleHistory
{
	int32 MaxSamples = 0;
	TArray<float> Samples;
};

/**
 * Non-reflected per-hand contact state (shipping 0x280 bytes per hand at AVRPawn +0x1288 (left) / +0x1508 (right);
 * AVRPawn::HandContacts[2], index 0 = left). Reset by ResetHandCollisions (0x145501900). Written by UpdateHandContact
 * 0x1454EEA60 (Hit/bColliding/PreviousHit/slide flags), UpdateHandContactState 0x14550C020 and loop 1 of 0x1454F7FC0.
 * Offsets binary-verified (handoffs\native_struct_layouts.md); static_asserts in AVRPawn.cpp (Game layout).
 */
struct FA2PawnHandContactState
{
	FHitResult Hit;                          // +0x000
	FHitResult PreviousHit;                  // +0x0F8 (the hand sweep's secondary hit: 0x1454EEA60 stores its 3rd argument here)
	bool bColliding = false;                 // +0x1F0 (Hit.Time < 1; -> FReplicatedFrequentData left/rightColliding)
	bool bSliding = false;                   // +0x1F1 (-> left/rightSliding)
	bool bSlidePaddling = false;             // +0x1F2 (-> left/rightSlidePaddling when bColliding)
	bool bCarving = false;                   // +0x1F3 (passed to the renderer's carving RTPC setter 0x145440A40)
	float CarvingTurnForce = 0.f;            // +0x1F4 (passed to 0x145440A40)
	double Qword1F8 = 0.0;                   // +0x1F8 (World->TimeSeconds when carving started; 0x14550C020)
	uint8 Pad200[0x8] = {};                  // +0x200 (not read by any reconstructed function)
	FVector GrabResetVector = FVector::ZeroVector; // +0x208 (was AVRPawn::Left/RightGrabResetVector +0x1490/+0x1710)
	bool bGrabResetPending = false;          // +0x220 (was AVRPawn::bLeft/bRightGrabResetPending +0x14A8/+0x1728)
	uint8 Pad221[0x7] = {};                  // +0x221
	FVector Vector228 = FVector::ZeroVector; // +0x228 (hand sweep velocity (HandTarget - collision location) / dt; loop 1 of 0x1454F7FC0)
	float ContactTime = 0.f;                 // +0x240 (was Int240; loop 3 of 0x1454F7FC0 adds dt while colliding, zeroes it when free)
	uint8 Pad244[0x4] = {};                  // +0x244
	FVector LastFreeHandLocation = FVector::ZeroVector; // +0x248 (loop 3: GetHandCollisionTransform(Hand, false) translation while not colliding)
	FVector Vector260 = FVector::ZeroVector; // +0x260
	float Float278 = 0.f;                    // +0x278 (sliding friction strength; loop-3 solver of 0x1454F7FC0; slide brake when bSliding && > 5000)
	float HapticCorrectionSpeed = 0.f;       // +0x27C (was Pad27C; 0x1454FC780 averages the hand correction speed with this previous raw value)
};

/**
 * Non-reflected per-hand auxiliary state (shipping 0x98 bytes per hand at AVRPawn +0x18D0 (left) / +0x1968 (right);
 * AVRPawn::HandAux[2], index 0 = left). FloatHistory (+0x58) was AVRPawn::FloatHistoryA/B (+0x1928/+0x19C0).
 */
struct FA2PawnHandAuxState
{
	bool Byte00 = false;                     // +0x00
	uint8 Pad01[0x27] = {};                  // +0x01
	uint64 Qword28 = 0;                      // +0x28
	uint64 Qword30 = 0;                      // +0x30
	int32 Int38 = 0;                         // +0x38
	uint8 Pad3C[0x4] = {};                   // +0x3C
	uint64 Qword40 = 0;                      // +0x40
	uint64 Qword48 = 0;                      // +0x48
	uint64 Qword50 = 0;                      // +0x50
	FA2PawnFloatSampleHistory FloatHistory;  // +0x58 (BeginPlay refills with 7 zeros)
	int32 Int70 = 0;                         // +0x70
	uint8 Pad74[0x4] = {};                   // +0x74
	FVector Vector78 = FVector::ZeroVector;  // +0x78
	bool Byte90 = false;                     // +0x90
	uint8 Pad91[0x7] = {};                   // +0x91
};

/**
 * Non-reflected per-hand surface tuning (shipping 0x24 bytes per hand at AVRPawn +0x1AE8 (left) / +0x1B0C (right)),
 * rebuilt every hand-collision update by BuildHandSurfaceStates 0x14550C530 from UA2Config values, grip and grab state.
 */
struct FA2PawnHandSurfaceState
{
	bool bEasyPaddleSpeedGain = false;       // +0x00 (*CfgEnableEasyPaddleSpeedGain; push-off gate, paddle factor 0.3 instead of 0.4)
	float NoSlideImpactAngle = 0.f;          // +0x04 (degrees; *CfgHandsNoSlideImpactAngle, 45 with grab friction)
	float FrictionStrength = 0.f;            // +0x08 (*CfgSlidingFrictionStrength, 6600 with grab friction)
	bool Byte0C = false;                     // +0x0C
	bool Byte0D = false;                     // +0x0D
	bool Byte0E = false;                     // +0x0E (blocks the paddle-release push-off)
	float MinVelForSlide = 0.f;              // +0x10 (*CfgMinVelForSlide)
	bool bGrabFriction = false;              // +0x14
	bool bMagnetHand = false;                // +0x15 (grip held, grabber empty, *CfgEnableMagnetHands)
	float Float18 = 1.f;                     // +0x18 (0.5 with the palm collision offset; < 1 enables push-off)
	float Float1C = 1.f;                     // +0x1C
	bool bPalmCollision = false;             // +0x20 (*CfgEnablePalmCollisionOffset or 0x149C5D260)
	bool Byte21 = true;                      // +0x21
};

/**
 * Non-reflected per-hand state of the MANUAL_HAND_PUSH reorientation (shipping 0x20 bytes per hand at AVRPawn +0x1CC0 (left) / +0x1CE0
 * (right); AVRPawn::HandReorientStates[2]). Read and written only by 0x14550BC40 (UpdateRotation). Ctor 0x1454d9095..: 0 / ZeroVector.
 */
struct FA2PawnHandReorientState
{
	float LingerTimer = 0.f;                              // +0x00 (reset to FHandReorientationParams::LingerTime while the hand pushes)
	FVector PreviousHandDirection = FVector::ZeroVector;  // +0x08 (normalized State hand location of the previous update)
};

/**
 * Non-reflected 0x40-byte velocity sampler ring (AVRPawn +0x720 / +0x760 and 6 more). Member defaults = the AVRPawn ctor's
 * inline stores (0x1454d7bee..), Init 0x1454B12C0, writer AddSample 0x1454D1D90, reader GetAverage 0x1454ABFD0.
 */
struct FA2PawnVelocitySample
{
	FVector Value = FVector::ZeroVector;     // +0x00 (velocity: position delta / dt)
	float Time = 0.f;                        // +0x18
	float DeltaTime = 0.f;                   // +0x1C
};
struct FA2PawnVelocitySampler
{
	int32 Head = 0;                          // +0x00 (ring index of the next write)
	uint8 Pad04[0x4] = {};                   // +0x04
	int64 LastFrame = -1;                    // +0x08 (GFrameCounter of the last AddSample)
	FVector LastPosition = FVector::ZeroVector; // +0x10
	float CurrentTime = -1.f;                // +0x28
	int32 Count = 10;                        // +0x2C (ring capacity)
	TArray<FA2PawnVelocitySample> Samples;   // +0x30

	/** shipping 0x1454B12C0: Count = InCount; LastPosition = 0; Samples = InCount x {0, Time -1, DeltaTime 1/90}. */
	void Init(int32 InCount);
	/** shipping 0x1454D1D90: records (Position - LastPosition) / DeltaSeconds; a second call in the same frame adds to the last sample. */
	void AddSample(float DeltaSeconds, float Time, const FVector& Position);
	/** shipping 0x1454ABFD0: average of the samples newer than CurrentTime - Window (zero when none). */
	FVector GetAverage(float Window) const;
	/** shipping 0x1454AF330 (5 callers, name inferred): the newest sample's value (ring index Head - 1, wrapping to Count - 1). */
	FVector GetLatest() const;
	/** shipping 0x1454AC0E0: time-weighted average over the last Window seconds (the ball sim inputs use 1/45 s). */
	FVector GetTimeWeightedAverage(float Window) const;
};

// shipping size 0x2080
UCLASS(Blueprintable, BlueprintType, Config=Game)
class A2_API AVRPawn : public APawn, public ILuauPlugin, public IImGuiDebuggable, public ITicketHolder
{
	GENERATED_BODY()
	friend class ABallSimManager; // ball sim frame step (ABallSimManagerSimulate.cpp) reads and writes the movement / ownership state
	friend class UA2OutOfBoundsComponent; // HandleOutOfBoundsRecovery (0x1453F7EF0) uses GetFragmentHeadTransWorld (0x1454EA210)
	friend class UA2ToolSpawnerComponent; // the tick helper 0x1454a3730 reads the fragment hand transforms (0x1454EA890 / 0x1454EC050)

public:
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FA2OnSettingsAndSafetyUpdated, const FA2SettingsAndSafety&, NewSettingsAndSafety);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FA2OnCosmeticUpdateDelegate);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FTicketAction);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_FourParams(FDelegateTriggerAction, AVRPawn*, OwnerPawn, UGrabComponent*, Grabber, bool, ActionState, EControllerHand, Hand);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FDelegateGripAction, AVRPawn*, OwnerPawn, UGrabComponent*, Grabber, bool, ActionState);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FSoundEvent, bool, isLeftHand);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FInitialPlayerEnteredArenaDelegate, const FString&, SlotID);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FLaserStateUpdatedForBlueprintDelegate);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FDelegateBeforeDestroy);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FDelegateHighFiveTwoParams, const FVector&, worldPos, float, speed);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FLastPlayerLeftArenaDelegate, const FString&, SlotID);
	UPROPERTY()
	bool bHasAlreadyBeenTeleportedToOverriddenSpawn = false; // 0x0350
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<USphereComponent> rootCollision; // 0x05D8
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<USceneComponent> headLocal; // 0x05E0
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<USceneComponent> LeftHandLocal; // 0x05E8
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<USceneComponent> RightHandLocal; // 0x05F0
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<USphereComponent> rightHandCollision; // 0x05F8
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<USphereComponent> leftHandCollision; // 0x0600
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<USphereComponent> RightUICollision; // 0x0608
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<USphereComponent> LeftUICollision; // 0x0610
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<USphereComponent> RightUIHoverCollision; // 0x0618
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<USphereComponent> LeftUIHoverCollision; // 0x0620
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool LeftUITouchingBufferEnabled = false; // 0x0628
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float LeftUITouchingBufferMaxDistanceOut = 0.f; // 0x062C
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float LeftUITouchingBufferMaxDistanceIn = 0.f; // 0x0630
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FVector LeftUITouchingPlaneNormal; // 0x0638
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FVector LeftUITouchingPlanePoint; // 0x0650
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool RightUITouchingBufferEnabled = false; // 0x0688
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float RightUITouchingBufferMaxDistanceOut = 0.f; // 0x068C
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float RightUITouchingBufferMaxDistanceIn = 0.f; // 0x0690
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FVector RightUITouchingPlaneNormal; // 0x0698
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FVector RightUITouchingPlanePoint; // 0x06B0
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool bTouchUIClickOnOverlap = false; // 0x06E8
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float TouchUIBufferCancelDistance = 0.f; // 0x06EC
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> TouchUISoundOnPress; // 0x06F0
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> TouchUISoundOnRelease; // 0x06F8
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> TouchUISoundOnClick; // 0x0700
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<USphereComponent> regrabHeadCollision; // 0x0708
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UGrabComponent> LeftGrabber; // 0x0710
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UGrabComponent> RightGrabber; // 0x0718
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UGrabbableComponent> regrabGrabbableComponent; // 0x0920
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UA2PlayerEntity> entity; // 0x0928
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UA2GravityComponent> GravityComponent; // 0x0930
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UWidgetInteractionComponent> WidgetInteractionComponent; // 0x0938
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UWidgetInteractionComponent> WidgetInteractionComponentL; // 0x0940
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UWidgetInteractionComponent> WidgetInteractionComponentR; // 0x0948
	UPROPERTY()
	bool bWasRInteractorOnWidget = false; // 0x0950
	UPROPERTY()
	bool bWasLInteractorOnWidget = false; // 0x0951
	UPROPERTY()
	bool bEnableTouchUI = false; // 0x0952
	UPROPERTY()
	FTimerHandle TouchUIDoubleClickDelayTimerL; // 0x0958
	UPROPERTY()
	FTimerHandle TouchUIDoubleClickDelayTimerR; // 0x0960
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<USceneComponent> InteractionCursorRoot; // 0x0968
	UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UA2LODComponent> LODComponent; // 0x0970
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> StartPlayerSlideRechargeLoop; // 0x0978
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> StopPlayerSlideRechargeLoop; // 0x0980
	UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UA2SoundComponent> LeftHandRechargeSoundAK; // 0x0990
	UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UA2SoundComponent> RightHandRechargeSoundAK; // 0x0998
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float originalSmallThrusterBeginStrength = 0.f; // 0x09B4
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float chargeBoostHapticFactor = 0.f; // 0x09E8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TEnumAsByte<ERotationMode> defaultRotationMode; // 0x0A18
	UPROPERTY(VisibleAnywhere, Category="A2")
	TEnumAsByte<ERotationMode> rotationMode; // 0x0A19
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float smoothTurnSpeed = 0.f; // 0x0A1C
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float SmoothQuatTurnSpeed = 0.f; // 0x0A20
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float ReorientTurnSpeedDampener = 0.f; // 0x0A24
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="A2")
	float manualReorientScale = 0.f; // 0x0A28
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float smoothReorientationSpeed = 0.f; // 0x0A2C
	UPROPERTY(EditDefaultsOnly, Category="A2")
	FHandReorientationParams HandReorientationParams; // 0x0A30
	UPROPERTY(VisibleAnywhere, Category="A2")
	bool bInTransitionZone = false; // 0x0A4C
	UPROPERTY(EditDefaultsOnly, Category="A2")
	bool enableHandCollision = false; // 0x0A60
	UPROPERTY(EditDefaultsOnly, Category="A2")
	bool EnableThrustersIgnoreVertical = false; // 0x0AA8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	bool bEnableSoccerChin = false; // 0x0AB9
	UPROPERTY(EditDefaultsOnly, Category="A2")
	int32 grabBoostMaxCharges = 0; // 0x0AC4
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UCurveFloat> grabBoostVelCurve; // 0x0AD0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UCurveFloat> clampPushOffGainedSpeedCurve; // 0x0AD8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UCurveFloat> clampPushOffBaseSpeedCurve; // 0x0AE0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float grabBoostHandVelForActive = 0.f; // 0x0AE8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float grabBoostVelClamp = 0.f; // 0x0B0C
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float grabBoostLoseForwardVel = 0.f; // 0x0B10
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float grabBoostDrainImpulsedStrengthRate = 0.f; // 0x0B50
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float grabBoostClampIncrease = 0.f; // 0x0B54
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float grabBoostSpeedLimit = 0.f; // 0x0B58
	UPROPERTY(EditDefaultsOnly, Category="A2")
	bool enableGrabBoost = false; // 0x0B5C
	UPROPERTY(BlueprintReadOnly, Transient, Category="A2")
	bool bDoDebugMovement = false; // 0x0C40
	UPROPERTY(EditAnywhere, Category="A2")
	float FrictionClimbFrictionStrength = 0.f; // 0x0CF8
	UPROPERTY(EditAnywhere, Category="A2")
	float FrictionClimbGripFrictionStrength = 0.f; // 0x0CFC
	UPROPERTY(EditAnywhere, Category="A2")
	float StrongFrictionClimbImpactSurfaceAngleThreshold = 0.f; // 0x0D00
	UPROPERTY(EditAnywhere, Category="A2")
	float WeakFrictionClimbImpactSurfaceAngleThreshold = 0.f; // 0x0D04
	UPROPERTY(EditAnywhere, Category="A2")
	float FrictionClimbTimeLimitStrong = 0.f; // 0x0D08
	UPROPERTY(EditAnywhere, Category="A2")
	float FrictionClimbTimeLimitWeakening = 0.f; // 0x0D0C
	UPROPERTY(EditAnywhere, Category="A2")
	float FrictionClimbSlipDuration = 0.f; // 0x0D14
	UPROPERTY()
	TObjectPtr<UCurveFloat> PushOffSpeedCurve; // 0x0D20
	UPROPERTY()
	float waitTime = 0.f; // 0x0D30
	UPROPERTY()
	float waitRequestTime = 0.f; // 0x0D34
	UPROPERTY()
	float waitCheckTime = 0.f; // 0x0D38
	UPROPERTY()
	double timeBeganClimbing = 0.0; // 0x0D40
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	bool shouldClampSpeedOnGrabbed = false; // 0x0D48
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	float clampSpeedOnGrabbed = 0.f; // 0x0D4C
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UCurveFloat> regrabPushoffSpeedCurve; // 0x0D50
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float highFiveMinSpeed = 0.f; // 0x0D7C
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float highFiveMaxEffectSpeed = 0.f; // 0x0D80
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float highFiveDelay = 0.f; // 0x0D8C
	UPROPERTY(VisibleAnywhere, BlueprintAssignable, BlueprintCallable, Category="A2")
	FDelegateHighFiveTwoParams OnHighFive; // 0x0D90
	UPROPERTY(BlueprintAssignable, BlueprintCallable)
	FDelegateBeforeDestroy OnBeforeDestroy; // 0x0DA0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UHapticFeedbackEffect_Base> hapticGeneric; // 0x0DB0
	UPROPERTY()
	TObjectPtr<AVRPawn> lastMomentumTransferPlayer; // 0x0E88
	UPROPERTY(Instanced)
	TObjectPtr<UGrabComponent> CurrentClimber; // 0x0F20
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UNetVarsBridge> netVarsBridge; // 0x0F28
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UNetEventsBridge> netEventsBridge; // 0x0F30
	UPROPERTY()
	FSafeMoveUtil safeMoveUtil; // 0x0FB8
	UPROPERTY()
	FSafeMoveUtil leftHandMoveUtil; // 0x0FD0
	UPROPERTY()
	FSafeMoveUtil rightHandMoveUtil; // 0x0FE8
	UPROPERTY()
	FReplicatedFrequentData LocalFreqData; // 0x1000
	UPROPERTY(Transient)
	TObjectPtr<AActor> leftGrabbedActor; // 0x1110
	UPROPERTY(Transient)
	TObjectPtr<AActor> rightGrabbedActor; // 0x1118
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing=OnRep_StoredName, Category="A2")
	FString storedName; // 0x1150
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing=OnRep_StoredNameDecoration, Category="A2")
	FString storedNameDecoration; // 0x1160
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString storedNameDecorated; // 0x1170
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString OldSavedPlayerName; // 0x1180
	UPROPERTY(BlueprintAssignable)
	FLaserStateUpdatedForBlueprintDelegate FLaserStateUpdatedForBlueprint; // 0x1190
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing=OnRep_LasersActive, Category="A2")
	bool rightLaserActive = false; // 0x11A0
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing=OnRep_LasersActive, Category="A2")
	bool leftLaserActive = false; // 0x11A1
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UBallSpawnerComponent> heartBallSpawner; // 0x11A8
	UPROPERTY(VisibleAnywhere, Instanced, Category="A2")
	TObjectPtr<UA2HeartCoreComponent> HeartCoreComponent; // 0x11B0
	UPROPERTY(VisibleAnywhere, Instanced, Category="A2")
	TObjectPtr<UA2SoundComponent> HeartCoreSoundComponent; // 0x11B8
	UPROPERTY(BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UA2SoundComponent> ambientSoundComponent; // 0x11C0
	UPROPERTY(BlueprintReadOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> playAmbienceSoundEvent; // 0x11C8
	UPROPERTY(BlueprintReadOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> playUIGripBrokenEvent; // 0x11D0
	UPROPERTY(BlueprintReadOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> playSFXGripBrokenEvent; // 0x11D8
	UPROPERTY()
	TObjectPtr<ATicketManager> CurrentTicketManager; // 0x1208
	UPROPERTY()
	TObjectPtr<ADiscEntity> currentDiscEntity; // 0x1210
	UPROPERTY()
	TArray<TObjectPtr<AVRPawn>> playersToPredict; // 0x1218
	UPROPERTY(BlueprintAssignable, Category="A2")
	FInitialPlayerEnteredArenaDelegate InitialPlayerEnteredArena; // 0x1230
	UPROPERTY(BlueprintAssignable, Category="A2")
	FInitialPlayerEnteredArenaDelegate LastPlayerLeftArena; // 0x1240
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UCurveFloat> PropHitHandSpeedRestitutionCurve; // 0x18C0
	UPROPERTY()
	TWeakObjectPtr<UGrabbableComponent> lastGrabbablePropWhacked; // 0x18C8
	UPROPERTY()
	TObjectPtr<ABallSimManager> BallSimManager; // 0x1B38
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TSubclassOf<AActor> discInteractionDebugClass; // 0x1BC8
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UBasicBoostComponent> BoostComponent; // 0x1BE0
	UPROPERTY(BlueprintAssignable, Category="A2")
	FSoundEvent gripBroken; // 0x1BE8
	UPROPERTY(VisibleAnywhere, BlueprintAssignable, BlueprintCallable, Category="A2")
	FDelegateGripAction OnGripAction; // 0x1BF8
	UPROPERTY(VisibleAnywhere, BlueprintAssignable, BlueprintCallable, Category="A2")
	FDelegateTriggerAction OnTriggerAction; // 0x1C08
	UPROPERTY(Instanced)
	TObjectPtr<UBallSpawnerComponent> PersonalBallSpawner; // 0x1C18
	UPROPERTY()
	bool bQueuedToUpdateRotationMode = false; // 0x1C20
	UPROPERTY()
	TEnumAsByte<ERotationMode> QueuedRotationMode; // 0x1C21
	UPROPERTY(BlueprintReadOnly, Replicated, Category="A2")
	uint8 PlayerIndex = 0; // 0x1C22
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Replicated, Category="A2")
	TObjectPtr<APlayerController> OwningController; // 0x1C28
	UPROPERTY()
	TObjectPtr<AVRPlayerController> vrController; // 0x1C30
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TSubclassOf<ADiscEntity> TestBallType; // 0x1D08
	UPROPERTY()
	TObjectPtr<UAxHeadlessClientController> HeadlessClientController; // 0x1D10
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Replicated, Category="A2")
	TObjectPtr<AModuleSlot> GameModeSlot; // 0x1D18
	UPROPERTY(BlueprintAssignable, Category="A2")
	FTicketAction TicketCheckFailure; // 0x1D20
	UPROPERTY(BlueprintAssignable, Category="A2")
	FTicketAction TicketGiveSuccess; // 0x1D30
	UPROPERTY(BlueprintAssignable, Category="A2")
	FTicketAction TicketGiveFailure; // 0x1D40
	UPROPERTY(BlueprintAssignable, Category="A2")
	FTicketAction QueueReady; // 0x1D50
	UPROPERTY(BlueprintReadWrite, Category="A2")
	bool notifiedQueueReady = false; // 0x1D60
	UPROPERTY(BlueprintReadWrite, Category="A2")
	bool bWasWaiting = false; // 0x1D61
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="A2")
	TArray<TObjectPtr<ATeamChangeActor>> TeamChangeComponents; // 0x1D68
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Replicated, Category="A2")
	FString SlotID; // 0x1D80
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Replicated, Category="A2")
	int32 PawnCurrentTicket = 0; // 0x1D90
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	FCosmeticData CosmeticData; // 0x1D98
	UPROPERTY(BlueprintAssignable)
	FA2OnCosmeticUpdateDelegate OnClientCosmeticsCustomizationUpdated; // 0x1E48
	UPROPERTY(EditAnywhere, Category="A2")
	bool bRandomizeColors = false; // 0x1E58
	UPROPERTY(EditAnywhere, Category="A2")
	bool bRandomizeLogoAtlas = false; // 0x1E59
	UPROPERTY(EditAnywhere, Category="A2")
	bool bRandomizeMaskAtlas = false; // 0x1E5A
	UPROPERTY(Transient)
	TObjectPtr<ADiscEntity> HeartBall; // 0x1E60
	UPROPERTY(ReplicatedUsing=OnRep_HeartCoreProxyVisibility)
	bool bHeartCoreProxyVisible = false; // 0x1E68
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UA2PlayerQuestComponent> PlayerQuestComponent; // 0x1E70
	UPROPERTY(BlueprintAssignable)
	FA2OnSettingsAndSafetyUpdated OnSettingsAndSafetyUpdated; // 0x1E78
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Transient, Category="A2")
	FA2SettingsAndSafety SettingsAndSafetyData; // 0x1E88
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkRtpc> AnnouncerVolumeRTPC; // 0x1EA0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkRtpc> MusicVolumeRTPC; // 0x1EA8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkRtpc> SoundEffectsVolumeRTPC; // 0x1EB0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkRtpc> VOIPVolumeRTPC; // 0x1EB8
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	FA2VisualEffectsSpeedLinesProperties SpeedLinesProperties; // 0x1EE0
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UA2OutOfBoundsComponent> OutOfBoundsComponent; // 0x1F90
	UPROPERTY(BlueprintAssignable)
	FA2OnRefreshOnlineInventoryComplete OnRefreshOnlineInventoryComplete; // 0x1F98
	UPROPERTY(BlueprintAssignable)
	FA2OnInventoryChanged OnChanged; // 0x1FA8
	UPROPERTY(BlueprintAssignable)
	FA2OnInventoryItemAdded OnItemAdded; // 0x1FB8
	UPROPERTY(BlueprintAssignable)
	FA2OnInventoryItemChanged OnItemChanged; // 0x1FC8
	UPROPERTY(BlueprintAssignable)
	FA2OnInventoryItemRemoved OnItemRemoved; // 0x1FD8
	UPROPERTY()
	FA2ItemCatalog ItemCatalog; // 0x1FE8
	UPROPERTY()
	FA2ItemSlots ItemSlots; // 0x2038
	UPROPERTY(ReplicatedUsing=OnRep_VivoxParticipantID)
	FString VivoxParticipantID; // 0x2048

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UFUNCTION(BlueprintCallable, Category="A2")
	void AddImpulse(const FVector& move, bool bAddToPushOffMomentum); // thunk 0x14534d450
	UFUNCTION(BlueprintCallable, Category="A2")
	int32 AddItemToInventoryByGameplayTag(EA2ItemType InItemType, const FGameplayTag& InGameplayTag); // thunk 0x14534d540
	UFUNCTION(BlueprintCallable, Category="A2")
	int32 AddItemToInventoryById(FName InItemId); // thunk 0x14534d610
	UFUNCTION(BlueprintCallable, Category="A2")
	void AddTicketSystemCooldown(float seconds); // thunk 0x14534d6b0
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void ArenaSignUpReadyAlert();
	UFUNCTION(BlueprintCallable, Category="A2")
	void AttemptTakeOwnershipProp(AActor* actor, AActor* previousOwner, double lastSeenTimestamp, bool isHolding, bool isLeftHandHolding); // thunk 0x14534d730
	UFUNCTION()
	static void BindLuauClasses(ULuauVM* luauVM, UWorld* world); // thunk 0x14534d980
	UFUNCTION(NetMulticast, Unreliable)
	void BroadcastHighFive(const FVector& position, float relativeSpeed) const; // thunk 0x14534db40
	UFUNCTION(BlueprintCallable, Category="A2")
	void ChangeCollisionType(FName newType); // thunk 0x14534dc10
	UFUNCTION(BlueprintCallable, Category="A2")
	void ClearTeam(); // thunk 0x14534dca0
	UFUNCTION(Server, Reliable, BlueprintCallable, Category="A2")
	void SetLaserActive(bool state, bool isLeft); // thunk 0x145354fa0
	UFUNCTION(Server, Reliable)
	void Server_UpdateDiscLastTouchedPosition(AActor* Actor); // thunk 0x1453549a0
	UFUNCTION(Server, Unreliable)
	void Server_SubmitInputs(const TArray<FBallSimPlayerInputs>& Inputs, int32 SimIndex); // thunk 0x145354680
	UFUNCTION(Server, Reliable)
	void Server_HitProp(AActor* actor, AActor* previousOwner, double lastSeenTimestamp, double timestamp, const FVector& position, const FVector& force); // thunk 0x1453536c0
	UFUNCTION(Client, Reliable)
	void Client_HitProp_Response(AActor* actor, bool success); // thunk 0x14534e710
	UFUNCTION(Server, Reliable)
	void Server_AttemptTakeOwnership(AActor* actor, AActor* previousOwner, double lastSeenTimestamp, bool isHolding, bool isLeftHandHeld, double timestamp); // thunk 0x145353340
	UFUNCTION(Client, Reliable)
	void Client_TakeOwnership_Response(AActor* actor, bool success, bool isLeftHand); // thunk 0x14534eea0
	UFUNCTION(Server, Reliable)
	void Server_SetPlayerName(const FString& name); // thunk 0x145354210
	UFUNCTION(Server, Reliable)
	void Server_SetPlayerNameDecoration(const FString& nameDecoration); // thunk 0x1453542b0
	UFUNCTION(Server, Unreliable)
	void Server_RequestWorldTime(double clientTimestamp); // thunk 0x145353d00
	UFUNCTION(Client, Unreliable)
	void Client_UpdateWorldTime(double clientTimestamp, double serverTimestamp); // thunk 0x14534f880
	UFUNCTION(Server, Reliable)
	void Server_SetOptimizedPathToFollow(const TArray<FVector_NetQuantize>& NewPathToFollow); // thunk 0x145353fb0
	UFUNCTION(Server, Reliable)
	void Server_RequestExitLoadingScreen(); // thunk 0x143cba450
	UFUNCTION(Client, Reliable)
	void Client_ExitLoadingScreen(); // thunk 0x14534e6f0
	UFUNCTION(NetMulticast, Reliable)
	void Multicast_DiscInteractionEvent(const FVector& pos, const FString& initiatedPlayer, double lastTimestamp, double newTimestamp, const FString& reason); // thunk 0x145351640
	UFUNCTION(Client, Unreliable)
	void Client_ReportRollbackAvgWorstRemainingTime(double AvgWorstRemainingTime); // thunk 0x14534eb40
	UFUNCTION(Client, Unreliable)
	void Client_SendServerSimResults(const FBallSimState& State, const TArray<uint8>& Players, const TArray<FBallSimPlayerInputs>& Inputs, int8 MissedInputs, int8 MissedInputsCaughtInBuffer); // thunk 0x14534ebd0
	UFUNCTION(Server, Reliable, BlueprintCallable, Category="A2")
	void Server_ToolTriggerAction(AA2ToolBase* Tool, AVRPawn* OwnerPawn, UGrabComponent* Grabber, bool ActionState, EControllerHand Hand); // thunk 0x1453547f0
	UFUNCTION(Server, Reliable, BlueprintCallable, Category="A2")
	void Server_ToolTaken(AA2ToolBase* Tool); // thunk 0x145354760
	UFUNCTION(Client, Reliable)
	void Client_DoSeparation(AVRPawn* separatingFrom, const FVector& separationVector); // thunk 0x14534e3d0
	UFUNCTION(Server, Reliable)
	void Server_AttemptTakeOwnershipOfLevelEditor(AVRPlayerController* avrPlayerController); // thunk 0x145353540
	UFUNCTION(Server, Reliable)
	void Server_AttemptTakeOwnershipOfSpectatorManager(AVRPlayerController* avrPlayerController); // thunk 0x1453535d0
	UFUNCTION(Server, Unreliable)
	void Server_SendPhysicsPropData(AActor* actor, const FReplicatedPhysicsObjectData& data); // thunk 0x145353d90
	UFUNCTION(Server, Reliable)
	void Server_DoDebugDiscMovement(); // thunk 0x145353660
	UFUNCTION(Server, Reliable)
	void Server_OnClimbActor(AActor* grabbedActor, bool success, bool predictedSeparation, bool predictedTackle, bool predictedTackleInitiator, bool predictedForceRelease); // thunk 0x145353a30
	UFUNCTION(Client, Reliable)
	void Client_OnClimbActorResponse(AActor* grabbedActor, bool predictedTackleToGrabbed, bool appliedTackleToGrabbed, int8 expectedTackleGeneration); // thunk 0x14534e7e0
	UFUNCTION(Client, Reliable)
	void Client_UpdateBallIndicators(bool bEnable, ADiscEntity* Ball); // thunk 0x14534f4e0
	UFUNCTION(Client, Reliable)
	void Client_UpdatePersonalBallIndicator(bool bEnable, ADiscEntity* Ball); // thunk 0x14534f5b0
	UFUNCTION(Client, Reliable)
	void Client_DoTackle(const FVector& momentumTransferImpulse, bool forceRelease, int8 tackleGeneration); // thunk 0x14534e4c0
	UFUNCTION(Client, Reliable)
	void Client_OnClimbedByOther(AActor* actor); // thunk 0x14534e950
	UFUNCTION(BlueprintCallable, Category="A2")
	bool ClientEquipItemById(FName InItemId, EA2ItemSlot InItemSlot); // thunk 0x14534dcc0
	UFUNCTION(BlueprintCallable, Category="A2")
	void ClientSetCosmeticCustomTeamColor(const FTeamColor& NewCustomColor); // thunk 0x14534dd90
	UFUNCTION(BlueprintCallable, Category="A2")
	void ClientSetCosmeticMaterialMetadata(const FA2CosmeticMaterialMetadata& NewCosmeticMaterialMetadata); // thunk 0x14534dea0
	UFUNCTION(BlueprintCallable, Category="A2")
	void ClientSetCosmeticMeshMetadataByName(const FName& NewCosmeticMeshMetadataName); // thunk 0x14534df40
	UFUNCTION(BlueprintCallable, Category="A2")
	void ClientSetCosmeticPreferredTeamColor(const FTeamColor& NewPreferredColor); // thunk 0x14534dfe0
	UFUNCTION(BlueprintCallable, Category="A2")
	bool ClientUnequipItemById(FName InItemId); // thunk 0x14534e0f0
	UFUNCTION(BlueprintCallable, Category="A2")
	bool ClientUnequipItemBySlot(EA2ItemSlot InItemSlot); // thunk 0x14534e190
	UFUNCTION(BlueprintCallable, Category="A2")
	void ClientWriteInventoryPersistentDataThrottled(); // thunk 0x14534e220
	UFUNCTION(BlueprintCallable, Category="A2")
	void ClientWriteSettingsAndSafetyPersistentDataThrottled(); // thunk 0x14534e240
	UFUNCTION(BlueprintCallable, Category="A2")
	void DisableGrabbingFor(float time); // thunk 0x14534f960
	UFUNCTION()
	void DoTackle(const FVector& momentumTransferImpulse, bool forceRelease); // thunk 0x14534f9e0
	UFUNCTION(BlueprintCallable, Category="A2")
	void EmitStatEventFromLocalClient(const FString& String, int32 I); // thunk 0x14534fad0
	UFUNCTION()
	void FinishLoadingScreen(); // thunk 0x14534fbb0
	UFUNCTION()
	FVector GetCameraForward(); // thunk 0x14534fbd0
	UFUNCTION(BlueprintPure, Category="A2")
	FA2CosmeticMaterialMetadata GetCosmeticMaterialMetadata() const; // thunk 0x14534fc50
	UFUNCTION(BlueprintCallable, Category="A2")
	FLinearColor GetCurrentPlayerColor(); // thunk 0x14534fcb0
	UFUNCTION(BlueprintPure, Category="A2")
	double GetDiffFromServerTime(double timestamp) const; // thunk 0x14534fcf0
	UFUNCTION()
	bool GetEnableSoccerChin() const; // thunk 0x14534fd90
	UFUNCTION(BlueprintPure, Category="A2")
	bool GetEquippedColorPreset(FLinearColor& OutPrimaryColor, FLinearColor& OutSecondaryColor) const; // thunk 0x14534fdb0
	UFUNCTION(BlueprintPure, Category="A2")
	bool GetEquippedItemAtSlot(EA2ItemSlot InItemSlot, FA2ItemState& OutItem) const; // thunk 0x14534feb0
	UFUNCTION(BlueprintPure, Category="A2")
	bool GetEquippedItemIdAtSlot(EA2ItemSlot InItemSlot, FName& OutItemId) const; // thunk 0x14534ffc0
	UFUNCTION(BlueprintPure, Category="A2")
	UA2GravityComponent* GetGravityComponent() const; // thunk 0x1453500a0
	UFUNCTION(BlueprintPure, Category="A2")
	FVector GetHeadLocation() const; // thunk 0x1453500c0
	UFUNCTION(BlueprintPure, Category="A2")
	UStaticMeshComponent* GetHeartBallProxy() const; // thunk 0x1453500f0
	UFUNCTION()
	bool GetInTransitionZone() const; // thunk 0x145350120
	UFUNCTION(BlueprintPure, Category="A2")
	int32 GetItemsFromInventoryBySlot(EA2ItemSlot InItemSlot, TArray<FA2ItemState>& OutItems) const; // thunk 0x145350140
	UFUNCTION(BlueprintPure, Category="A2")
	int32 GetItemsFromInventoryByType(EA2ItemType InItemType, TArray<FA2ItemState>& OutItems) const; // thunk 0x145350280
	UFUNCTION()
	UGrabComponent* GetLeftGrabber() const; // thunk 0x1453503c0
	UFUNCTION(BlueprintCallable, Category="A2")
	static AVRPawn* GetLocalInstance(); // thunk 0x1453503e0
	UFUNCTION(BlueprintCallable, Category="A2")
	static AVRPawn* GetLocalInstanceWithWorld(UWorld* World); // thunk 0x145350400
	/** shipping 0x1454e8da0: builds this frame's FBallSimPlayerInputs (hands, head, body, velocities), queues it on the ball sim and in
	 *  BallSimInputBuffer, and on the last sub-step sends the buffer to the server (Server_SubmitInputs). */
	void GenerateBallSimInput(int32 SimIndex, int32 Frame, bool bLastSubStep);
	/** shipping 0x1454e9930: whether the ball sim lets this player's contacts touch balls (replicated bCanHoldBall; true without an entity). */
	bool CanTouchBalls() const;
	UFUNCTION()
	static AVRPawn* GetLocalPlayer(UWorld* World); // thunk 0x145350490
	UFUNCTION()
	static int32 GetLocalPlayerIndex(UWorld* World); // thunk 0x145350520
	UFUNCTION(BlueprintCallable, Category="A2")
	static AVRPawn* GetLocalVRPawn(UObject* WorldContextObject); // thunk 0x1453505b0
	UFUNCTION(BlueprintCallable, Category="A2")
	FTeamColor GetPawnCurrentTeamColor(); // thunk 0x145350650
	UFUNCTION(BlueprintCallable, Category="A2")
	int32 GetPawnCurrentTicket(); // thunk 0x1453506a0
	UFUNCTION(BlueprintPure, Category="A2")
	FTeamColor GetPawnPreferredTeam() const; // thunk 0x1453506c0
	UFUNCTION()
	int8 GetPawnTeamIndex() const; // thunk 0x145350710
	UFUNCTION(BlueprintCallable, Category="A2")
	int32 GetPawnTeamIndexBlueprint(); // thunk 0x145350740
	UFUNCTION(BlueprintCallable, Category="A2")
	static AVRPawn* GetPlayer(UObject* WorldContextObject, int32 id); // thunk 0x145350770
	UFUNCTION()
	static AVRPawn* GetPlayerByID(UWorld* world, int32 id); // thunk 0x145350840
	UFUNCTION(BlueprintPure, Category="A2")
	int32 GetPlayerIndex() const; // thunk 0x145350910
	UFUNCTION()
	static FString GetPlayerName(UWorld* World, int32 ID); // thunk 0x145350930
	UFUNCTION()
	FString GetPlayerNameDecorated(); // thunk 0x145350a40
	UFUNCTION(BlueprintCallable, Category="A2")
	FString GetPlayerNameDecoration(); // thunk 0x145350a70
	UFUNCTION()
	static FVector GetPositionByID(UWorld* world, int32 id); // thunk 0x145350aa0
	UFUNCTION(BlueprintPure, Category="A2")
	APlayerRenderer* GetRenderer() const; // thunk 0x145350b80
	UFUNCTION()
	UGrabComponent* GetRightGrabber() const; // thunk 0x145350bb0
	UFUNCTION(BlueprintPure, Category="A2")
	double GetServerWorldTime() const; // thunk 0x145350bd0
	UFUNCTION(BlueprintPure, Category="A2")
	double GetServerWorldTimeDelta() const; // thunk 0x145350c00
	UFUNCTION()
	FString GetStoredName(); // thunk 0x145350c60
	UFUNCTION()
	static int32 GetTeamIndexByID(UWorld* world, int32 id); // thunk 0x145350c90
	UFUNCTION(BlueprintCallable, Category="A2")
	void GetTicketManagerAndClearTeam(const bool bPawnBeingDestroyed, const bool bResetPawnCollision); // thunk 0x145350d90
	UFUNCTION(BlueprintPure, Category="A2")
	FVector GetVRPawnVelocity() const; // thunk 0x145350e60
	UFUNCTION()
	void GripBroken(bool isLeftHand); // thunk 0x145350f10
	UFUNCTION()
	void HandleGamemodeBegun(); // thunk 0x1453511b0
	UFUNCTION()
	void HandleGamemodeStopped(); // thunk 0x1453511d0
	UFUNCTION()
	void HandleSpawnPointOverride(); // thunk 0x1453511f0
	UFUNCTION()
	bool IsCameraAlignedWithVector(const FVector& Vector, float DesiredDot); // thunk 0x145351210
	UFUNCTION()
	bool IsInMyParty() const; // thunk 0x145351300
	UFUNCTION(BlueprintPure, Category="A2")
	bool IsItemEquippedAtSlot(EA2ItemSlot InItemSlot) const; // thunk 0x145351330
	UFUNCTION()
	bool IsPointNearCenterOfCamera(const FVector& Position, float DesiredDot); // thunk 0x1453513c0
	UFUNCTION(BlueprintCallable, Category="A2")
	bool LocalUnequipItemById(FName InItemId); // thunk 0x1453514d0
	UFUNCTION(BlueprintCallable, Category="A2")
	bool LocalUnequipItemBySlot(EA2ItemSlot InItemSlot); // thunk 0x145351570
	UFUNCTION(Server, Reliable)
	void ServerBroadcastGrabbed(UGrabbableComponent* grabbableComponent, bool bIsLeftHand); // thunk 0x145352f30
	UFUNCTION()
	void OnControllerChanged(APawn* pawn, AController* oldController, AController* newController); // thunk 0x145351960
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void OnDebugMovementToggled(bool isActive);
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void OnGrabBoosted(bool isLeftHand);
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void OnHeadImpact(const FVector& impactVelocity);
	UFUNCTION(BlueprintCallable, Category="A2")
	void OnLeftHandBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult); // thunk 0x145351a90
	UFUNCTION(BlueprintCallable, Category="A2")
	void OnLeftUIBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult); // thunk 0x145351cf0
	UFUNCTION(BlueprintCallable, Category="A2")
	void OnLeftUIEndOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex); // thunk 0x145351f50
	UFUNCTION(BlueprintCallable, Category="A2")
	void OnLeftUIHoverBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult); // thunk 0x1453520b0
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void OnPlayerTackled(const FVector& impulse, bool forceRelease);
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void OnProperBeginBlueprint();
	UFUNCTION()
	void OnRep_HeartCoreProxyVisibility() const; // thunk 0x145352330
	UFUNCTION()
	void OnRep_LasersActive(); // thunk 0x145352350
	UFUNCTION()
	void OnRep_StoredName(); // thunk 0x145352370
	UFUNCTION()
	void OnRep_StoredNameDecoration(); // thunk 0x145352390
	UFUNCTION()
	void OnRep_VivoxParticipantID(); // thunk 0x1452e3e80
	UFUNCTION(BlueprintCallable, Category="A2")
	void OnRightHandBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult); // thunk 0x145351a90
	UFUNCTION(BlueprintCallable, Category="A2")
	void OnRightUIBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult); // thunk 0x1453523b0
	UFUNCTION(BlueprintCallable, Category="A2")
	void OnRightUIEndOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex); // thunk 0x145352610
	UFUNCTION(BlueprintCallable, Category="A2")
	void OnRightUIHoverBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult); // thunk 0x145352770
	UFUNCTION()
	void PlayerConfigNetVarsChanged(); // thunk 0x145352b90
	UFUNCTION()
	void ReEnableDebugBoost(); // thunk 0x145352bd0
	UFUNCTION(BlueprintCallable, Category="A2")
	void RefreshOnlineInventory(); // thunk 0x145352bf0
	UFUNCTION(BlueprintCallable, Category="A2")
	void ReleaseMagnetHands(bool bLeftHand, bool bRightHand, bool bStartDisableMagnetHandsTimer); // thunk 0x145352c30
	UFUNCTION(BlueprintCallable, Category="A2")
	bool RemoveItemFromInventoryByGameplayTag(EA2ItemType InItemType, const FGameplayTag& InGameplayTag); // thunk 0x145352d60
	UFUNCTION(BlueprintCallable, Category="A2")
	bool RemoveItemFromInventoryById(FName InItemId); // thunk 0x145352e30
	UFUNCTION()
	void ResetRotationMode(); // thunk 0x145352ef0
	UFUNCTION(Server, Reliable)
	void ServerBroadcastReleased(UGrabbableComponent* grabbableComponent, bool bIsLeftHand); // thunk 0x145353000
	UFUNCTION(Server, Reliable)
	void ServerBroadcastThrown(UGrabbableComponent* grabbableComponent, const FVector& throwVelocity, const FVector& throwAngularVelocity, bool bIsLeftHand); // thunk 0x1453530d0
	UFUNCTION(Server, Reliable)
	void Server_SpawnBall(TSubclassOf<ADiscEntity> BallClass, const FVector& Location, const FVector& StartingVelocity, const FVector& AngularVelocity); // thunk 0x145354420
	UFUNCTION(Server, Reliable)
	void Server_SocketGrabbable(UGrabbableSocketComponent* Socket, UGrabbableComponent* GrabbableComponent); // thunk 0x145354350
	UFUNCTION(Server, Reliable)
	void Server_NotifyPlayerEnteredArena(const FString& NewSlotID); // thunk 0x1453538f0
	UFUNCTION(Server, Reliable)
	void Server_NotifyPlayerLeftArena(const FString& NewSlotID); // thunk 0x145353990
	UFUNCTION(Server, Reliable)
	void Server_SetPawnCurrentSlotID(const FString& currentSlotID); // thunk 0x1453540e0
	UFUNCTION(Server, Reliable)
	void Server_SetPawnCurrentGameModeSlot(AModuleSlot* newGameModeSlot); // thunk 0x145354050
	UFUNCTION(Client, Reliable)
	void Client_StartQueueTimer(); // thunk 0x14393e5a0
	UFUNCTION(Client, Reliable)
	void Client_StartVerifiedTimer(); // thunk 0x14394d9a0
	UFUNCTION(Client, Reliable)
	void Client_SetVerifiedTimer(bool value); // thunk 0x14534ee10
	UFUNCTION(Client, Reliable)
	void Client_SetQueueTimer(bool value); // thunk 0x1436c0a10
	UFUNCTION(Client, Reliable)
	void Client_QueueReady(); // thunk 0x14534e9e0
	UFUNCTION(Server, Reliable)
	void Server_HandleVerifiedTimerEnded(); // thunk 0x1453536a0
	UFUNCTION(Server, Reliable)
	void Server_HandleQueueTimerEnded(); // thunk 0x145353680
	UFUNCTION(Client, Reliable)
	void Client_TicketCheckSuccess(int32 CurrentTicket, const FTeamColor& TeamColor, int8 TeamIndex, AModuleSlot* Slot, bool bSilent); // thunk 0x14534f210
	UFUNCTION(Client, Reliable)
	void Client_TicketCheckFailure(int8 TeamIndex, const FString& TeamChangeSlotID, AModuleSlot* Slot); // thunk 0x14534f0e0
	UFUNCTION(Client, Reliable)
	void Client_TicketGiveSuccess(int32 CurrentTicket, bool bSilent); // thunk 0x14534f410
	UFUNCTION(Client, Reliable)
	void Client_TicketGiveFailure(); // thunk 0x1436bc310
	UFUNCTION(Client, Reliable)
	void Client_UpdateTeamChangeComponents(bool onTeam, int32 teamIndex); // thunk 0x14534f680
	UFUNCTION(Client, Reliable)
	void Client_TeamClearSuccess(bool bResetCurrentTicket, bool bFireSuccessEvent, bool bResetCollisionType); // thunk 0x14534efc0
	UFUNCTION(Client, Reliable)
	void Client_ArenaSignUpAlertReceived(bool bDroneIncluded, const FVector& ArenaSignUpActorLocation, TSubclassOf<AArenaSignUpDrone> DroneClass); // thunk 0x14534e260
	UFUNCTION(Client, Reliable)
	void Client_UpdateTeamColors(const FTeamColor& TeamColor, int8 TeamIndex); // thunk 0x14534f750
	UFUNCTION(Server, Reliable, BlueprintCallable, Category="A2")
	void Server_ClearPawnTeam(); // thunk 0x144d59c70
	UFUNCTION(Server, Reliable)
	void Server_SetPawnCurrentTicket(const int32 CurrentTicket); // thunk 0x145354180
	UFUNCTION(Server, Reliable, BlueprintCallable, Category="A2")
	void Server_ReportOtherPlayer(AVRPawn* PlayerBeingReported, const uint8& Category); // thunk 0x145353c30
	UFUNCTION(Client, Reliable)
	void Client_ReportOtherPlayer(const FString& PlayerReportingMothershipID, const FString& PlayerBeingReportedMothershipID, const uint8& Category); // thunk 0x14534ea00
	UFUNCTION(Server, Reliable)
	void Server_ApplyParty(APartyBoxActor* PartyBox); // thunk 0x1453532b0
	UFUNCTION(Client, Reliable)
	void Client_OnHeartBallReset(); // thunk 0x1436bc330
	UFUNCTION(Server, Reliable)
	void Server_KillHeartBall(); // thunk 0x1453538d0
	UFUNCTION(Server, Reliable)
	void Server_SetHeartCoreProxyVisibility(const bool bIsVisible); // thunk 0x145353f20
	UFUNCTION(Server, Reliable)
	void Server_SpawnHeartBall(const FVector& Location); // thunk 0x145354600
	UFUNCTION(Client, Reliable)
	void Client_GrabHeartBall(); // thunk 0x1434a7180
	UFUNCTION(Client, Reliable, BlueprintCallable, Category="A2")
	void Client_SetQuestCompleted(const FString& String); // thunk 0x1452d6490
	UFUNCTION()
	void SetColorAndTeamIndex(const FTeamColor& NewCurrentColor, const int8 NewTeamIndex); // thunk 0x145354a30
	UFUNCTION()
	void SetEnableSoccerChin(bool bNewEnableSoccerChin); // thunk 0x145354b80
	UFUNCTION()
	void SetHandReorientationParams(const FHandReorientationParams& newParams); // thunk 0x145354c10
	UFUNCTION()
	void SetHeartBall(ADiscEntity* Ball); // thunk 0x145354ce0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetIgnoreActorWhileMoving(AActor* Actor, bool shouldIgnore); // thunk 0x145354d70
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetIgnoreComponentWhileMoving(UPrimitiveComponent* mesh, bool shouldIgnore); // thunk 0x145354e40
	UFUNCTION()
	void SetInTransitionZone(bool bNewInTransitionZone); // thunk 0x145354f10
	UFUNCTION(Client, Reliable, BlueprintCallable, Category="A2")
	void Client_EmitStatEvent(const FString& String, int32 I); // thunk 0x14534e610
	UFUNCTION()
	void SetManualReorientationScale(float newManualReorientationScale); // thunk 0x145355070
	UFUNCTION()
	void SetPawnCurrentTicket(int32 CurrentTicket); // thunk 0x1453550f0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetPlayerNameDecoration(const FString& InNameDecoration); // thunk 0x145355180
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetQuestCompletedFromLocalClient(const FString& String); // thunk 0x145355220
	UFUNCTION()
	void SetReorientationSpeed(float newReorientationSpeed); // thunk 0x1453552c0
	UFUNCTION()
	void SetRotationMode(ERotationMode newRotationMode, bool bSetAsDefault, bool bSetRotationModeAfterNextTouch); // thunk 0x145355340
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetVelocity(const FVector& vel, bool ignoreLimit); // thunk 0x145355480
	UFUNCTION()
	void SetWasWaiting(bool isWaiting); // thunk 0x145355570
	UFUNCTION()
	void SpawnTestBall(); // thunk 0x145355600
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void TeamClearSuccess();
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void TicketCheckSuccess();
	UFUNCTION()
	void TurnOffAndDisableDebugBoost(); // thunk 0x145356130
	UFUNCTION()
	void UpdateAllBallIndicatorsInGamemode(bool bEnable); // thunk 0x145356150
	UFUNCTION()
	void UpdateBallIndicators(bool bEnable, ADiscEntity* Ball); // thunk 0x1453561e0
	// ---- reconstructed (non-reflected) ----
	AVRPawn();
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	virtual void Tick(float DeltaSeconds) override;
	virtual bool IsNetRelevantFor(const AActor* RealViewer, const AActor* ViewTarget, const FVector& SrcLocation) const override;
	virtual void TeleportSucceeded(bool bIsATest) override;
	virtual void NotifyControllerChanged() override;
	virtual bool IsLocallyControlled() const override;

	// ITicketHolder (shipping secondary vtable 0x14854d568). Slots 2,5,7,8,29,31,36 are overridden by the Client_* UFUNCTIONs above.
	virtual int8 GetTicketTeamIndex() const override;
	virtual int32 GetCurrentTicket() const override;
	virtual FString GetTicketHolderName() const override;
	virtual void SetCurrentTicket(int32 Ticket) override;
	virtual void SetTicketTeamIndex(uint8 TeamIndex) override;
	virtual void SetArenaSignUpAlertReceived(bool bReceived) override;
	virtual bool GetArenaSignUpAlertReceived() const override;
	virtual void SetTicketModuleSlot(AModuleSlot* Slot) override;
	virtual FTeamColor GetTicketPreferredTeam() const override;                     // slot 11
	virtual void SetTicketTeamColor(const FTeamColor& TeamColor, int8 TeamIndex) override; // slot 15
	virtual void SetTicketWasWaiting(bool bWaiting) override;                       // slot 16
	virtual FString GetTicketSlotID() const override;                               // slot 20
	virtual bool GetTicketWasWaiting() const override;                              // slot 21
	virtual AModuleSlot* GetTicketModuleSlot() const override;                      // slot 25
	virtual void SetTicketCollisionType(FName CollisionType) override;              // slot 32
	virtual void DisableTicketHolderGrabbing(float Time) override;                  // slot 33
	virtual FVector GetTicketHolderGravityDirection() const override;               // slot 34
	virtual void SetTicketHolderVelocity(FVector Velocity, bool bIgnoreLimit) override; // slot 35
	static AVRPawn* LocalInstance;                                  // shipping global qword_149C5BA70
	static TMap<int32, AVRPawn*> LocalPawnByWorld;                  // shipping global map @0x1495CA170 (world instance key -> local pawn)
	static TMap<int32, TMap<int32, AVRPawn*>> PlayersByWorld;       // shipping global map @0x1495CA120 (world instance key -> player index -> pawn)
	/** Key used by the static per-world maps (-10 none/editor, -11 editor preview, -2 game, -1 editor ctx, else PIE instance). */
	static int32 GetWorldInstanceKey(const UWorld* World);

	/** Native multicast fired when this pawn enters / leaves an arena slot (shipping +0x1250 / +0x1268). */
	DECLARE_MULTICAST_DELEGATE_OneParam(FOnPawnArenaSlotEvent, const FString& /*SlotID*/);
	/** Static multicast fired for any pawn entering / leaving an arena slot (shipping globals 0x1495DFA50 / 0x1495DFA68). */
	DECLARE_MULTICAST_DELEGATE_TwoParams(FOnAnyPawnArenaSlotEvent, AVRPawn* /*Pawn*/, const FString& /*SlotID*/);
	static FOnAnyPawnArenaSlotEvent OnAnyPlayerEnteredArena;
	static FOnAnyPawnArenaSlotEvent OnAnyPlayerLeftArena;

	/** Builds the "no preference" team color used when a pawn has no team (shipping FTeamColor ctor 0x14469A890). */
	static FTeamColor MakeNoPreferenceTeamColor();

	/** shipping 0x145501f40; called by AVRPlayerController::Server_SetVivoxParticipantID_Implementation. */
	void SetVivoxParticipantID(const FString& NewParticipantID);

	/** shipping 0x1454dbb40; called by AVRPlayerController::Tick */
	void SetControllerState(const FVRControllerState& State, const FVector& HeadDelta);
	FVRControllerState ControllerState;                 // shipping +0x358 (copied from AVRPlayerController every Tick)
	FVector ControllerHeadDelta = FVector::ZeroVector;  // shipping +0x578
	/** shipping 0x1454DB9F0: SetHapticsByValue on vrController unless that hand already plays a haptic effect. */
	void PlayControllerHaptics(EControllerHand Hand, float Frequency, float Amplitude);
	/** shipping 0x1454ea1b0 (name inferred): entity's FA2PlayerTransformsFragment CurrentHMDRotation (+0x180), else FRotator::ZeroRotator. Called by AA2PlayerProxy. */
	const FRotator& GetCurrentHMDRotation() const;

private:
	/** shipping sub_1454E71C0: force-release both grabbers and the climber, and block grabbing for at least Time seconds. */
	void DisableGrabbingInternal(float Time);
	/** shipping sub_1454EB150 (31 callers): returns CurrentTeamIndex (or -1 when invalid). */
	int8 GetTeamIndexInternal() const;
	/** shipping sub_145425A80 + sub_144754EA0: the entity's FA2PlayerCosmeticsFragment. */
	FA2PlayerCosmeticsFragment* GetCosmeticsFragment() const;
	/** shipping sub_1454F0E00 */
	bool LocalEquipItemByIdInternal(FName InItemId, EA2ItemSlot InItemSlot);
	/** shipping sub_1454EFC70 */
	bool IsCosmeticMaterialMetadataUnchanged(const FA2CosmeticMaterialMetadata& NewMetadata) const;
	/** shipping sub_14542CE10 + sub_145425A80 + sub_144754EA0: the entity's FA2PlayerTransformsFragment. */
	FA2PlayerTransformsFragment* GetTransformsFragment() const;
	/** shipping sub_1454EFC20 */
	bool IsTackleGenerationCurrent() const;
	/** shipping sub_1454E2430: write ItemSlots to UA2PersistenceSubsystem (timer target of ClientWriteInventoryPersistentDataThrottled). */
	void WriteInventoryPersistentData();
	/** shipping sub_1454E2820: write SettingsAndSafetyData to UA2PersistenceSubsystem. */
	void WriteSettingsAndSafetyPersistentData();
	/** shipping sub_1455018D0: Server_RequestWorldTime(GetWorld()->TimeSeconds) (looping timer target set up in BeginPlay). */
	void RequestWorldTime();
	/** shipping sub_145501900: local pawn only; moves both hand collisions to the head and resets the per-hand movement state. */
	void ResetHandCollisions();
	/** shipping sub_14543C900: drop a rejected local ownership claim on a physics prop (force release, LocalOwnerPingOverride = -1, OnRep_Data). */
	static void RevertPhysicsSyncOwnershipClaim(UA2PhysicsSync* Sync);
	/** shipping sub_1454DD5C0: copy the UA2GameInstance::CosmeticMaterialMetadataTable row named CosmeticData.PreferredTeamColor.TeamName into CosmeticData.MaterialMetadata. */
	void ApplyCosmeticMaterialData();
	/** shipping sub_1454F0650: add every catalog item of an online bundle to the inventory; with bEquip, also equip it in its default slot. */
	void GrantItemBundle(FName BundleId, bool bEquip);

	// ---- local movement update (shipping 0x145507980) and its AVRPawn callees ----
	/** shipping 0x145507980: called from Tick (locally controlled) with copies of ControllerState and ControllerHeadDelta. HeadDelta is not read. */
	void UpdateLocalMovement(FVRControllerState State, FVector HeadDelta, float DeltaSeconds);
	/** shipping 0x1454FEB70 (0x2d60 bytes): rotation-mode update (mc helper #50: all 10 rotationMode cases). */
	void UpdateRotation(const FVRControllerState& State, float DeltaSeconds);
	/** shipping 0x1454FDCF0: yaw the actor about its up vector by TurnInput * SmoothQuatTurnSpeed * dt (deadzone 0x1495DFB18). */
	void ApplySmoothQuatTurn(float TurnInput, float DeltaSeconds);
	/** shipping 0x1454FD130 (0xbb9 bytes): thruster update (hand-forward thrust, speed falloff, de-accel, gravity cancel). */
	void UpdateThrusters(float LeftThrusterValue, float RightThrusterValue, float DeltaSeconds);
	/** shipping 0x1454F6150 (0xaf3 bytes): big booster update (direct force, or charge-and-release impulse with haptics). */
	void UpdateBigBooster(bool bBigBoosterInput, float DeltaSeconds);
	/** shipping 0x1454F7710 (0x8a2 bytes): grab boost update (arm on grip, fire on release from the hand's relative velocity). */
	void UpdateGrabBoost(bool bLeftGrip, bool bRightGrip);
	/** shipping 0x1454F6C50 (0xac0 bytes): climbing movement (conveyor/grind rail, root move, grip-broken release). ComputeGrabOffset
	 *  (friend access to UGrabComponent) and the UA2PlayerEntity velocity getter 0x145427D90 are wired. */
	void UpdateClimbing(float DeltaSeconds);
	/** shipping 0x1454FE010 (name inferred): decays PushOffMomentum once SurfaceContactTimer >= 0.5 (UpdateClimbing, UpdateHandCollisions). */
	void DecayPushOffMomentum(float DeltaSeconds, const FVector& Move);
	/** shipping 0x1454F7FC0 (0x47b5 bytes): hand-collision move (4th arg not read). Prologue, loop 1 (per-hand sweep, side assist,
	 *  push-off, contact correction), root move, loop 2, the two sampler writes, push-off / gravity / friction climb (mc #54), loop 3 (mc #58) and tail are real
	 *  (sliding solver, palm stop 0x1454DC350, renderer 0x145440B80, haptics 0x1454FC780 included). */
	void UpdateHandCollisions(float DeltaSeconds, const FVector& MoveDelta, void* UnknownOut);
	/** shipping 0x14550C530 (name inferred): rebuilds HandSurfaceStates[2] from UA2Config, grip and grab state. */
	void BuildHandSurfaceStates();
	/** shipping 0x14550C020 (name inferred): physical-material and slide/paddle/carve state of one hand's contact. */
	void UpdateHandContactState(int32 Hand);
	/** shipping 0x1454F18F0 (name inferred): sweeps one hand collision to Target; OutHit / OutSecondaryHit, then UpdateHandContact. */
	void SweepHandCollision(int32 Hand, float DeltaSeconds, const FTransform& Target, FHitResult& OutHit, FHitResult& OutSecondaryHit);
	/** shipping 0x1454EEA60 (name inferred): stores the sweep result in HandContacts[Hand] (Hit, bColliding, slide flags). */
	void UpdateHandContact(int32 Hand, FHitResult Hit, FHitResult SecondaryHit, float DeltaSeconds);
	/** shipping 0x145503790 (name inferred): copy of Hit with ImpactNormal replaced by a 100-unit WorldStatic line trace from the hand. */
	FHitResult RetraceHandImpactNormal(int32 Hand, const FHitResult& Hit);
	/** shipping 0x1454F1280 (name inferred): magnet-hand side assist; line trace along Direction, pulls toward a static mesh hit. */
	bool TrySideHandAssist(FTransform HandTransform, FVector Direction, float DeltaSeconds);
	/** shipping 0x1454E12F0 (name inferred): push-off velocity from the hand velocity delta, PushOffMomentum and the push-off curves. */
	FVector ComputePushOffVelocity(const FVector& Delta);
	/** shipping 0x1454ED8C0 (name inferred): is the hand controller moving along the contact surface. */
	bool IsHandMovingAlongSurface(int32 Hand, const FVector& SurfaceNormal);
	/** shipping 0x1454EDF10 (name inferred): hand paddle check used by UpdateHandContact (mc helper #50). */
	bool IsHandPaddling(int32 Hand, const FVector& SurfaceNormal);
	/** shipping 0x1454EC8F0 (0xfc2 bytes, name inferred): carving check used by UpdateHandContactState (mc helper #54; SurfaceNormal is not read). */
	bool IsHandCarving(int32 Hand, const FVector& SurfaceNormal);
	/** shipping 0x1454E0820 (name inferred): may this hand slide (friction, regrab cooldown, magnet hands, zero-g, surface angle). */
	bool IsHandSlideAllowed(int32 Hand);
	/** shipping 0x1454E9F60 (name inferred): angle in degrees between the hand contact normal and -gravity. */
	float GetHandContactSurfaceAngle(int32 Hand);
	/** shipping 0x1454EA290 (name inferred): Hit.ImpactNormal flipped to face Hit.Normal. */
	FVector GetHitContactNormal(const FHitResult& Hit) const;
	/** shipping 0x1454EB1C0 (name inferred): hit physical material (weak PhysMaterial, else the component body's simple material). */
	UPhysicalMaterial* GetHitPhysicalMaterial(const FHitResult& Hit) const;
	/** shipping 0x1454E9D70 (name inferred): hand transform + per-hand palm collision offset. */
	FTransform GetHandCollisionTransform(EControllerHand Hand, bool bWorld) const;
	/** shipping 0x1454EA060 (name inferred): hand scene transform during the movement update, else the entity fragment copy. */
	FTransform GetHandTransform(EControllerHand Hand, bool bWorld) const;
	/** shipping 0x1454EA830 / 0x1454EBFF0 / 0x1454EA890 / 0x1454EC050 (names inferred): FA2PlayerTransformsFragment hand transforms. */
	const FTransform& GetFragmentLeftHandTrans() const;
	const FTransform& GetFragmentRightHandTrans() const;
	const FTransform& GetFragmentLeftHandTransWorld() const;
	const FTransform& GetFragmentRightHandTransWorld() const;
	/** shipping 0x1454EA210 (name inferred): FA2PlayerTransformsFragment CurrentHeadTransWorld (+0x1A0), else FTransform::Identity. */
	const FTransform& GetFragmentHeadTransWorld() const;
	/** shipping 0x1454EF430 (name inferred): root collision hit response (head bounce: OnHeadImpact events, restitution/friction SetVelocity). */
	void HandleRootCollisionHit(const FHitResult& Hit);
	/** shipping 0x1454E0920 / 0x1454EE540 / 0x1454E8A10 (names inferred): UpdateHandCollisions tail. */
	void UpdateSoccerChin();
	/** shipping 0x1454EC0F0 (name inferred): nearest standable static-mesh hit within 2 * bigChinDistance (UpdateSoccerChin). */
	FHitResult FindSoccerChinFloorHit(const TArray<FHitResult>& Hits) const;
	void UpdateSoccerChinLowerBody(float DeltaSeconds); // xmm1 = DeltaSeconds (0x1454fc6c1)
	void PostHandCollisionUpdate(float DeltaSeconds);   // xmm1 = DeltaSeconds (0x1454fc6cc)
public:
	// ---- Climbing (names inferred; called by UGrabComponent::TryGrab / ReleaseGrabbed and the climb RPCs) ----
	/** shipping 0x1454DD820: starts climbing Grabbable with Grabber; resolves climbing onto another player (separation / tackle). False = no climb. */
	bool BeginClimb(UGrabbableComponent* Grabbable, UGrabComponent* Grabber);
	/** shipping 0x1454E7470: ends the climb held by Grabber; unless a new grab follows, converts the hand fling into pawn velocity. */
	void EndClimb(UGrabComponent* Grabber, bool bStartingNewGrab);
	/** shipping 0x14550AE20: climbing onto Other -> separate (climb chain loops back to this pawn) or tackle (relative speed). */
	void ResolveClimbOnPlayer(AVRPawn* Other, bool& bSeparate, FVector& SeparationVector, bool& bTackle, bool& bTackleOther, FVector& TackleImpulse,
		bool& bForceRelease) const;
	/** shipping 0x1454E7290: DisableGrabbingFor(0.25) and SeparationVector * 50 added to PendingImpulse and PushOffMomentum. */
	void ApplyClimbSeparation(AVRPawn* Other, const FVector& SeparationVector);
	/** shipping 0x145504020 (callers UA2HeartCoreComponent 0x1454b9810 / 0x1454ba620): local bHeartCoreProxyVisible (+0x1E68) + renderer proxy
	 *  visibility + Server_SetHeartCoreProxyVisibility, only when the value changes. */
	void SetHeartCoreProxyVisible(bool bVisible);
	FVector ClimbStartVelocity = FVector::ZeroVector;     // shipping +0xE50 (PawnVelocity at BeginClimb; EndClimb within 0.5 s of it uses it)
	FVector ClimbReleaseVelocity = FVector::ZeroVector;   // shipping +0xF68 (push-off velocity of the last EndClimb)
	FVector ClimbReleaseVelocityF80 = FVector::ZeroVector; // shipping +0xF80 (same value, second copy; reader not identified)
	// Climb-fling fatigue (EndClimb): Float1CA8 accumulates |release|; above Float1CAC the next release is damped linearly up to
	// Float1CB8 at Float1CB0. Ctor 0x1454d9044..0x1454d9062.
	float Float1CAC = 700.f;                              // shipping +0x1CAC
	float Float1CB0 = 1200.f;                             // shipping +0x1CB0
	float Float1CB8 = 0.6f;                               // shipping +0x1CB8

private:
	/** shipping 0x1454E06F0 (name inferred): -Velocity.GetSafeNormal() * min(|Velocity|, max(min(*CfgSlidingNormalForceMax, NormalForce),
	 *  *CfgSlidingNormalForceMin) * FrictionStrength * DeltaSeconds). Used by UpdateSoccerChinLowerBody and loop 3 of UpdateHandCollisions. */
	FVector ComputeSlidingFriction(float DeltaSeconds, const FVector& Velocity, float NormalForce, float FrictionStrength) const;
	/** shipping 0x1454E5EB0: distance of the grabber's hand collision from the grabbable owner's origin, in owner-local space (100 if null). */
	float GetClimbHandLocalDistance(UGrabComponent* Grabber, UGrabbableComponent* Grabbable) const;
	/** shipping 0x145503B30 (0x4e6 bytes): hand scene transforms from the hand collisions; then the entity fragment push UA2PlayerEntity::SetHandWorldTransform 0x145440700. */
	void UpdateHandTransforms();
	/** shipping 0x14550C890 (0xf04 bytes): widget cursor + interaction follow; the index-socket part uses UA2AnimationSubsystem::GetSocketMatrix (0x145371690). */
	void PostMovementUpdate(float DeltaSeconds);
	/** shipping 0x1454E7030: speed decay between speedDecayStart/End at speedDecayStartRate/EndRate. */
	void ApplySpeedDecay(float DeltaSeconds);

public:
	// 0x145504380 (plain member; name INFERRED): switches the widget interaction (per-hand components and UI hover collision with touch
	// UI, else the single component) on or off. Callers: AA2KioskActor overlap handlers, AArenaModerationPanel::Tick.
	void SetWidgetInteractionEnabled(bool bEnable);

public:
	// ---- non-reflected state read/written by the movement update 0x145507980 (offsets checked against reflection gaps) ----
	FVRControllerState PreviousControllerState;                 // shipping +0x468 (State of the previous update, copied at its end)
	float ClimbGrabOffsetSize = 0.f;                             // shipping +0x590 (compared with |ClimbGrabOffset|; writer not reconstructed)
	float ClimbGrabHandDistance = 0.f;                           // shipping +0x594 (compared with GetClimbHandLocalDistance; writer not reconstructed)
	FWeakWidgetPath LeftTouchWidgetPath;                         // shipping +0x668 (Widgets.Last() checked for SButton on touch release)
	FWeakWidgetPath RightTouchWidgetPath;                        // shipping +0x6C8
	bool bLeftSlideRechargeSoundPlaying = false;                 // shipping +0x988
	bool bRightSlideRechargeSoundPlaying = false;                // shipping +0x989
	float MaxGravitySpeed = 3000.f;                              // shipping +0xBF8 (ctor 3000; gravity is added while velocity along gravity is below it)
	bool bLowerBodyCollidingPrev = false;                        // shipping +0xC20 (bLowerBodyColliding at the previous update)
	bool bByteC21 = false;                                       // shipping +0xC21 (cleared when not colliding; other uses unknown)
	FVector HeadWorldLocationBeforeUpdate = FVector::ZeroVector; // shipping +0xC28
	FQuat HeadRotationDelta = FQuat::Identity;                   // shipping +0xDD0 (new head world quat * old head world quat inverse)
	// UpdateRotation 0x1454FEB70 state (mc helper #50; names inferred). Ctor 0x1454d900a / 0x1454d9095..0x1454d90ba: false, 0, ZeroVector, 0.0.
	bool bTouchReorientActive = false;              // shipping +0x1C8A (TOUCH: set once a hand or the lower body touches; cleared by the early-outs)
	FA2PawnHandReorientState HandReorientStates[2]; // shipping +0x1CC0 (left) / +0x1CE0 (right) (MANUAL_HAND_PUSH, 0x14550BC40)
	double HandReorientRate = 0.0;                  // shipping +0x1D00 (MANUAL_HAND_PUSH: applied angle / DeltaSeconds of the last update)
	// Stuck-hand recovery (0x1454EF050, mc helper #50; names inferred). Ctor 0x1454d7a0d..0x1454d7b5b: {0, 0}, 5, {{}, {}}, {0, 0}, 30.
	TArray<int32> HandPushSampleCounts = { 0, 0 };                                       // shipping +0x598
	int32 HandPushSampleWindow = 5;                                                      // shipping +0x5A8
	TArray<TArray<FVector>> HandPushSamples = { TArray<FVector>(), TArray<FVector>() };  // shipping +0x5B0
	TArray<FVector> HandPushSampleSums = { FVector::ZeroVector, FVector::ZeroVector };    // shipping +0x5C0
	float HandPushMinDistance = 30.f;                                                    // shipping +0x5D0
	/** shipping 0x1454EF050 (name inferred): averaged (target - hand collision) offsets; snaps a stuck hand back via headLocal + safe move. */
	void UpdateStuckHandRecovery(int32 Hand, const FTransform& HandTargetTransform, FHitResult& Hit);
	FVector PushOffMomentumSample = FVector::ZeroVector;         // shipping +0xE38
	float PushOffMomentumSampleTimer = 0.f;                      // shipping +0xE68
	float SurfaceContactTimer = 0.f;                             // shipping +0xE70
	FVector ClimbGrabOffset = FVector::ZeroVector;               // shipping +0xF38 (UpdateClimbing 0x1454F6C50: ComputeGrabOffset translation; other writers not checked)
	FVector Vector1788 = FVector::ZeroVector;                    // shipping +0x1788 (zeroed when a non-conveyor climb is checked; loop-3 solver: last slide velocity)
	double Vector1788Time = -1.0;                                // shipping +0x17A0 (ctor 0x1454d8cfe: -1.0; World->TimeSeconds when the solver stored Vector1788; name inferred)
	FHitResult LowerBodyHit;                                     // shipping +0x17A8 (Location -> headToFloorDistance, ImpactNormal -> gravity cancel)
	bool bLowerBodyColliding = false;                            // shipping +0x18A0
	bool bInMovementUpdate = false;                              // shipping +0x1BD8 (true while 0x145507980 runs)
	FVector ConstantAcceleration = FVector::ZeroVector;          // shipping +0x1C38 (added to PendingImpulse * dt when non-zero; writer not reconstructed)
	bool bClimbing = false;                                      // shipping +0x1C50 (set by climb begin 0x1454DD820, cleared by climb end 0x1454E7470)
	bool bSkipSmoothQuatTurn = false;                            // shipping +0x1C51 (writer not identified)
	float Float1CA8 = 0.f;                                       // shipping +0x1CA8 (ctor 0; decays by Float1CBC * dt, clamped to [0, Float1CB4])
	float Float1CB4 = 1500.f;                                    // shipping +0x1CB4 (ctor 1500)
	float Float1CBC = 550.f;                                     // shipping +0x1CBC (ctor 550 at 0x1454d906c, a qword store that also zeroes +0x1CC0)
	float WorldTimeRequestInterval = 1.5f;  // shipping +0xD58 (ctor 1.5; BeginPlay loops RequestWorldTime at this rate when > 0)
	FA2PawnHandContactState HandContacts[2];  // shipping +0x1288 (left) / +0x1508 (right)
	FA2PawnHandAuxState HandAux[2];           // shipping +0x18D0 (left) / +0x1968 (right); FloatHistory at +0x1928 / +0x19C0
	FA2PawnHandSurfaceState HandSurfaceStates[2]; // shipping +0x1AE8 (left) / +0x1B0C (right) (BuildHandSurfaceStates 0x14550C530)
	bool bHandSurfaceStatesBuilt = false;     // shipping +0x1B30 (ctor 0; set by 0x14550C530)
	// Friction climb (0x1454DC060, mc helper #54; names inferred). Ctor 0x1454da2a6 / 0x1454da2ba: -1, -1; +0x1B31 = r13b (0) at 0x1454d8e57.
	bool bFrictionClimbing = false;           // shipping +0x1B31 (set while both hands hold a friction-climb contact)
	float FrictionClimbTimer = -1.f;          // shipping +0xD10 (counts down from FrictionClimbTimeLimitStrong + ..Weakening; -1 = unlimited)
	float FrictionClimbSlipTimer = -1.f;      // shipping +0xD18 (FrictionClimbSlipDuration after the timer ran out; no friction climb while > 0)
	/** shipping 0x1454DC060 (0x2e8 bytes, name inferred; 1 caller UpdateHandCollisions): two-hand friction climb raises both hands' FrictionStrength. */
	void UpdateFrictionClimb(float DeltaSeconds);
	/** shipping 0x1454DCEE0 (0x6d9 bytes, name inferred; 1 caller: loop-3 solver of UpdateHandCollisions): scales FrictionStrength by the
	 *  angles of the hand's move (since it touched down) against the slide direction and the contact normal. DeltaSeconds (xmm1) is unread. */
	float ComputeSurfaceFrictionStrength(float DeltaSeconds, float FrictionStrength, int32 Hand);
	/** shipping 0x1454FC780 (0x62f bytes, name inferred; 1 caller: loop 3 of UpdateHandCollisions): per-hand contact haptics (impact from
	 *  the correction speed, Perlin surface texture from the hand speed), tail call PlayControllerHaptics 0x1454DB9F0. */
	void UpdateHandContactHaptics(int32 Hand, float CorrectionSpeed, float HandSpeed);
	/** shipping 0x1454DC350 (0xb8c bytes, name inferred; 1 caller: loop 3 of UpdateHandCollisions when *CfgEnablePalmStop): palm against
	 *  the contact -> high-friction hand surface state (FrictionStrength / NoSlideImpactAngle / bGrabFriction / Byte0C). */
	void UpdatePalmStop(int32 Hand, const FTransform& HandTargetTransform, float DeltaSeconds);
	/** shipping 0x1454DFEA0 (0x849 bytes, name inferred; called only by 0x1454DC350): 0..1 palm-stop factor for one surface normal. */
	float ComputePalmStopFactor(const FVector& Velocity, const FVector& PalmDir, const FVector& SurfaceNormal, float MinPalmAngle, float MaxSlideAngle);
	float SoccerChinLowerBodyMaxSpeed = 400.f;  // shipping +0x1AD0 (ctor 0x1454d8e1b; name inferred: speed below which 0x1454EE540 applies floor friction)
	float SoccerChinLowerBodyFriction = 500.f;  // shipping +0x1AD4 (ctor 0x1454d8e25; name inferred: friction strength passed to 0x1454E06F0)
	FA2PawnVelocitySampler VelocitySampler720; // shipping +0x720 (rootCollision location, sampled in 0x1454F7FC0 after the root move)
	FA2PawnVelocitySampler VelocitySampler760; // shipping +0x760 (its own last position + actor-rotated ControllerHeadDelta)
	// Three per-hand sampler pairs at +0x7A0 (ctor 0x1454d7bdd: r15 = this + 0x7A0; loop 0x1454d9cb0 inits +0x80, +0x00, +0x100 per hand).
	FA2PawnVelocitySampler HandRelativeVelocitySamplers[2]; // shipping +0x7A0 / +0x7E0 (LeftHandLocal / RightHandLocal relative location)
	FA2PawnVelocitySampler HandWorldVelocitySamplers[2];    // shipping +0x820 / +0x860 (LeftHandLocal / RightHandLocal world location)
	FA2PawnVelocitySampler HandPalmVelocitySamplers[2];     // shipping +0x8A0 / +0x8E0 (palm points, PostHandCollisionUpdate 0x1454E8A10)
	int32 HandSideAssistAngle = 20;           // shipping +0xED0 (ctor 20; degrees, TrySideHandAssist directions)
	float HandSideAssistTraceDistance = 18.f; // shipping +0xED4 (ctor 18.0)
	float HandSideAssistSpeed = 300.f;        // shipping +0xED8 (ctor 300.0)
	FVector ClimbVectorF50 = FVector::ZeroVector; // shipping +0xF50 (written by climb begin/end; ComputePushOffVelocity reads IsNearlyZero)
	FVector ClimbPointPrevious = FVector::ZeroVector; // shipping +0xF98 (grabber HandScene location at the end of UpdateClimbing 0x1454F6C50)
	double LeftClimbTime = 0.0;  // shipping +0x1C98 (World->TimeSeconds while the left grabber climbs; name inferred)
	double RightClimbTime = 0.0; // shipping +0x1CA0 (World->TimeSeconds while the right grabber climbs; name inferred)
	float ClimbReleaseGraceTime = 0.45f; // shipping +0x1C94 (ctor 0x1454d9025: 0.45; loop 3 of 0x1454F7FC0 skips the hand push-off this long after a climb; name inferred)
	uint64 Qword1AC0 = 0;                     // shipping +0x1AC0 (zeroed by ResetHandCollisions; reader not identified)
	uint64 Qword1AC8 = 0;                     // shipping +0x1AC8 (zeroed by ResetHandCollisions; reader not identified)

	// Thruster / boost tuning written by PlayerConfigNetVarsChanged (names inferred from usage; values come from UA2Config)
	float MaxThrusterSpeed = 0.f;           // shipping +0x9A0 (UA2Config "maxThrusterSpeed", copied in the ctor)
	float SmallThrusterBeginStrength = 0.f; // shipping +0x9B0 (copied to originalSmallThrusterBeginStrength)
	float SmallThrusterEndStrength = 0.f;   // shipping +0x9B8 (UA2Config "smallThrusterEndStrength", copied in the ctor)
	float SmallThrusterDeAccelAngleStartCos = 0.f; // shipping +0x9BC (cos of UA2Config "smallThrusterDeAccelAngleStart" degrees)
	float BrakeStrength = 0.f;              // shipping +0x9EC (UA2Config "brakeStrength", copied in the ctor)
	float PreviousBrakeStrength = 0.f;      // shipping +0xA00 (ctor 700; PlayerConfigNetVarsChanged saves +0x9EC here before refreshing it)
	int32 GrabBoostChargesRemaining = 0;    // shipping +0xAC8 (reset to grabBoostMaxCharges in BeginPlay)
	// Grab boost / charge boost state (mc helper #43; names inferred from UpdateGrabBoost 0x1454F7710 / UpdateBigBooster 0x1454F6150;
	// ctor defaults not checked yet: see the ctor note at 0x1454d7950).
	bool bGrabBoostActive = false;          // shipping +0xAEC (armed by a grip while charges remain; cleared after the release check)
	bool bGrabBoostLeftHand = false;        // shipping +0xB08 (hand that armed the grab boost)
	FVector GrabBoostStartHandLocation = FVector::ZeroVector; // shipping +0xB18 (fragment hand location when armed; no reader found in 0x1454F7710)
	bool bGrabBoostHapticLeftHand = false;  // shipping +0xB48 (hand of the last boost; drives the decaying haptic)
	float GrabBoostImpulseStrength = 0.f;   // shipping +0xB4C (|boost impulse|, drained by grabBoostDrainImpulsedStrengthRate per second)
	bool bChargeBoostCharging = false;      // shipping +0xFB0 (charge boost held; released -> ApplyChargedImpulse)
	bool bEnableBrake = false;              // shipping +0xAB8 (UA2Config "enableBrake", copied in the ctor; forced true by debug movement)
	bool bDebugBoostEnabled = false;        // shipping +0xC41 (ReEnableDebugBoost / TurnOffAndDisableDebugBoost)
	TArray<float> SlideRechargeTimers;      // shipping +0xC48 (two zero entries added in BeginPlay; [0]/[1] = left/right slide time, read in 0x145507980)
	const bool* CfgSpeedLines = nullptr;    // shipping +0xBA0 (UA2Config "speedLines"; gates the speed-lines VFX register/unregister)
	int32 RollbackInputOffset = 0;      // shipping +0xD1C (config rollbackInputOffset: frames added to each ball-sim input CommandFrame)
	float MaxPawnSpeed = -1.f;              // shipping +0xD78 (SetVelocity clamp; < 0 means no limit)
	float DefaultFloatAC0 = 1.f;            // shipping +0xABC (ctor 1.0 at 0x1454d8175; restored into FloatAC0 by SetFloatAC0 when the value is < 0)
	float FloatAC0 = 1.f;                   // shipping +0xAC0 (ctor 1.0; only SetFloatAC0 writes it; no float reader found in 0x1452e0000..0x145780000)
	float DefaultMaxGravitySpeed = 3000.f;  // shipping +0xBFC (ctor 3000 at 0x1454d843b; restored into MaxGravitySpeed by SetMaxGravitySpeed)

	// Tuning setters (mc helper #34; names inferred, non-reflected). Value >= 0 sets the member, value < 0 restores its default.
	// Callers: the UA2PlayerEntity grab-chain debuff apply 0x145362330 (disc values) / remove 0x145377410 (-1.0f); ADiscEntity
	// OnGrabbedCallback 0x145374550 / OnReleasedCallback 0x145374b00 inline the same two sequences.
	void SetMaxPawnSpeed(float NewMaxPawnSpeed);           // shipping 0x145504150 (stores first, then ClampPawnSpeed when >= 0)
	void SetBrakeStrength(float NewBrakeStrength);         // shipping 0x145503760 (< 0: PreviousBrakeStrength +0xA00)
	void SetSmallThrusterBeginStrength(float NewStrength); // shipping 0x145504210 (< 0: originalSmallThrusterBeginStrength +0x9B4)
	void SetFloatAC0(float NewValue);                      // shipping 0x1455041b0 (< 0: DefaultFloatAC0 +0xABC)
	void SetMaxGravitySpeed(float NewMaxGravitySpeed);     // shipping 0x1455041e0 (< 0: DefaultMaxGravitySpeed +0xBFC)
	/** shipping 0x1454e11a0 (name inferred): if |PawnVelocity + PendingImpulse| > MaxSpeed, PendingImpulse absorbs the excess. */
	void ClampPawnSpeed(float MaxSpeed);
	bool bEnableThrusters = false;          // shipping +0x1C89 (UA2Config "enableThrusters" copied in the ctor; AGravitySphereActor overrides it per zone)
	bool bSlidingAllowed = true;            // shipping +0x1C88 (ctor true; AGravitySphereActor writes !DisableSlidingOutsideArenaZones)
	FTimerHandle SettingsWriteTimer;        // shipping +0x1ED0
	FTimerHandle InventoryWriteTimer;       // shipping +0x2068
	bool bInventoryLoadRequested = false;   // shipping +0x2070
	bool bSettingsAndSafetyLoadRequested = false; // shipping +0x1ED8 (ctor 0 at 0x1454d9285; set by ClientReadSettingsAndSafetyPersistentData)
	/** shipping 0x1454e2000 (0xfb bytes; name from its UE_LOG, VRPawn.cpp:11288): one-shot settings-and-safety load request on
	 *  UA2PersistenceSubsystem. Called by AVRPlayerController::OnLoginFlowComplete. */
	void ClientReadSettingsAndSafetyPersistentData();
	// persistence load results (bound by ClientReadSettingsAndSafetyPersistentData / Tick on UA2PersistenceSubsystem's native delegates;
	// names from their UE_LOG records, VRPawn.cpp:11230-11949)
	void ClientPersistenceSubsystemOnLoadSettingsAndSafety(FString UserId, FString KeyName, FString JsonData); // shipping 0x1454e1bf0
	void ClientPersistenceSubsystemOnLoadSettingsAndSafetyFailed(uint8 Code, const FString& KeyName);        // shipping 0x1454e1ed0
	void ClientPersistenceSubsystemOnLoadInventory(FString UserId, FString KeyName, FString JsonData);          // shipping 0x1454e18f0
	void ClientPersistenceSubsystemOnLoadInventoryFailed(uint8 Code, const FString& KeyName);                 // shipping 0x1454e1ac0
	FDelegateHandle DisplayNameChangedHandle; // shipping +0x1BD0 (OnProperLocalBegin: UA2AuthSubsystem::OnDisplayNameChanged -> Server_SetPlayerName)
	/** shipping 0x1454F46D0: local-player setup (display name, inventory/settings load, quest component, loading screen, HMD reset, dashboard login). */
	void OnProperLocalBegin();
	FDelegateHandle SettingsLoadSucceededHandle; // shipping +0x1EC0
	FDelegateHandle SettingsLoadFailedHandle;    // shipping +0x1EC8
	FDelegateHandle InventoryLoadSucceededHandle; // shipping +0x2058
	FDelegateHandle InventoryLoadFailedHandle;    // shipping +0x2060
	bool bInventoryLoaded = false;          // shipping +0x2071
	bool bItemSlotsDirty = false;           // shipping +0x2072 (set when ItemSlots changes)
	bool bInventoryPersistenceEnabled = false; // shipping +0x2073

	double ServerTimeOffset = 0.0;                    // shipping +0xD60 (server world time = local TimeSeconds + offset)
	FVector HeadLocation = FVector::ZeroVector;       // shipping +0xDB8
	FVector PawnVelocity = FVector::ZeroVector;       // shipping +0xDF0
	FVector PendingImpulse = FVector::ZeroVector;     // shipping +0xE08
	FVector PushOffMomentum = FVector::ZeroVector;    // shipping +0xE20
	float PushOffTimer = 0.f;                         // shipping +0xE6C
	TArray<double> RoundTripSamples;                  // shipping +0xD68 (Client_UpdateWorldTime samples)
	const bool* CfgStunOnTackle = nullptr;            // shipping +0xEA8 (UA2Config "stunOnTackle"; DoTackle force-release gate)
	const bool* CfgDiscInteractionDebug = nullptr;    // shipping +0xC08 (pointer into UA2Config value storage, offset global 0x149C54EB0; gates Multicast_DiscInteractionEvent)
	// UA2Config value pointers set in the ctor (key names resolved offline from the offset globals; see AVRPawn.cpp GetPawnConfigValue)
	const float* CfgMaxBigBoosterSpeed = nullptr; // shipping +0x9A8 (UA2Config "maxBigBoosterSpeed")
	const float* CfgSmallThrusterDeAccelMaxStrength = nullptr; // shipping +0x9C0 (UA2Config "smallThrusterDeAccelMaxStrength")
	const float* CfgSmallThrusterBeginSpeedFalloff = nullptr; // shipping +0x9C8 (UA2Config "smallThrusterBeginSpeedFalloff")
	const float* CfgSmallThrusterEndSpeedFalloff = nullptr; // shipping +0x9D0 (UA2Config "smallThrusterEndSpeedFalloff")
	const float* CfgBigBoosterStrength = nullptr; // shipping +0x9D8 (UA2Config "bigBoosterStrength")
	const float* CfgChargeBoostStrength = nullptr; // shipping +0x9E0 (UA2Config "chargeBoostStrength")
	const float* CfgHighSpeedBrakeStrength = nullptr; // shipping +0x9F0 (UA2Config "highSpeedBrakeStrength")
	const float* CfgBrakeHighSpeedThreshold = nullptr; // shipping +0x9F8 (UA2Config "brakeHighSpeedThreshold")
	const bool* CfgPushOffAlwaysAdds = nullptr; // shipping +0xA08 (UA2Config "pushOffAlwaysAdds")
	const bool* CfgPushOffMomentumProjects = nullptr; // shipping +0xA10 (UA2Config "pushOffMomentumProjects")
	const float* CfgHeadBounceRestitution = nullptr; // shipping +0xA50 (UA2Config "headBounceRestitution")
	const float* CfgHeadBounceFriction = nullptr; // shipping +0xA58 (UA2Config "headBounceFriction")
	const float* CfgPushOffWindowInSecs = nullptr; // shipping +0xA68 (UA2Config "pushOffWindowInSecs")
	const float* CfgInitialPushOffMaxSpeedDelta = nullptr; // shipping +0xA70 (UA2Config "initialPushOffMaxSpeedDelta")
	const bool* CfgEnableChargeBoost = nullptr; // shipping +0xA78 (UA2Config "enableChargeBoost")
	const float* CfgChargeBoostStunnerDuration = nullptr; // shipping +0xA80 (UA2Config "chargeBoostStunnerDuration")
	const bool* CfgEnableThrustersCausesDeAccel = nullptr; // shipping +0xA88 (UA2Config "enableThrustersCausesDeAccel")
	const bool* CfgEnableThrustersCancelGravity = nullptr; // shipping +0xA90 (UA2Config "enableThrustersCancelGravity")
	const bool* CfgEnableUpDirThrustersCancelGravity = nullptr; // shipping +0xA98 (UA2Config "enableUpDirThrustersCancelGravity")
	const bool* CfgEnableThrustersFixedVerticalAccel = nullptr; // shipping +0xAA0 (UA2Config "enableThrustersFixedVerticalAccel")
	const bool* CfgEnableBoost = nullptr; // shipping +0xAB0 (UA2Config "enableBoost")
	const bool* CfgEnableHockeyStop = nullptr; // shipping +0xB60 (UA2Config "enableHockeyStop")
	const bool* CfgEnablePalmStop = nullptr; // shipping +0xB68 (UA2Config "enablePalmStop")
	const bool* CfgEnablePalmCollisionOffset = nullptr; // shipping +0xB70 (UA2Config "enablePalmCollisionOffset")
	const bool* CfgPalmStopActivatesOnPaddle = nullptr; // shipping +0xB78 (UA2Config "palmStopActivatesOnPaddle")
	const bool* CfgEnableEasyPaddleSpeedGain = nullptr; // shipping +0xB80 (UA2Config "enableEasyPaddleSpeedGain")
	const bool* CfgGrabIncreasesFriction = nullptr; // shipping +0xB88 (UA2Config "grabIncreasesFriction")
	const bool* CfgEnableMagnetHands = nullptr; // shipping +0xB90 (UA2Config "enableMagnetHands")
	const bool* CfgSlidingRechargesBoost = nullptr; // shipping +0xB98 (UA2Config "slidingRechargesBoost")
	const bool* CfgPushOffRechargesBoost = nullptr; // shipping +0xBA8 (UA2Config "pushOffRechargesBoost")
	const float* CfgPushOffRechargeBoostRate = nullptr; // shipping +0xBB0 (UA2Config "pushOffRechargeBoostRate")
	const bool* CfgDoTackleballSpeedDecay = nullptr; // shipping +0xBB8 (UA2Config "doTackleballSpeedDecay")
	const bool* CfgDoSpeedDecay = nullptr; // shipping +0xBC0 (UA2Config "doSpeedDecay")
	const bool* CfgSlidingPreventsDecay = nullptr; // shipping +0xBC8 (UA2Config "slidingPreventsDecay")
	const float* CfgTimeToStartDecay = nullptr; // shipping +0xBD0 (UA2Config "timeToStartDecay")
	const float* CfgSpeedDecayStart = nullptr; // shipping +0xBD8 (UA2Config "speedDecayStart")
	const float* CfgSpeedDecayEnd = nullptr; // shipping +0xBE0 (UA2Config "speedDecayEnd")
	const float* CfgSpeedDecayStartRate = nullptr; // shipping +0xBE8 (UA2Config "speedDecayStartRate")
	const float* CfgSpeedDecayEndRate = nullptr; // shipping +0xBF0 (UA2Config "speedDecayEndRate")
	const bool* CfgBigBoosterOnHand = nullptr; // shipping +0xC00 (UA2Config "bigBoosterOnHand")
	const bool* CfgClientPredictedHits = nullptr; // shipping +0xC10 (UA2Config "clientPredictedHits")
	const float* CfgBigChinDistance = nullptr; // shipping +0xC18 (UA2Config "bigChinDistance")
	const bool* CfgEnableStaticGrabbing = nullptr; // shipping +0xC68 (UA2Config "enableStaticGrabbing")
	const bool* CfgEnableEdgeOnlyStaticGrabbing = nullptr; // shipping +0xC70 (UA2Config "enableEdgeOnlyStaticGrabbing")
	const bool* CfgEnablePunch = nullptr; // shipping +0xC78 (UA2Config "enablePunch")
	const bool* CfgEnableHandPropBounce = nullptr; // shipping +0xC80 (UA2Config "enableHandPropBounce")
	const bool* CfgMagnetBallUsesGrip = nullptr; // shipping +0xC88 (UA2Config "magnetBallUsesGrip")
	const bool* CfgCanHold = nullptr; // shipping +0xC90 (UA2Config "canHold")
	const bool* CfgEnableMagnetBall = nullptr; // shipping +0xC98 (UA2Config "enableMagnetBall")
	const float* CfgMagnetBallStrength = nullptr; // shipping +0xCA0 (UA2Config "magnetBallStrength")
	const bool* CfgEnableBallControlHandling = nullptr; // shipping +0xCA8 (UA2Config "enableBallControlHandling")
	const bool* CfgEnableBallPaddleHandling = nullptr; // shipping +0xCB0 (UA2Config "enableBallPaddleHandling")
	const bool* CfgEnableBallPhysicsHandling = nullptr; // shipping +0xCB8 (UA2Config "enableBallPhysicsHandling")
	const bool* CfgEnableBallDragAfterHit = nullptr; // shipping +0xCC0 (UA2Config "enableBallDragAfterHit")
	const bool* CfgEnableBallDragAlwaysOn = nullptr; // shipping +0xCC8 (UA2Config "enableBallDragAlwaysOn")
	const bool* CfgEnableBallDragSpinBounces = nullptr; // shipping +0xCD0 (UA2Config "enableBallDragSpinBounces")
	const bool* CfgCanMagnetHandStopAnySurface = nullptr; // shipping +0xCE8 (UA2Config "canMagnetHandStopAnySurface")
	const bool* CfgCanTackleInitiator = nullptr; // shipping +0xCF0 (UA2Config "canTackleInitiator")
	const bool* CfgEnableLaserPointers = nullptr; // shipping +0xD28 (UA2Config "enableLaserPointers")
	const float* CfgPushOffMomentumGainCooldown = nullptr; // shipping +0xE78 (UA2Config "pushOffMomentumGainCooldown")
	const float* CfgPushOffMomentumBounce = nullptr; // shipping +0xE80 (UA2Config "pushOffMomentumBounce")
	const bool* CfgSlideOnlyChecksImpactAngle = nullptr; // shipping +0xE90 (UA2Config "slideOnlyChecksImpactAngle")
	const bool* CfgTransferMomentumOnGrab = nullptr; // shipping +0xE98 (UA2Config "transferMomentumOnGrab")
	const float* CfgTransferMomentumStrength = nullptr; // shipping +0xEA0 (UA2Config "transferMomentumStrength")
	const bool* CfgStunSelfOnTackle = nullptr; // shipping +0xEB0 (UA2Config "stunSelfOnTackle")
	const bool* CfgTackleEnemyTeamOnly = nullptr; // shipping +0xEB8 (UA2Config "tackleEnemyTeamOnly")
	const float* CfgTackleMinSpeed = nullptr; // shipping +0xEC0 (UA2Config "tackleMinSpeed")
	const float* CfgTackleMinDropSpeed = nullptr; // shipping +0xEC8 (UA2Config "tackleMinDropSpeed")
	const float* CfgMinVelForSlide = nullptr; // shipping +0x11E0 (UA2Config "minVelForSlide")
	const float* CfgHandsNoSlideImpactAngle = nullptr; // shipping +0x11E8 (UA2Config "handsNoSlideImpactAngle")
	const float* CfgSlidingNormalForceMin = nullptr; // shipping +0x11F0 (UA2Config "slidingNormalForceMin")
	const float* CfgSlidingNormalForceMax = nullptr; // shipping +0x11F8 (UA2Config "slidingNormalForceMax")
	const float* CfgSlidingFrictionStrength = nullptr; // shipping +0x1200 (UA2Config "slidingFrictionStrength")
	const float* CfgTackleDisableGrabTime = nullptr; // shipping +0x1C68 (UA2Config "tackleDisableGrabTime")
	const float* CfgTackleAnchorTackleSpeed = nullptr; // shipping +0x1C70 (UA2Config "tackleAnchorTackleSpeed")

	FOnPawnArenaSlotEvent OnPlayerEnteredArenaNative; // shipping +0x1250
	FOnPawnArenaSlotEvent OnPlayerLeftArenaNative;    // shipping +0x1268

	// Left/RightGrabResetVector (+0x1490/+0x1710) and bLeft/bRightGrabResetPending (+0x14A8/+0x1728) are now
	// HandContacts[i].GrabResetVector / .bGrabResetPending (pawn helper #10).

	bool bSkipNetVarsSubscriptions = false;    // shipping +0x1280 (meaning unknown; skips the NetVars config subscription)
	FNetVarSubscriptionHandle PlayerConfigSubscription; // shipping +0xEE0 (config.player -> PlayerConfigNetVarsChanged; released in EndPlay)
	FNetVarSubscriptionHandle SpawnPointSubscription;   // shipping +0xF00 (config.spawnPointSettings -> HandleSpawnPointOverride; locally controlled only)
	double TargetRollbackRemainingTime = 0.022; // shipping +0x1B48 (Client_ReportRollbackAvgWorstRemainingTime target)
	double MaxBufferedBallSimInputs = 3.0;     // shipping +0x1B50 (GenerateBallSimInput keeps at most this many inputs in BallSimInputBuffer)
	TArray<FBallSimPlayerInputs> BallSimInputBuffer; // shipping +0xC58 (unacknowledged inputs resent by Server_SubmitInputs)
	int32 RollbackReportMinSamples = 15;       // shipping +0x1B58
	float RollbackSampleDelay = 0.25f;         // shipping +0x1B5C (Server_SubmitInputs records samples once RollbackReportTimer reaches it)
	float RollbackReportInterval = 1.5f;       // shipping +0x1B60
	TArray<float> RollbackRemainingTimeSamples; // shipping +0x1B68 (filled by Server_SubmitInputs)
	float RollbackReportTimer = 0.f;           // shipping +0x1B78
	int32 SubmittedInputsThisSecond = 0;       // shipping +0x1B7C
	float SubmittedInputsTimer = 0.f;          // shipping +0x1B80
	int8 LastMissedInputs = -1;                // shipping +0x1B84
	int8 LastMissedInputsCaughtInBuffer = -1;  // shipping +0x1B85
	float AverageRoundTripTime = 0.f;          // shipping +0x1B90
	float VerifiedTimerStartTime = 0.f; // shipping +0x1C54
	float VerifiedTimerEndTime = 0.f;   // shipping +0x1C58
	float QueueTimerStartTime = 0.f;    // shipping +0x1C5C
	float QueueTimerEndTime = 0.f;      // shipping +0x1C60
	float GrabDisabledTimer = 0.f;      // shipping +0x1C78
	float RegrabCooldown = 0.f;         // shipping +0x1C7C
	float RegrabCooldownDefault = 1.75f; // shipping +0x1C80
	bool bVerifiedTimerActive = false;  // shipping +0x1C84
	bool bQueueTimerActive = false;     // shipping +0x1C85
	bool bArenaSignUpAlertReceived = false; // shipping +0x1C86
	int8 LastTackleGeneration = 0;      // shipping +0x1C87

	int8 CurrentTeamIndex = -1;         // shipping +0x1D78
};
