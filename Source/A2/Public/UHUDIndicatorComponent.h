// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Components/ActorComponent.h"
#include "UObject/NoExportTypes.h"
#include "UHUDIndicatorComponent.generated.h"

class APlayerRenderer;
class UMaterialBillboardComponent;
class UMaterialInstanceDynamic;
class UMaterialInterface;

// shipping size 0x170
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UHUDIndicatorComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool bSubsystemTickEnabled = false; // 0x00A8
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float HUDDistance = 0.f; // 0x00AC
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FVector2D onscreenAreaEllipseRadii; // 0x00B0
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FVector2D offscreenEdgeEllipseRadii; // 0x00C0
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FVector2D onscreenBaseSize; // 0x00D0
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FVector2D offscreenBaseSize; // 0x00E0
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool placeOnscreenIndicatorAtTargetWorldPos = false; // 0x00F0
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float behindHorizontalAngleBiasLimitDegrees = 0.f; // 0x00F4
	UPROPERTY()
	float behindHorizontalAngleBiasLimit = 0.f; // 0x00F8
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TObjectPtr<UMaterialInterface> onscreenIndicatorMaterial; // 0x0100
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TObjectPtr<UMaterialInterface> offscreenIndicatorMaterial; // 0x0108
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FLinearColor onscreenIndicatorColor; // 0x0110
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FLinearColor offscreenIndicatorColor; // 0x0120
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float positionSmoothingRate = 0.f; // 0x0130
	UPROPERTY(BlueprintReadWrite, Category="A2")
	TObjectPtr<UMaterialInstanceDynamic> onscreenIndicatorMaterialDynamic; // 0x0138
	UPROPERTY(BlueprintReadWrite, Category="A2")
	TObjectPtr<UMaterialInstanceDynamic> offscreenIndicatorMaterialDynamic; // 0x0140
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UMaterialBillboardComponent> onscreenIndicator; // 0x0148
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UMaterialBillboardComponent> offscreenIndicator; // 0x0150
	UPROPERTY()
	TObjectPtr<APlayerRenderer> playerRenderer; // 0x0158
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float offscreenTransitionRate = 0.f; // 0x0160
	UPROPERTY()
	float offscreenTransitionParam = 0.f; // 0x0164

	UFUNCTION(BlueprintCallable, Category="A2")
	void AddWidgetsToLocalPlayer(); // thunk 0x14532be10
	UFUNCTION(BlueprintCallable, Category="A2")
	void RemoveOffscreenWidget(); // thunk 0x14532ce10
	UFUNCTION(BlueprintCallable, Category="A2")
	void RemoveOnscreenWidget(); // thunk 0x14532ce30
	UFUNCTION(BlueprintCallable, Category="A2")
	void RemoveWidgetsFromLocalPlayer(); // thunk 0x14532ce50
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetupOffscreenWidget(); // thunk 0x14532d450
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetupOnscreenWidget(); // thunk 0x14532d470


	UHUDIndicatorComponent();
	virtual void BeginPlay() override;                                       // 0x1453de9f0
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override; // 0x1453e8610
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override; // 0x1453fc8d0
	virtual void OnComponentDestroyed(bool bDestroyingHierarchy) override;   // 0x1453f02e0

protected:
	bool bOnscreenIndicatorShown = false;  // shipping +0x168, cleared by RemoveOnscreenWidget
	bool bOffscreenIndicatorShown = false; // shipping +0x169, cleared by RemoveOffscreenWidget

	// 0x145404550: removes this from AAxGameState::HUDIndicatorManagerComponent->Components (registered in BeginPlay).
	// Returns true when the manager was reachable (the callers ignore it).
	bool UnregisterFromHUDIndicatorManager();
};
