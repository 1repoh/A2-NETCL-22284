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

protected:
	bool bPlayedGrabSound = false; // shipping +0x2F0
	FTowBotEventSignature OnTowBotGrabbed;   // shipping +0x298, broadcast by SetGrabbed(true)
	FTowBotEventSignature OnTowBotReleased;  // shipping +0x2A8, broadcast by SetGrabbed(false)
	int32 MovementState = 0;                 // shipping +0x2CC: 0..3, Tick dispatches on it (1 = released, 2 = grabbed)
	FTimerHandle ScaleOutTimerHandle;        // shipping +0x3B8
	// many more non-reflected members up to +0x500 (TODO)

	void SetGrabbed(bool bNewGrabbed); // shipping 0x1453f4d80
};
