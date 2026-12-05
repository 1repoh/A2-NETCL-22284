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
};
