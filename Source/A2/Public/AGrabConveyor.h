// @reconstructed ctor 0x1453d6d90, BeginPlay 0x1453dda90, EndPlay 0x1453e82e0
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Actor.h"
#include "UObject/NoExportTypes.h"
#include "AGrabConveyor.generated.h"

class UGrabbableComponent;
class UMaterialInterface;
class USceneComponent;
class USplineComponent;
class UStaticMesh;
class UStaticMeshComponent;

// shipping size 0x300
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AGrabConveyor : public AActor
{
	GENERATED_BODY()

public:
	// shipping ctor 0x1453d6d90 (ictor 0x145325950); default ctor, AActor::AActor() 0x1434ee930 fetches the initializer
	AGrabConveyor();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float MaxDrawDistance = 0.f; // 0x0298
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UGrabbableComponent> GrabbableComponent; // 0x02A0
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<USplineComponent> SplineComponent; // 0x02A8
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Transient, Category="A2")
	TObjectPtr<UStaticMesh> FinalStaticMesh; // 0x02B0
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UStaticMeshComponent> FinalStaticMeshComponent; // 0x02B8
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TObjectPtr<UMaterialInterface> MaterialToUse; // 0x02C0
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float Speed = 0.f; // 0x02C8
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool bGrindRail = false; // 0x02CC
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	bool bAutomaticallyMergeMesh = false; // 0x02CD
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FVector Direction; // 0x02D0
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FVector Result; // 0x02E8

	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	// 0x1453d97a0 (the +0x2E0 hook body): velocity along the spline at HandLocation for the player velocity
	FVector ComputeConveyorVelocity(const FVector& HandLocation, const FVector& PlayerVelocity);
	UFUNCTION(BlueprintCallable, Category="A2")
	void ConnectToGrabbable(USceneComponent* SceneComponent); // thunk 0x1453266f0
	UFUNCTION(BlueprintCallable, Category="A2")
	bool IsGrindRail(); // thunk 0x145326b20
};
