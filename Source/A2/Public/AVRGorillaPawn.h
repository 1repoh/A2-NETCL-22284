// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Engine/HitResult.h"
#include "GameFramework/Pawn.h"
#include "AVRGorillaPawn.generated.h"

class USceneComponent;
class USphereComponent;
class UVOIPTalker;

// shipping size 0xE00
UCLASS(Blueprintable, BlueprintType, Config=Game)
class A2_API AVRGorillaPawn : public APawn
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<USphereComponent> rootCollision; // 0x0448
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<USceneComponent> head; // 0x0450
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<USceneComponent> leftHand; // 0x0458
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<USceneComponent> rightHand; // 0x0460
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UVOIPTalker> voipTalker; // 0x0468
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float maxThrusterSpeed = 0.f; // 0x0470
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float maxBigBoosterSpeed = 0.f; // 0x0474
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float smallThrusterStrength = 0.f; // 0x0478
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float bigBoosterStrength = 0.f; // 0x047C
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float brakeStrength = 0.f; // 0x0480
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float smoothTurnSpeed = 0.f; // 0x0484

	FVRControllerState ControllerState;                 // shipping +0x320 (copied from AVRPlayerController every Tick)
	FVector ControllerHeadDelta = FVector::ZeroVector;  // shipping +0x430
	/** shipping 0x1454dba80; called by AVRPlayerController::Tick (state passed by value). */
	void SetControllerState(FVRControllerState State, const FVector& HeadDelta);

	// shipping 0x1454d71f0
	AVRGorillaPawn();

	// Overrides (primary vtable 0x14854b950 vs APawn: 0 dtor, 62 GetLifetimeReplicatedProps and 115 EndPlay are Super-only thunks
	// 0x1454ea8f0 / 0x1454e7af0 and are not declared; slots 271/282+ belong to the secondary/next vtables).
	virtual void BeginPlay() override;                                  // slot 114, 0x1454dddd0
	virtual void Tick(float DeltaSeconds) override;                     // slot 158, 0x14550b630
	virtual bool IsNetRelevantFor(const AActor* RealViewer, const AActor* ViewTarget, const FVector& SrcLocation) const override; // slot 160, 0x140b9c1f0 (return true)
	virtual void PossessedBy(AController* NewController) override;     // slot 245, 0x1454f5e60
	virtual void UnPossessed() override;                                // slot 246, 0x14550ba90

	/** 0x145504760 (0x3217 bytes): the gorilla locomotion step, called by Tick with a copy of ControllerState and ControllerHeadDelta.
	 *  A port of the "Gorilla Tag" hand locomotion (hand sphere casts, push displacement, sliding, jump from the hand velocity history)
	 *  plus thrusters / big booster / brake / gravity on Velocity. */
	void UpdateMovement(const FVRControllerState& State, const FVector& HeadDelta, float DeltaSeconds);

	// ---- Non-reflected movement state +0x488..+0xDFF (ctor 0x1454d71f0, BeginPlay, 0x145504760 and its helpers). Plain C++, declared
	// in shipping order with the shipping offsets. Names INFERRED from their use (the helpers mirror the Gorilla Tag locomotion). ----
	FVector Velocity = FVector::ZeroVector;      // +0x488 thrusters / booster / brake / gravity / jumps; applied as the root move each frame
	bool bBigBoosterHeld = false;                // +0x4A0 big booster fired; cleared once the button is released (0x1454f5f50)
	FSafeMoveUtil SafeMoveUtil;                  // +0x4A8 vtable 0x1484d6aa0, Init(0, rootCollision) by the ctor (0x1454c9350)
	float Gravity = 3.4f;                        // +0x4C0 (x100 cm/s^2)
	FTransform RootTransform;                    // +0x4D0 rootCollision ComponentToWorld cache (identity in the ctor)
	FTransform RightHandTransform;               // +0x530 rightHand ComponentToWorld cache
	FTransform LeftHandTransform;                // +0x590 leftHand ComponentToWorld cache
	float VelocityLimit = 30.000002f;            // +0x5F0 (0x41F00001) hand-velocity jump threshold (x Scale)
	float JumpMultiplier = 1.1f;                 // +0x5F4
	float UnStickDistance = 50.f;                // +0x5F8 (x Scale)
	bool bTurnedThisFrame = false;               // +0x5FC cleared at the end of every step; nothing in this class sets it
	float SlideControl = 0.00425f;               // +0x600 (0x3B8B4396)
	bool bDisableMovement = false;               // +0x604 blocks jumps; nothing in this class sets it
	float SlideVelocityLimit = 70.f;             // +0x608
	float MaxJumpSpeed = 650.f;                  // +0x60C
	float MaxArmLength = 150.f;                  // +0x610 (x Scale)
	float Scale = 1.f;                           // +0x614
	float DefaultSlideFactor = 0.03f;            // +0x618
	FHitResult LastHitInfo;                      // +0x620 every hit of the sphere casts (0x1454e50f0); the hit of FirstHandIteration
	FHitResult TempIterativeHit;                 // +0x718 IterativeCollisionSphereCast's scratch hit
	FHitResult LastHitInfoHand;                  // +0x810 last hand contact (its component tracks the touched surface)
	FHitResult UnstickHit;                       // +0x908 the hand unstick line traces
	FHitResult JunkHit;                          // +0xA00 head / FinalHandPosition casts
	FVector MovingSurfaceMovement = FVector::ZeroVector; // +0xAF8 added to the last hand positions, the velocity history and Velocity; only ever zero here
	float MaxSphereSize1 = 0.f;                  // +0xB10
	float MaxSphereSize2 = 0.f;                  // +0xB14
	FVector FirstPosition = FVector::ZeroVector; // +0xB18
	float SlideFactor = 0.03f;                   // +0xB30
	FVector MovementToProjectedAboveCollisionPlane = FVector::ZeroVector; // +0xB38
	FVector DistanceTraveled = FVector::ZeroVector; // +0xB50
	bool bDidAJump = false;                      // +0xB68
	FVector FinalPosition = FVector::ZeroVector; // +0xB70
	FVector SlideAverageNormal = FVector::ZeroVector; // +0xB88
	bool bFirstFrame = true;                     // +0xBA0 ctor and BeginPlay store 1; the first step seeds the last hand / head positions
	float StickDepth = 0.8f;                     // +0xBA4
	float MinimumRaycastDistance = 3.f;          // +0xBA8 (x Scale) hand sphere radius
	float SlipPercentage = 0.03f;                // +0xBAC
	float IceThreshold = 0.95f;                  // +0xBB0 slip above this = sliding
	float GameTimeB4 = 0.f;                      // +0xBB4 GetGameTimeSinceCreation() of the last step; not read here
	float FrameDeltaTime = 0.f;                  // +0xBB8 the step's DeltaSeconds, 0.05 when above 0.1
	float GameTimeBC = 0.f;                      // +0xBBC same value as +0xBB4; not read here
	bool bWasLeftHandTouching = false;           // +0xBC0
	bool bWasRightHandTouching = false;          // +0xBC1
	bool bWasLeftHandSlide = false;              // +0xBC2
	bool bWasRightHandSlide = false;             // +0xBC3
	uint8 UnknownBC4 = 0;                        // +0xBC4 zeroed by the ctor (word store at +0xBC3); use unknown
	FVector LastLeftHandPosition = FVector::ZeroVector;  // +0xBC8
	FVector LastRightHandPosition = FVector::ZeroVector; // +0xBE0
	FVector RigidBodyMovement = FVector::ZeroVector;     // +0xBF8
	FVector LeftHandPushDisplacement = FVector::ZeroVector;  // +0xC10
	FVector RightHandPushDisplacement = FVector::ZeroVector; // +0xC28
	FVector UnknownC40 = FVector::ZeroVector;    // +0xC40 zeroed every step, never read; use unknown
	FVector HitSurfaceWorldPoint = FVector::ZeroVector; // +0xC58 HitSurfaceLocalPoint through the last hand hit's component; not read here
	FVector HitSurfaceLocalPoint = FVector::ZeroVector; // +0xC70 last hand ImpactPoint in its component's space
	FVector LastHitImpactPoint = FVector::ZeroVector;   // +0xC88 last hand ImpactPoint
	FVector DenormalizedVelocityAverage = FVector::ZeroVector; // +0xCA0
	FVector SlideVelocity = FVector::ZeroVector;  // +0xCB8
	FVector RightHandOffset = FVector::ZeroVector; // +0xCD0 not written by the ctor (zeroed object memory)
	FVector LeftHandOffset = FVector::ZeroVector;  // +0xCE8 not written by the ctor (zeroed object memory)
	bool bLeftHandColliding = false;             // +0xD00
	bool bRightHandColliding = false;            // +0xD01
	uint8 PadD02 = 0;                            // +0xD02
	bool bLeftHandSlide = false;                 // +0xD03 (BeginPlay clears it)
	FVector LeftHandSlideNormal = FVector::ZeroVector;  // +0xD08
	bool bRightHandSlide = false;                // +0xD20 (BeginPlay clears it)
	FVector RightHandSlideNormal = FVector::ZeroVector; // +0xD28
	int32 NumHandsTouching = 0;                  // +0xD40 touching (then sliding) hand count of the step
	float RightHandSlipPercentage = 0.f;         // +0xD44
	float LeftHandSlipPercentage = 0.f;          // +0xD48
	int32 LeftHandMaterialTouchIndex = 0;        // +0xD50 always 0 here
	int32 RightHandMaterialTouchIndex = 0;       // +0xD54 always 0 here
	FVector LastHeadPosition = FVector::ZeroVector;     // +0xD58
	FVector LastOpenHeadPosition = FVector::ZeroVector; // +0xD70
	bool bNotBothHandsTouching = false;          // +0xD88 FinalHandPosition's single-hand flag of the step
	float AverageSlipPercentage = 0.f;           // +0xD8C
	FVector SurfaceDirection = FVector::ZeroVector; // +0xD90
	FVector LastPosition = FVector::ZeroVector;  // +0xDA8
	int32 VelocityIndex = 0;                     // +0xDC0 (BeginPlay resets it)
	int32 VelocityHistorySize = 6;               // +0xDC4
	FVector CurrentVelocity = FVector::ZeroVector; // +0xDC8
	TArray<FVector> VelocityHistory;             // +0xDE0 6 zero vectors from the ctor
	TArray<AActor*> OverlapActors;               // +0xDF0 SphereOverlapActors output of MaxSphereSizeForNoOverlap

private:
	// Helpers of 0x145504760 (all non-virtual, shipping addresses noted).
	FVector PositionWithOffset(const FTransform& HandTransform, const FVector& Offset) const;     // 0x1454f5cb0
	FVector GetCurrentHandPosition(const FTransform& HandTransform, const FVector& Offset) const; // 0x1454e67d0
	FVector CurrentLeftHandPosition() const;                                                     // 0x1454e6a90
	FVector CurrentRightHandPosition() const;                                                    // 0x1454e6d60
	FVector HitComponentTransformPosition(const FHitResult& Hit, const FVector& LocalPosition) const; // 0x1454e63c0
	FVector HitComponentInverseTransformPosition(const FHitResult& Hit) const;                   // 0x1454e6150
	void ApplyThrusters(float LeftThrust, float RightThrust, float DeltaSeconds);               // 0x1454fcdb0
	void ApplyBigBooster(bool bPressed);                                                         // 0x1454f5f50
	bool MaxSphereSizeForNoOverlap(float TestRadius, const FVector& CheckPosition, bool bAcceptFirstQuery, float& OutRadius); // 0x1454f16f0
	bool CollisionsSphereCast(const FVector& StartPosition, float SphereRadius, const FVector& MovementVector, FVector& OutFinalPosition, FHitResult& OutHit); // 0x1454e50f0
	bool IterativeCollisionSphereCast(const FVector& StartPosition, float SphereRadius, const FVector& MovementVector, FVector& OutEndPosition,
		bool bSingleHand, float& OutSlipPercentage, FHitResult& OutHit);                         // 0x1454f0140
	void FirstHandIteration(const FTransform& HandTransform, const FVector& HandOffset, const FVector& InLastHandPosition, bool bWasHandSlide,
		bool bWasHandTouching, FVector& OutPushDisplacement, float& OutHandSlipPercentage, bool& bOutHandSlide, FVector& InOutSlideNormal,
		bool& bOutHandColliding, int32& OutMaterialTouchIndex);                                  // 0x1454e84f0
	FVector FinalHandPosition(const FTransform& HandTransform, const FVector& HandOffset, const FVector& InLastHandPosition, bool bSingleHand,
		bool bIsHandTouching, bool& bOutHandColliding, bool bIsHandSlide, bool& bOutHandSlide, int32 CurrentMaterialIndex,
		int32& OutMaterialTouchIndex);                                                           // 0x1454e81e0
	// Inlined five times in 0x145504760 (not a shipping function): the three ComponentToWorld caches.
	void CacheComponentTransforms();
};
