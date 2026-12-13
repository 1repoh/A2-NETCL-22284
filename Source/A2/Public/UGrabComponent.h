// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Components/ActorComponent.h"
#include "UObject/NoExportTypes.h"
#include "UGrabComponent.generated.h"

class AVRPawn;
class UA2PhysicsSync;
class UGrabbableComponent;
class UHapticFeedbackEffect_Base;
class UPrimitiveComponent;
class USceneComponent;
class UVelocityTracker;

// shipping size 0x1B0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UGrabComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UGrabComponent(); // ctor 0x145499b20
	UPROPERTY(Instanced)
	TObjectPtr<UGrabbableComponent> currentGrabbable; // 0x00C0
	UPROPERTY(BlueprintReadOnly, Category="A2")
	TObjectPtr<AVRPawn> Pawn; // 0x00C8
	UPROPERTY(BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<USceneComponent> HandScene; // 0x00D0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UHapticFeedbackEffect_Base> hapticGrab; // 0x00D8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UHapticFeedbackEffect_Base> hapticForceRelease; // 0x00E0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float hapticScale = 0.f; // 0x00E8
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	bool isLeftHand = false; // 0x00EC
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float grabQueryRadius = 0.f; // 0x00F0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	FVector grabSphereOffset; // 0x00F8
	UPROPERTY(Instanced)
	TObjectPtr<UVelocityTracker> velTracker; // 0x0180
	UPROPERTY()
	TArray<TObjectPtr<UPrimitiveComponent>> potentialGrabs; // 0x0188
	UPROPERTY(Instanced)
	TObjectPtr<UA2PhysicsSync> queuedToGrabPhysics; // 0x01A0

	UFUNCTION(BlueprintCallable, Category="A2")
	void ForceRelease(bool startingNewGrab, bool doForcedHaptics); // thunk 0x1453268a0
	UFUNCTION(BlueprintPure, Category="A2")
	UGrabbableComponent* GetGrabbedObject() const; // thunk 0x1434b6c80
	UFUNCTION(BlueprintCallable, Category="A2")
	void ProcessGrab(bool validGrabInput, bool validReleaseInput, bool overrideGrab); // thunk 0x145327830
	UFUNCTION(BlueprintCallable, Category="A2")
	void ProcessRelease(bool validReleaseInput); // thunk 0x145327960
	UFUNCTION(BlueprintCallable, Category="A2")
	bool TryGrab(UGrabbableComponent* grabbable); // thunk 0x145328110

	// shipping 0x1454d14e0: core release routine (ForceRelease / ProcessRelease / TryGrab call it). Returns false when nothing was held.
	bool ReleaseGrabbed(bool bStartingNewGrab);

	// Non-reflected members AVRPawn calls directly (pawn helper #8; names inferred from behavior)
	bool IsClimbing() const;                // shipping 0x1454B0AF0: holding a climbable grabbable (+0x261)
	bool IsHolding() const;                 // shipping 0x1454B31A0: currentGrabbable != nullptr
	bool IsHoldingChannel15Object() const;  // shipping 0x1454B31B0: held object's owner primitive has object type 15 (ECC_GameTraceChannel2)
	FVector GetHandLocation() const;        // shipping 0x1454ADA50: HandScene world location
	/** shipping 0x1454BD4B0 (name inferred): refills potentialGrabs with a sphere overlap (grabQueryRadius) at HandScene * grabSphereOffset over
	 *  WorldDynamic, WorldStatic (only when bIncludeStatic) and channel 15, ignoring the owner. Called by the pawn's movement update. */
	void UpdatePotentialGrabs(bool bIncludeStatic);
	/** shipping 0x1454BCC10 (name inferred): a held channel-15 prop follows the hand (swept, sliding along a blocking hit); the grip breaks
	 *  beyond 40 cm. Called by the pawn's movement update. */
	void UpdateHeldObject();

	// Non-reflected state (shipping offsets)
	// Throw limits read by DetachGrabbable 0x1454a8f10 (names inferred); defaults from the ctor 0x145499b20.
	float MaxThrowSpeed = 1900.f;               // shipping +0xA8 final release speed cap
	float MaxThrowContributionSpeed = 1500.f;   // shipping +0xAC cap of the hand/controller part of the throw
	float MaxPawnVelocityContribution = 400.f;  // shipping +0xB0 cap of the pawn velocity added to the throw
	float ThrowBoostStartSpeed = 500.f;         // shipping +0xB4 throws faster than this are boosted ...
	float ThrowBoostFullSpeed = 1000.f;         // shipping +0xB8 ... up to activeGrabConfig->throwSpeedMultiplier at this speed
	bool bGrabLatched = false;        // shipping +0x110 (set on release, cleared by a release input; blocks re-grab while held down)
	FTransform GrabOffset;            // shipping +0x120 (0x60 bytes, from ComputeGrabOffset)
	bool bRequireGrabLineOfSight = false; // shipping +0x198 (FindBestGrabbable runs the 0x1454b2250 check on fallback primitives when set; writer not identified)
	float QueuedGrabTime = 0.f;       // shipping +0x19C (world time when queuedToGrabPhysics was set)

private:
	// AVRPawn::UpdateClimbing 0x1454F6C50 calls ComputeGrabOffset directly (Theo grant, mc helper #50).
	friend class UA2HeartCoreComponent; // HandleHeartBallSpawned 0x1454b0ab0 tail-jumps into GrabOrSwap
	friend class AVRPawn;
	bool GrabOrSwap(UGrabbableComponent* Grabbable);                        // shipping 0x1454abe20
	UGrabbableComponent* FindOverrideGrabbable(bool bForce);                // shipping 0x1454bb270
	UGrabbableComponent* FindBestGrabbable();                               // shipping 0x1454bae40
	UGrabbableComponent* GetGrabbableForPrimitive(UPrimitiveComponent* Primitive) const; // shipping 0x1454ad800
	bool CanReachPrimitive(UPrimitiveComponent* Primitive);                 // shipping 0x1454b2250 (grab edge check)
	FTransform ComputeGrabOffset(UGrabbableComponent* Grabbable);           // shipping 0x1454a4970
	void AttachGrabbable(UGrabbableComponent* Grabbable);                   // shipping 0x1454bb3e0
	void DetachGrabbable(UGrabbableComponent* Grabbable, bool bStartingNewGrab); // shipping 0x1454a8f10 (the throw)
	// shipping 0x145448600: a UA2PhysicsSync member in shipping (local ownership claim); kept here via the friend grant until its owner declares it.
	static void ClaimLocalPhysicsOwnership(UA2PhysicsSync* Sync);
};
