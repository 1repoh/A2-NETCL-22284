// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Components/SceneComponent.h"
#include "InputCoreTypes.h"
#include "Engine/TimerHandle.h"
#include "UObject/NoExportTypes.h"
#include "UA2HeartCoreComponent.generated.h"

class ADiscEntity;
class AVRPawn;
class UA2AnimationSubsystem;
class UA2SoundComponent;
class UAkAudioEvent;
class UBallSpawnerComponent;
class UCurveFloat;
class UGrabComponent;
class UHapticFeedbackEffect_Base;

// shipping size 0x580
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UA2HeartCoreComponent : public USceneComponent
{
	GENERATED_BODY()

public:
	UPROPERTY(Transient, Instanced)
	TObjectPtr<UGrabComponent> ActiveGrabber; // 0x0230
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float DetectionDelay = 0.f; // 0x023C
	UPROPERTY(Transient, Instanced)
	TObjectPtr<UBallSpawnerComponent> HeartBallSpawner; // 0x0248
	UPROPERTY(Transient)
	TObjectPtr<UA2AnimationSubsystem> AnimSys; // 0x0250
	UPROPERTY(Transient)
	TObjectPtr<AVRPawn> OwningPawn; // 0x0270
	UPROPERTY(Transient)
	TObjectPtr<ADiscEntity> SpawnedHeartBall; // 0x0280
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> DisengageAudioEvent; // 0x0288
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> ErrorAudioEvent; // 0x0290
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> InitialBuildupAudioEvent; // 0x0298
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> OnGrabAudioEvent; // 0x02A0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> PullAudioEvent1; // 0x02A8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> PullAudioEvent2; // 0x02B0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> ReadyLoopAudioEvent; // 0x02B8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> ReadyPingAudioEvent; // 0x02C0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> ResetAudioEvent; // 0x02C8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> StopAllAudioEvent; // 0x02D0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float HandRadius = 0.f; // 0x02D8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	FName HeartBallSocket; // 0x02DC
	UPROPERTY(VisibleAnywhere, Category="A2")
	TMap<EControllerHand, bool> InInner; // 0x02E8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float InnerConeHeightAngle = 0.f; // 0x0338
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float InnerConeLength = 0.f; // 0x033C
	UPROPERTY(EditDefaultsOnly, Category="A2")
	FVector OriginOffsetDefault; // 0x0340
	UPROPERTY(EditDefaultsOnly, Category="A2")
	FVector OriginOffsetLeanForward; // 0x0358
	UPROPERTY(EditDefaultsOnly, Category="A2")
	FVector OriginOffsetLeanSideways; // 0x0370
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float LeanForwardAngle = 0.f; // 0x0388
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float LeanSidewaysAngle = 0.f; // 0x038C
	UPROPERTY(EditDefaultsOnly, Category="A2")
	FVector OuterSphereOriginOffset; // 0x0390
	UPROPERTY(EditDefaultsOnly, Category="A2")
	FVector InnerConeOriginOffset; // 0x03A8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float InnerConeWidthAngle = 0.f; // 0x03C0
	UPROPERTY(VisibleAnywhere, Category="A2")
	TMap<EControllerHand, bool> InOuter; // 0x03C8
	UPROPERTY(VisibleAnywhere, Category="A2")
	TMap<EControllerHand, bool> OldInInner; // 0x0418
	UPROPERTY(VisibleAnywhere, Category="A2")
	TMap<EControllerHand, bool> OldInOuter; // 0x0468
	UPROPERTY(Transient, Instanced)
	TObjectPtr<UGrabComponent> LeftGrabber; // 0x04B8
	UPROPERTY(VisibleAnywhere, Category="A2")
	bool LeftHandAlignedToCore = false; // 0x04C0
	UPROPERTY(VisibleAnywhere, Category="A2")
	FVector LeftHandLocation; // 0x04C8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float PalmAlignmentAngle = 0.f; // 0x04E0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float MinTouchDistance = 0.f; // 0x04E4
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float OuterSphereRadius = 0.f; // 0x04E8
	UPROPERTY(Transient, Instanced)
	TObjectPtr<UGrabComponent> RightGrabber; // 0x04F0
	UPROPERTY(VisibleAnywhere, Category="A2")
	bool RightHandAlignedToCore = false; // 0x04F8
	UPROPERTY(VisibleAnywhere, Category="A2")
	FVector RightHandLocation; // 0x0500
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float SpineLength = 0.f; // 0x0518
	UPROPERTY(Transient, Instanced)
	TObjectPtr<UA2SoundComponent> SoundComponent; // 0x0520
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UHapticFeedbackEffect_Base> CoreOnHaptic; // 0x0530
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UHapticFeedbackEffect_Base> HeartbeatHaptic; // 0x0538
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UHapticFeedbackEffect_Base> OnTouchHaptic; // 0x0540
	UPROPERTY(EditAnywhere, Category="A2")
	bool bLogStateChanges = false; // 0x0548
	UPROPERTY(EditAnywhere, Category="A2")
	bool bLogOverlapChanges = false; // 0x0549
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UCurveFloat> PulseCurve; // 0x0550
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float PulseScaleMaximum = 0.f; // 0x0558

	UFUNCTION()
	void ReceiveGripAction(AVRPawn* GripOwner, UGrabComponent* Grabber, bool ActionState); // thunk 0x1452e9270
	UFUNCTION(BlueprintCallable, Category="A2")
	void ResetBall() const; // thunk 0x1452e9470


	// Exclusion-volume helpers (non-reflected; caller AHeartBallExclusionVolume). Added by bin2 #5 (Theo-approved cross-owner request).
	void EnterExclusionVolume(); // shipping 0x1454b12a0
	void LeaveExclusionVolume(); // shipping 0x1454a6b60
	void SetExcluded(bool bNewExcluded); // shipping 0x1454c6be0 (5 callers)
	bool bExcluded = false; // shipping +0x52C

	UA2HeartCoreComponent(); // ctor 0x1454979b0 (dtor 0x1452e7580)
	virtual void BeginPlay() override; // slot 118, 0x1454a1c20
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override; // slot 121, 0x1454cdb00

	/** shipping 0x1454b0ab0 (tail of AVRPawn::Client_GrabHeartBall 0x1454e2f60): the spawned heart ball goes into the active grabber's hand. */
	void HandleHeartBallSpawned(ADiscEntity* Ball);
	/** shipping 0x1454ba620 (AVRPawn::Client_OnHeartBallReset 0x1454e3050): shows the chest proxy again and resets the spawned ball. */
	void HandleHeartBallReset();

protected:
	int32 ExclusionVolumeCount = 0; // shipping +0x528 (non-reflected; number of exclusion volumes the pawn is in; grip and reset only act when <= 0)

	void HandleCoreGrabbed(UGrabComponent* Grabber); // shipping 0x1454b76d0 ("OnGrab - Activating")
	void HandleCoreReleased();                      // shipping 0x1454b74f0 ("OnDisengage - AVAILABLE")

	// Core state (+0x258): 0 available, 1 activating (grabbed, detection timer running), 2 active (pledged, pulsing), 3 pulled (ball spawned).
	enum : uint8 { StateAvailable = 0, StateActivating = 1, StateActive = 2, StatePulled = 3 };
	/** shipping 0x1454c4f10: sets the state (logs "State Change - %d -> %d" with bLogStateChanges). */
	void SetCoreState(uint8 NewState);
	/** shipping 0x1454b90f0 ("OnPledge - ACTIVE"): the detection delay ran out while activating. */
	void HandleDetectionDelayElapsed();
	/** shipping 0x1454b9810 ("OnPull - COMPLETE"): the hand left the outer volume while active: spawns the heart ball at the hand. */
	void HandleCorePulled();
	/** shipping 0x1454b8120: a hand left the outer volume. */
	void HandleOuterVolumeEndOverlap(EControllerHand Hand);
	/** shipping 0x1454a2a90: outer sphere / inner cone overlap tests of one hand; OutAligned = palm aligned to the core. */
	void UpdateHand(const FVector& HandLocation, EControllerHand Hand, const FVector& PalmNormal, bool& OutAligned);
	/** shipping 0x1454adc10: the core frame, from the HeartBallSocket of the owner's animation instance, levelled to the pawn's up axis
	 *  and offset by the lean-blended origin offsets. */
	FTransform GetCoreTransform() const;
	/** shipping 0x1454ad960: world location of the grabber's hand socket (HandLSocket / HandRSocket). */
	FVector GetHandSocketLocation(const UGrabComponent* Grabber) const;
	/** shipping 0x1454b35b0: sphere (Radius) against a cone (Tip, Axis, half angle AngleDegrees, Length) projected onto the plane of PlaneNormal. */
	static bool SphereOverlapsCone(const FVector& Center, float Radius, const FVector& Tip, const FVector& Axis, float AngleDegrees, float Length, const FVector& PlaneNormal);
	/** shipping 0x1454b3c60: angle between A and B (degrees) <= AngleDegrees. */
	static bool IsWithinAngle(const FVector& A, const FVector& B, float AngleDegrees);
	// timer callbacks (bound with CreateUObject in shipping's weak-object delegates)
	void PlayOnGrabAudio();           // 0x1454bc370
	void PlayInitialBuildupAudio();   // 0x1454bc340
	void StartPulse();                // 0x1454b9480
	void StartHeartbeat();            // 0x1454b9760
	void StopHandHaptic(EControllerHand Hand) const;

	int32 AttachedAnimationInstanceId = -1;   // +0x238 (animation instance the core is attached to; -1 until the renderer has one)
	float DetectionTimer = -1.f;              // +0x240
	uint8 CoreState = StateAvailable;         // +0x258
	bool bLeftCoreHapticPlaying = false;      // +0x259
	FTimerHandle StateTimerHandle;            // +0x260
	bool bRightCoreHapticPlaying = false;     // +0x268
	bool bAudioEngaged = false;               // +0x278
	bool bPulsing = false;                    // +0x54A
	float PulseStartTime = 0.f;               // +0x55C
	FVector PulseBaseScale = FVector::OneVector; // +0x560 (the proxy's relative scale when the core attached)
};
