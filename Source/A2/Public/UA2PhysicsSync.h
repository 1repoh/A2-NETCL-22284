// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Components/ActorComponent.h"
#include "UA2PhysicsSync.generated.h"

class AA2PhysicsSyncHelper;
class AActor;
class UA2LODComponent;
class UGrabbableComponent;
class UPrimitiveComponent;
class UPropMovementComponent;
class USceneComponent;

// shipping size 0x240
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UA2PhysicsSync : public UActorComponent
{
	GENERATED_BODY()
	friend class ABallSimManager; // ball sim frame step (ABallSimManagerSimulate.cpp) reads and writes the movement / ownership state
	friend class AVRPawn; // Theo-approved: AVRPawn RPCs call OnRep_Data / ApplyServerData (shipping 0x14543C900, 0x145503050)
	friend class UGrabComponent; // Theo-approved: UGrabComponent calls IsOwningActor (0x145430b60) and the claim 0x145448600
	friend class ADiscEntity; // ADiscEntity::Freeze (0x14536f310) calls SendLatestData after SetOwnershipData
	friend class UPropMovementManagerComponent; // Theo-approved: UpdatePriorityProps (shipping 0x145405000) calls HasLocalAuthority 0x145430a70

public:
	UPROPERTY(Instanced)
	TObjectPtr<UPropMovementComponent> propMovement; // 0x00A8
	UPROPERTY(Instanced)
	TObjectPtr<UPrimitiveComponent> primitiveComp; // 0x00B0
	UPROPERTY()
	float SleepTimer = 0.f; // 0x00B8
	// Non-reflected state (shipping offsets)
	bool bAllowAuthorityOverride = false;      // shipping +0xBC: set while the prop is in a ball rollback simulation (SetInBallSim); ORed with HasLocalAuthority() in OnRep_Data
	bool bAllowSleep = true;                   // shipping +0xBD
	uint8 Pad_00BE[0x2] = {};
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing=OnRep_Data, Category="A2")
	FReplicatedPhysicsObjectData PhysicsSyncRepData; // 0x00C0
	bool bRecentlyHeld = false;                // shipping +0x148 (held, or released <= 0.2s ago)
	UPROPERTY(EditDefaultsOnly, Category="A2")
	bool bForceLODSimOff = false; // 0x0149
	uint8 Pad_014A[0x2] = {};
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float ForceLODSimOffAboveDistance = 0.f; // 0x014C
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float SleepBelowSpeed = 0.f; // 0x0150
	bool bFullyThrown = false;                 // shipping +0x154
	uint8 Pad_0155[0x3] = {};
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float FullyThrownAboveDistance = 0.f; // 0x0158
	uint8 Pad_015C[0x4] = {};
	double LastOwnershipTimestamp = 0.0;       // shipping +0x160
	double OwnershipChangeWorldTime = 0.0;     // shipping +0x168
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float PossessionChangeAboveSpeed = 0.f; // 0x0170
	// shipping +0x178..+0x1A0: unidentified container with a non-trivial dtor (sub_140FBE2D0), reset via sub_140FDA4B0 on sleep.
	uint8 Pad_0174[0x30] = {};
	float LerpToRepDataRate = 10.f;            // shipping +0x1A4
	int32 SleepFramesThreshold = 100;          // shipping +0x1A8
	int32 SleepFrameCounter = 0;               // shipping +0x1AC
	int32 SyncMode = 0;                        // shipping +0x1B0 (0 = follow helper, 1 = attached to hand, 2 = lerp to rep data)
	uint8 Pad_01B4[0x4] = {};
	double TimeSinceHeld = 0.0;                // shipping +0x1B8
	double TimeSinceReleased = 0.0;            // shipping +0x1C0
	double ReleaseTimestamp = 0.0;             // shipping +0x1C8
	bool bSavedSimulatePhysics = false;        // shipping +0x1D0
	bool bSavedNotifyRigidBodyCollision = false; // shipping +0x1D1
	uint8 Pad_01D2[0x6] = {};
	UPROPERTY(Instanced)
	TObjectPtr<UGrabbableComponent> grabbableComp; // 0x01D8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float maxOverrideLocalOwnerPingSeconds = 0.f; // 0x01E0
	float LocalOwnerPingOverride = -1.f;       // shipping +0x1E4 (world time of a local ownership claim)
	bool bUnknown1E8 = false;                  // shipping +0x1E8
	uint8 Pad_01E9[0xF] = {};
	UPROPERTY(Instanced)
	TObjectPtr<USceneComponent> currentHand; // 0x01F8
	UPROPERTY()
	TObjectPtr<AActor> currentOwner; // 0x0200
	int32 LastHitsCount = 0;                   // shipping +0x208
	bool bLerpToHelper = false;                // shipping +0x20C
	uint8 Pad_020D[0x3] = {};
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float LerpCorrectionMinDistanceThreshold = 0.f; // 0x0210
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float LerpCorrectionMaxDistanceThreshold = 0.f; // 0x0214
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float catchupRate = 0.f; // 0x0218
	float SnapToHelperDistance = 5.f;          // shipping +0x21C
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float maxExtrapolationTime = 0.f; // 0x0220
	uint8 Pad_0224[0x4] = {};
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TSubclassOf<AA2PhysicsSyncHelper> physicsSyncHelperClass; // 0x0228
	UPROPERTY()
	TObjectPtr<AA2PhysicsSyncHelper> physicsSyncHelper; // 0x0230
	UPROPERTY(Instanced)
	TObjectPtr<UA2LODComponent> LODComponent; // 0x0238

	UA2PhysicsSync();

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	virtual void SetComponentTickEnabled(bool bEnabled) override;
	/** shipping 0x1454415e0: entering or leaving a ball rollback simulation (ABallSimManager). */
	void SetInBallSim(bool bInSim);
	/** shipping 0x145448600: claim local physics ownership (restores the saved collision flags on non-authority, stamps the claim time). */
	void ClaimLocalOwnership();

	// shipping 0x1454410f0 (10 callers): writes the ownership part of PhysicsSyncRepData and marks it dirty.
	void SetOwnershipData(AActor* NewOwner, bool bIsHolding, bool bIsLeftHandHeld, double Timestamp);


protected:
	bool HasLocalAuthority() const;                         // shipping 0x145430a70
	FReplicatedPhysicsObjectData BuildLatestData() const;   // 0x145425040
	void ApplyServerData(const FReplicatedPhysicsObjectData& Data); // 0x145415b30
	/** 0x1454137F0: LastOwnershipTimestamp = replicated timestamp; ForceNetUpdate on authority. */
	void RecordOwnershipTimestamp();
	float LastPlayerHitTime = 0.f; // shipping +0x190 (stored as world time + 0.5 after a reported hit; read as a double in shipping)

	UFUNCTION(BlueprintCallable, Category="A2")
	bool IsOwningActor(); // thunk 0x1452ef410
	UFUNCTION()
	void OnRep_Data(); // thunk 0x1452ef7a0
	UFUNCTION()
	void SendLatestData(); // thunk 0x1452f0060
	UFUNCTION(BlueprintCallable, Category="A2")
	void ServerReclaimOwnership(); // thunk 0x1452f0080

public:
	/** shipping +0x178: native multicast broadcast (0x140FDA4B0) when the prop falls asleep in TickComponent. ADiscEntity::BeginPlay
	 *  binds a lambda (vtable 0x148553A18, ExecuteIfSafe 0x14536F150) that broadcasts the disc's OnGoToSleep. */
	FSimpleMulticastDelegate OnGoToSleepNative;
};
