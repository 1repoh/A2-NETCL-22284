// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "AA2ToolBase.h"
#include "Engine/HitResult.h"
#include "AA2TetherTool.generated.h"

class UArrowComponent;
class UPhysicsConstraintComponent;
class USceneComponent;
class USphereComponent;

// shipping size 0x448
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AA2TetherTool : public AA2ToolBase
{
	GENERATED_BODY()

public:
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnTetherMaxDistanceChanged, float, NewMaxDistance);
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UArrowComponent> ArrowComponent; // 0x0300
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	float HeldTetherMaxDistance = 0.f; // 0x0308
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	float SpoolRate = 0.f; // 0x030C
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	ETetherDeployMethod DeployMethod; // 0x0310
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	float FiredTetherMaxDistance = 0.f; // 0x0314
	UPROPERTY(BlueprintAssignable)
	FOnTetherMaxDistanceChanged OnTetherMaxDistanceChanged; // 0x0318
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<USphereComponent> TetherAttachPoint; // 0x0328
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<USceneComponent> TetherTracePreviewComponent; // 0x0330
	UPROPERTY(ReplicatedUsing=OnRep_WallHit)
	FHitResult WallHit; // 0x0338
	UPROPERTY(Instanced)
	TObjectPtr<UPhysicsConstraintComponent> PhysicsConstraint; // 0x0438
	UPROPERTY(ReplicatedUsing=OnRep_AdjustedMaxDistance)
	float AdjustedMaxDistance = 0.f; // 0x0440

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UFUNCTION()
	void OnRep_AdjustedMaxDistance(); // thunk 0x1453040f0
	UFUNCTION()
	void OnRep_WallHit(); // thunk 0x145304130
	UFUNCTION(Server, Reliable)
	void ServerSetTetherAttached(const FHitResult& HitResult); // thunk 0x145304660
	UFUNCTION(Server, Reliable)
	void ServerDestroy(); // thunk 0x143ae4020
	UFUNCTION(Server, Unreliable)
	void ServerSetAdjustedMaxDistance(float NewMaxDistance); // thunk 0x1453045d0

	// ---- native (vtable 0x1484b5c18) ----
	AA2TetherTool(const FObjectInitializer& ObjectInitializer); // 0x145495540
	virtual void BeginPlay() override;                       // slot 114, 0x1454a0400
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override; // slot 115, 0x1454a9ba0
	virtual void Tick(float DeltaSeconds) override;          // slot 158, 0x1454cc3a0
	virtual void AttachToPawn() override;                    // slot 229, 0x1454a01f0
	virtual bool HasActiveGrabComponent(bool bSuperRelevant) const override; // slot 230, 0x1454b3cd0
	virtual bool Unknown231() const override;                // slot 231, 0x1454a29a0 (bTetherAttached)
	virtual void OnTriggerPressed() override;                // slot 232, 0x1454ba800
	virtual void OnTriggerReleased() override;               // slot 233, 0x1454ba860
	virtual void OnGrabbed(UGrabComponent* GrabComponent) override;  // slot 234, 0x1454b7d40
	virtual void OnReleased(UGrabComponent* GrabComponent) override; // slot 235, 0x1454b9a40

protected:
	/** 0x1454c9040 (OnRep_WallHit, ServerSetTetherAttached, the trigger handlers): non-authority forwards Hit to the server, then WallHit = Hit
	 *  and the tether attaches (blocking hit) or releases. */
	void ApplyWallHit(const FHitResult& Hit);
	/** 0x1454a6c10 ("Deploying tether"). */
	void AttachTether();
	/** 0x1454c13c0 ("Retracting tether"). */
	void ReleaseTether();
	/** 0x1454ce130: while attached, the holder is pulled toward the attach point by 10x the excess over AdjustedMaxDistance (pawn
	 *  ConstantAcceleration +0x1C38), and a pawn the attach point hangs on gets the opposite pull. */
	void ApplyTetherForce();
	/** 0x1454c7460 (also the body of OnRep_AdjustedMaxDistance 0x1454ba0d0): a locally held client forwards the value to the server. */
	void SetAdjustedMaxDistance(float NewMaxDistance);
	/** 0x1454a7cd0: visibility trace of Distance along the arrow; a hit becomes WallHit and shows the preview point (arrow yellow), a miss
	 *  clears WallHit and hides it (arrow red). Returns whether it hit. */
	bool UpdateTracePreview(float Distance);

	bool bTetherAttached = false; // shipping +0x430
};
