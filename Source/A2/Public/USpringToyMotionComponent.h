// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Components/ActorComponent.h"
#include "Components/SplineMeshComponent.h"
#include "Engine/EngineTypes.h"
#include "UObject/NoExportTypes.h"
#include "USpringToyMotionComponent.generated.h"

class UMaterialInterface;
class UPropMovementComponent;
class USplineComponent;
class USplineMeshComponent;
class UStaticMesh;

// shipping size 0x1A8
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API USpringToyMotionComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TEnumAsByte<ECollisionChannel> surfaceTraceChannel; // 0x00A8
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float baseLength = 0.f; // 0x00AC
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float speed = 0.f; // 0x00B0
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool useVisualization = false; // 0x00B4
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<USplineComponent> splineComponent; // 0x00B8
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TObjectPtr<UStaticMesh> splineMesh; // 0x00C0
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TEnumAsByte<ESplineMeshAxis::Type> meshForwardAxis; // 0x00C8
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TObjectPtr<UMaterialInterface> defaultMaterial; // 0x00D0
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	bool crawling = false; // 0x00D8
	UPROPERTY(Instanced)
	TObjectPtr<UPropMovementComponent> movement; // 0x00E0
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FVector crawlingForward; // 0x00E8
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FVector crawlingNormal; // 0x0100
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FVector surfacePoint0; // 0x0118
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FVector surfacePoint1; // 0x0130
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FVector surfacePoint2; // 0x0148
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FVector interpolationPoint1; // 0x0160
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FVector interpolationPoint2; // 0x0178
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	float interpolationParam = 0.f; // 0x0190
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="A2")
	bool swapSplineOrder = false; // 0x0194
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="A2")
	TArray<TObjectPtr<USplineMeshComponent>> splineMeshes; // 0x0198

	UFUNCTION(BlueprintCallable, Category="A2")
	void CheckForNewSurfaces(); // thunk 0x145342660
	UFUNCTION(BlueprintCallable, Category="A2")
	void ReceiveCollision(const FVector& hitPoint, const FVector& hitNormal); // thunk 0x145342c20
	UFUNCTION(BlueprintCallable, Category="A2")
	void ReceiveGrab(); // thunk 0x145342d10
	UFUNCTION(BlueprintCallable, Category="A2")
	void UpdateSplineMeshN(); // thunk 0x1453447e0


	USpringToyMotionComponent();
	virtual void BeginPlay() override; // 0x1453e0d20
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override; // 0x145400a80
};
