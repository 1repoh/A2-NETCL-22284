// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Actor.h"
#include "UObject/NoExportTypes.h"
#include "AA2TowBot.generated.h"

class UA2SoundComponent;
class UAkAudioEvent;
class UAkRtpc;
class UGrabComponent;
class UGrabbableComponent;
class UProjectileMovementComponent;
class USphereComponent;
class USplineComponent;
class UStaticMeshComponent;

// shipping size 0x500
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AA2TowBot : public AActor
{
	GENERATED_BODY()

public:
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FTowBotEventSignature, AA2TowBot*, TowBot);
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool bGrabbed = false; // 0x02C8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> ApproachesPlayerAkEvent; // 0x02D0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> DeliversPlayerAkEvent; // 0x02D8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> PlayerGrabsOnAkEvent; // 0x02E0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> StopGrabTransitVOAkEvent; // 0x02E8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> DeSpawnSFXAkEvent; // 0x02F8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> StartMovementSFXAkEvent; // 0x0300
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> StopMovementSFXAkEvent; // 0x0308
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> SpawnSFXAkEvent; // 0x0310
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkRtpc> TowBotSpeedRTPC; // 0x0318
	UPROPERTY(VisibleAnywhere, Instanced, Category="A2")
	TObjectPtr<UGrabbableComponent> GrabbableComponent; // 0x0320
	UPROPERTY(VisibleAnywhere, Instanced, Category="A2")
	TObjectPtr<UProjectileMovementComponent> ProjectileMovementComponent; // 0x0328
	UPROPERTY(VisibleAnywhere, Instanced, Category="A2")
	TObjectPtr<USphereComponent> SphereComponent; // 0x0330
	UPROPERTY(VisibleAnywhere, Instanced, Category="A2")
	TObjectPtr<USplineComponent> SplineComponent; // 0x0338
	UPROPERTY(VisibleAnywhere, Instanced, Category="A2")
	TObjectPtr<UStaticMeshComponent> StaticMeshComponent; // 0x0340
	UPROPERTY(VisibleAnywhere, Instanced, Category="A2")
	TObjectPtr<UA2SoundComponent> TowBotSoundComponent; // 0x0348
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float MatchPlayerAcceleration = 0.f; // 0x0370
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float MatchPlayerCloseAcceleration = 0.f; // 0x0374
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float MatchPlayerDistanceFromOwner = 0.f; // 0x0378
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float MatchPlayerRotationInterpolationSpeedInRadians = 0.f; // 0x037C
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float MaxTangentLength = 0.f; // 0x0398
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float PathDistanceAcceptanceRadius = 0.f; // 0x039C
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float SplineMovementAcceleration = 0.f; // 0x03A0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float SplineMovementDeceleration = 0.f; // 0x03A4
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float SplineMovementMaximumVelocity = 0.f; // 0x03A8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float SplineMovementRotationInterpolationSpeed = 0.f; // 0x03AC
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float ScalingOutThenDestroyDuration = 0.f; // 0x03B0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float ScalingDuration = 0.f; // 0x03C4
	UPROPERTY(EditDefaultsOnly, Category="A2")
	FA2VisualEffectsMeshProperties ScalingInEffect; // 0x03D0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	FA2VisualEffectsMeshProperties ScalingOutEffect; // 0x0460
	UPROPERTY(EditDefaultsOnly, Category="A2")
	FVector2D ScalingRange; // 0x04F0

	UFUNCTION(BlueprintPure, Category="A2")
	bool IsGrabbed() const; // thunk 0x14530a520
	UFUNCTION()
	void OnGrabbed(UGrabComponent* GrabComponent); // thunk 0x14530a6c0
	UFUNCTION()
	void OnReleased(UGrabComponent* GrabComponent); // thunk 0x14530a750
	UFUNCTION(Server, Reliable)
	void Server_SetGrabbed(const bool bNewGrabbed); // thunk 0x142f45250

	AA2TowBot();
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;
	virtual void OnRep_ReplicatedMovement() override;

	friend class UA2OutOfBoundsComponent; // BindTowBot 0x1453ED100 binds the grab / release events

protected:
	bool bPlayedGrabSound = false; // shipping +0x2F0
	FTowBotEventSignature OnTowBotGrabbed;   // shipping +0x298, broadcast by SetGrabbed(true)
	FTowBotEventSignature OnTowBotReleased;  // shipping +0x2A8, broadcast by SetGrabbed(false)
	int32 MovementState = 0;                 // shipping +0x2CC: 0..3, Tick dispatches on it (1 = released, 2 = grabbed)
	FTimerHandle ScaleOutTimerHandle;        // shipping +0x3B8
	// All non-reflected members are declared (here and below). The remaining bytes (+0x2C9..+0x2CB, +0x2F1..+0x2F7, +0x354, +0x3B4,
	// +0x3C8..+0x3CF) are padding: no access in the ctor 0x1453d5850 or any AA2TowBot function (BeginPlay, Tick and its helpers,
	// SetGrabbed, OnGrabbed/OnReleased, OnRep_ReplicatedMovement, SetPathToFollow, StartScaleOut, UA2OutOfBoundsComponent::BindTowBot).

	void SetGrabbed(bool bNewGrabbed); // shipping 0x1453f4d80

public:
	/** 0x1453E5C50: follows Path in reverse (latest point first): rebuilds the spline from the actor location through every point, tangents clamped to MaxTangentLength. */
	void SetPathToFollow(const TArray<FVector>& Path);

protected:
	float DistanceAlongPath = 0.f;   // shipping +0x380 (distance travelled along the spline)
	int32 PathPointIndex = 0;        // shipping +0x384 (last spline point reached)
	FTowBotEventSignature OnTowBotPathCompleted; // shipping +0x2B8 (broadcast when the end of the spline is reached)
	float MatchPlayerSpeed = 0.f;    // shipping +0x350
	FVector SmoothedOwnerVelocity = FVector::ZeroVector; // shipping +0x358 (owner +0xDF0 PawnVelocity, VInterpConstantTo at MatchPlayerAcceleration)
	float ScaleTimer = 0.f;          // shipping +0x3C0

	/** 0x1454034E0: scale in (state 0) / out (state 3) over ScalingDuration between ScalingRange.X and .Y. */
	void TickScaling(float DeltaSeconds);
	/** 0x145402920: hovers MatchPlayerDistanceFromOwner in front of the owner's head, facing them. */
	void TickMatchPlayer(float DeltaSeconds);
	/** 0x145403670: tows the player along the spline; at the end disables grabbing and schedules the scale-out. */
	void TickFollowPath(float DeltaSeconds);
	/** 0x1453F49F0: ScaleOutTimerHandle callback: starts scaling out (state 3) with the despawn sound. */
	void StartScaleOut();
	/** registers EffectProperties with the transform of the root, scaled by InitialScale (0x145358600 + 0x14549D2B0). */
	void AddScalingMeshEffect(const FA2VisualEffectsMeshProperties& EffectProperties);
	TArray<FVector> PathToFollow;    // shipping +0x388
};
