// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Engine/HitResult.h"
#include "GameFramework/MovementComponent.h"
#include "UA2LODChild.h"
#include "UObject/NoExportTypes.h"
#include "NetVarRef.h"
#include "UPropMovementComponent.generated.h"

class ABallSimManager;
class UA2GravityComponent;
class UA2LODComponent;
class UCurveFloat;
class USceneComponent;

// shipping size 0x910
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UPropMovementComponent : public UMovementComponent, public IA2LODChild
{
	GENERATED_BODY()
	friend class ABallSimManager; // ball sim frame step (ABallSimManagerSimulate.cpp) reads and writes the movement / ownership state

public:
	void SetInBallSim(bool bInSim) { bSuspendTickRegistration = bInSim; } // shipping 0x1453f5950 (+0x4D0)
	bool IsInBallSim() const { return bSuspendTickRegistration; }
	/** shipping 0x1453f57e0: adds a ball-sim contact velocity to PendingWorldVelocity, clamped to the largest single push seen (+0x26C). */
	void AddQueuedVelocity(const FVector& DeltaVelocity);
	/** shipping 0x145403fc0: safeMoveUtil move of the updated component (keeping its rotation), with the hit quantized to 0.01 so every
	 *  machine running the ball sim gets the same result. */
	void BallSimSafeMove(FHitResult& OutHit, const FVector& Delta, bool bSweep);
public:
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FRollDelegate, const FHitResult&, ImpactResult, const FVector&, ImpactVelocity);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnBounceDelegate, const FHitResult&, ImpactResult, const FVector&, ImpactVelocity);
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool bTickWithSubsystem = false; // 0x0120
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool bRegisterWithManager = false; // 0x0121
	UPROPERTY(BlueprintReadWrite, Category="A2")
	bool bShouldUpdate = false; // 0x0122
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool bLogCollisionDebugInfo = false; // 0x0123
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float InitialSpeed = 0.f; // 0x0124
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool isSphere = false; // 0x0128
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float MaxSpeed = 0.f; // 0x012C
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float MaxAngularSpeed = 0.f; // 0x0130
	UPROPERTY(BlueprintReadOnly, Category="A2")
	int32 bounces = 0; // 0x0134
	UPROPERTY(BlueprintReadOnly, Category="A2")
	int32 hits = 0; // 0x0138
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TEnumAsByte<EPropBouncePhysicsMode> BounceMode; // 0x013C
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TEnumAsByte<EPropMassMode> MassDistribution; // 0x013D
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float KineticFriction = 0.f; // 0x0140
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float StaticFriction = 0.f; // 0x0144
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="A2")
	float MomentOfInertia = 0.f; // 0x0148
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float CrossSpinCurveStrength = 0.f; // 0x014C
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float CrossSpinAngularDecayFactor = 0.f; // 0x0150
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FHitResult LastRollingHit; // 0x0158
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 bRotationFollowsVelocity : 1; // 0x0250
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 bRotationRemainsVertical : 1; // 0x0250
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool bApplyMagnusEffect = false; // 0x0251
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 bInitialVelocityInLocalSpace : 1; // 0x0252
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 bForceSubStepping : 1; // 0x0252
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 bSimulationEnabled : 1; // 0x0252
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 bSweepCollision : 1; // 0x0252
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 bIsHomingProjectile : 1; // 0x0252
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool bBounceAngleAffectsFriction = false; // 0x0253
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="A2")
	uint8 bIsSliding : 1; // 0x0254
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="A2")
	uint8 bIsRolling : 1; // 0x0254
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="A2")
	uint8 bMovementMissedSurface : 1; // 0x0254
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 bInterpMovement : 1; // 0x0254
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 bInterpRotation : 1; // 0x0254
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool bFrictionAffectsBounceDirection = false; // 0x0255
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool bUseSlidingFriction = false; // 0x0256
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool bUseSurfacePhysicsMaterials = false; // 0x0257
	UPROPERTY()
	TObjectPtr<ABallSimManager> BallSimManager; // 0x0260
	UPROPERTY(Instanced)
	TObjectPtr<UA2GravityComponent> gravityComponent; // 0x04D8
	UPROPERTY(VisibleInstanceOnly, BlueprintReadWrite, Category="A2")
	FVector AngularVelocity; // 0x04E0
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="A2")
	float PreviousHitTime = 0.f; // 0x04F8
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="A2")
	FVector PreviousHitNormal; // 0x0500
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="A2")
	FVector PreviousRollingNormal; // 0x0518
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float GravityScale = 0.f; // 0x0560
	UPROPERTY(BlueprintReadOnly, Category="A2")
	float GlobalGravityScale = 0.f; // 0x0564
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float RollingGravityMultiplier = 0.f; // 0x0568
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 bGravityEnabled : 1; // 0x056C
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float EffectiveDrag = 0.f; // 0x0570
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float MaxDragAcceleration = 0.f; // 0x0574
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float Restitution = 0.f; // 0x0578
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TObjectPtr<UCurveFloat> RestitutionFactorSpeedCurve; // 0x0580
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float Friction = 0.f; // 0x0588
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float RollingFriction = 0.f; // 0x058C
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float RollingNormalAlignmentThresholdDegrees = 0.f; // 0x0590
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="A2")
	float RollingNormalAlignmentDotThreshold = 0.f; // 0x0594
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float MagnusEffectFactor = 0.f; // 0x0598
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float AngularDamping = 0.f; // 0x059C
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float AngularDampingWhenStopped = 0.f; // 0x05A0
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float AirDensity = 0.f; // 0x05A4
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float EffectiveRadius = 0.f; // 0x05A8
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float EffectiveMass = 0.f; // 0x05AC
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float MinFrictionFraction = 0.f; // 0x05B0
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float RollingBounceSpeedThreshold = 0.f; // 0x05B4
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float RollingBufferSpeed = 0.f; // 0x05B8
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float RollingBufferDistance = 0.f; // 0x05BC
	UPROPERTY(BlueprintAssignable)
	FOnBounceDelegate OnBounce; // 0x05C0
	UPROPERTY(BlueprintAssignable)
	FRollDelegate OnRollingBegin; // 0x05D0
	UPROPERTY(BlueprintAssignable)
	FRollDelegate OnRollingEnd; // 0x05E0
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float FrictionBounceScale = 0.f; // 0x05F0
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float SpinBounceFrictionScale = 0.f; // 0x05F4
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float HomingAccelerationMagnitude = 0.f; // 0x05F8
	UPROPERTY(VisibleInstanceOnly, BlueprintReadWrite, Category="A2")
	TWeakObjectPtr<USceneComponent> HomingTargetComponent; // 0x05FC
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float MaxSimulationTimeStep = 0.f; // 0x0604
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 MaxSimulationIterations = 0; // 0x0608
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 BounceAdditionalIterations = 0; // 0x060C
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float InterpLocationTime = 0.f; // 0x0610
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float InterpRotationTime = 0.f; // 0x0614
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float InterpLocationMaxLagDistance = 0.f; // 0x0618
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float InterpLocationSnapToTargetDistance = 0.f; // 0x061C
	UPROPERTY()
	FSafeMoveUtil safeMoveUtil; // 0x06C8
	UPROPERTY(Instanced)
	TObjectPtr<UA2LODComponent> LODComponent; // 0x06E0

	UFUNCTION(BlueprintPure, Category="A2")
	bool IsGravityEnabled() const; // thunk 0x145405820
	UFUNCTION(BlueprintPure, Category="A2")
	bool IsInterpolationComplete() const; // thunk 0x145405850
	UFUNCTION(BlueprintPure, Category="A2")
	FVector LimitVelocity(const FVector& NewVelocity) const; // thunk 0x1437b3fb0
	UFUNCTION(BlueprintCallable, Category="A2")
	void MoveInterpolationTarget(const FVector& NewLocation, const FRotator& NewRotation); // thunk 0x145405890
	UFUNCTION(BlueprintCallable, Category="A2")
	void ResetInterpolation(); // thunk 0x145405980
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetGravityEnabled(uint8 enable); // thunk 0x1454059a0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetInterpolatedComponent(USceneComponent* Component); // thunk 0x145405a30
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetVelocityInLocalSpace(const FVector& NewVelocity); // thunk 0x1437b98e0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetVelocityInWorldSpace(const FVector& NewVelocity); // thunk 0x145405ac0

	UPropMovementComponent();

	// Same values as UProjectileMovementComponent::EHandleBlockingHitResult (protected in the engine)
	enum class EHandleBlockingHitResult : uint8
	{
		Deflect,
		AdvanceNextSubstep,
		Abort,
	};

	// UObject / UActorComponent / UMovementComponent overrides
	virtual void PostLoad() override;
	virtual void Activate(bool bReset = false) override;
	virtual void Deactivate() override;
	virtual void InitializeComponent() override;
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	virtual void TickComponent(float DeltaTime, enum ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	virtual void OnComponentDestroyed(bool bDestroyingHierarchy) override;
	virtual float GetGravityZ() const override;
	virtual float GetMaxSpeed() const override { return MaxSpeed; }
	virtual void UpdateTickRegistration() override;
	virtual void HandleImpact(const FHitResult& Hit, float TimeSlice = 0.f, const FVector& MoveDelta = FVector::ZeroVector) override;

	// Game virtuals (forked from UProjectileMovementComponent). Shipping vtable slots 181..197.
	// Slot 181 = SetVelocityInLocalSpace, 182 = SetVelocityInWorldSpace, 187 = SetInterpolatedComponent,
	// 188 = MoveInterpolationTarget, 189 = ResetInterpolation (UFUNCTIONs above, virtual in shipping).
	virtual bool CheckStillInWorld();                                                                 // slot 183
	virtual FVector ComputeRollingFrictionVelocity(const FVector& InVelocity, const FVector& Normal, float Friction, float DeltaTime) const; // slot 184 (name from behavior)
	virtual FVector ComputeVelocity(FVector InitialVelocity, float DeltaTime) const;                 // slot 185
	virtual bool ShouldUseSubStepping() const;                                                        // slot 186
	virtual EHandleBlockingHitResult HandleBlockingHit(const FHitResult& Hit, float TimeTick, const FVector& MoveDelta, float& SubTickTimeRemaining); // slot 190
	virtual bool HandleDeflection(FHitResult& Hit, const FVector& OldVelocity, const uint32 NumBounces, float& SubTickTimeRemaining); // slot 191
	virtual bool HandleSliding(FHitResult& Hit, float& SubTickTimeRemaining);                       // slot 192
	virtual FVector ComputeBounceResult(const FHitResult& Hit, float TimeSlice, const FVector& MoveDelta); // slot 193
	virtual FVector ComputeMoveDelta(const FVector& InVelocity, float DeltaTime) const;             // slot 194
	virtual FVector ComputeAcceleration(const FVector& InVelocity, float DeltaTime) const;         // slot 195
	virtual FVector ComputeHomingAcceleration(const FVector& InVelocity, float DeltaTime) const;   // slot 196
	virtual void TickInterpolation(float DeltaTime);                                                // slot 197

	USceneComponent* GetInterpolatedComponent() const { return InterpolatedComponentPtr.Get(); }

	// shipping 0x1453ea790 (mc helper #30): returns gravityComponent (+0x4D8), caching the owner's UA2GravityComponent on first successful lookup.
	UA2GravityComponent* GetGravityComponent();

protected:
	// Non-reflected members (shipping offsets)
	int32 LODChildIndex = 0;              // shipping +0x118 (IA2LODChild data, purpose unverified)
	bool bLODChildEnabled = true;         // shipping +0x11C (purpose unverified)
	float UnknownFloat25C = 0.011f;       // shipping +0x25C: BounceMode 3 (Daish) spin-about-normal loss per unit of impact speed (ComputeBounceResult)
	bool bSimpleRolling = false;          // shipping +0x258: !bUseSurfacePhysicsMaterials && BounceMode != 2, set each tick; rolling friction once per tick
	bool bSlerpRotationOnHit = true;      // shipping +0x259: a blocking hit slerps the rotation to Hit.Time; spin is integrated every sub-step
	bool bInterpolationComplete = true;   // shipping +0x268 bit0
	bool bSuspendTickRegistration = false;// shipping +0x4D0 (checked in UpdateTickRegistration); also the "in ball sim" flag
	float VelocitySetTime = 0.f;                           // shipping +0x26C (largest queued push, AddQueuedVelocity clamps PendingWorldVelocity to it; zeroed when PendingWorldVelocity is applied)
	FNetVarSubscriptionHandle BallSettingsSubscriptions[19];        // shipping +0x270..+0x4CF (config.ballSettings bindings made in BeginPlay, stride 0x20)
	FVector PreviousUpdatedLocation = FVector::ZeroVector; // shipping +0x530 (updated component location at tick start)
	FVector PendingWorldVelocity = FVector::ZeroVector;    // shipping +0x548 (applied through SetVelocityInWorldSpace on the next tick)
	FVector PendingForce = FVector::ZeroVector;            // shipping +0x620 (added in ComputeAcceleration)
	FVector PendingForceThisTick = FVector::ZeroVector;    // shipping +0x6B0 (accumulated force, moved into PendingForce at tick start)
	bool bCCDEnabled = false;                              // shipping +0x6E8 (CCD on beyond 500 units of LOD distance while simulating)
	FVector DebugMoveDelta[2];                             // shipping +0x6F0 / +0x708 (first two sub-steps, GPropMovementDebugCapture)
	FHitResult DebugHit[2];                                // shipping +0x720 / +0x818
	FVector InterpLocationOffset = FVector::ZeroVector;    // shipping +0x638
	FVector InterpInitialLocationOffset = FVector::ZeroVector; // shipping +0x650
	TWeakObjectPtr<USceneComponent> InterpolatedComponentPtr; // shipping +0x668
	FQuat InterpRotationOffset = FQuat::Identity;          // shipping +0x670
	FQuat InterpInitialRotationOffset = FQuat::Identity;   // shipping +0x690

	FVector GetGravityAcceleration() const; // shipping 0x1453ea680
	float GetGravityStrength() const;        // shipping 0x1453ea830
	static float SurfaceRollingFriction(uint8 SurfaceType); // shipping 0x1453eb530
	void UpdateSurfaceSpin(float TimeTick, float Kinetic, float Static); // BounceMode block inlined in 0x1453fd770
};
