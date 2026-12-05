// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Components/SceneComponent.h"
#include "UImGuiDebuggable.h"
#include "UObject/NoExportTypes.h"
#include "UGrabbableComponent.generated.h"

class UGrabComponent;

// shipping size 0x3F0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UGrabbableComponent : public USceneComponent, public IImGuiDebuggable
{
	GENERATED_BODY()

public:
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FDelegateThrown, UGrabComponent*, GrabComponent, const FVector&, ThrowVelocity, const FVector&, ThrowAngularVelocity);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FDelegateStolen, UGrabComponent*, GrabbedBy, UGrabComponent*, StolenBy);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FDelegateGrabOneParam, UGrabComponent*, GrabComponent);
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float ClimbableMaxPushOffSpeed = 0.f; // 0x0250
	UPROPERTY(EditAnywhere, Category="A2")
	bool bAllowOverrideGrab = false; // 0x0254
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Replicated, Category="A2")
	bool bAllowPaddling = false; // 0x0255
	UPROPERTY(EditAnywhere, BlueprintReadOnly, ReplicatedUsing=OnRep_DisableGrabbing, Category="A2")
	bool bDisableGrabbing = false; // 0x0256
	UPROPERTY(EditDefaultsOnly, Category="A2")
	bool bFixedGrabPoint = false; // 0x0257
	UPROPERTY(VisibleAnywhere, Category="A2")
	bool bGrabbedByLeftHand = false; // 0x0258
	UPROPERTY(VisibleAnywhere, Category="A2")
	int32 bGrabbedByPlayer = 0; // 0x025C
	UPROPERTY(EditAnywhere, Category="A2")
	bool bIsClimbable = false; // 0x0261
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool bIsGrabbed = false; // 0x0262
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Replicated, Category="A2")
	bool bIsFrozen = false; // 0x0263
	UPROPERTY()
	bool bIsMineLocally = false; // 0x0264
	UPROPERTY(BlueprintReadWrite, Transient, Instanced, Category="A2")
	TObjectPtr<UGrabComponent> Grabber; // 0x0268
	UPROPERTY(EditAnywhere, Category="A2")
	float GrabBubbleRadius = 0.f; // 0x0270
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float InterpSpeed = 0.f; // 0x0274
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float MaxOverrideLocalOwnerPingSeconds = 0.f; // 0x0278
	UPROPERTY(VisibleAnywhere, BlueprintAssignable, BlueprintCallable, Category="A2")
	FDelegateGrabOneParam OnBeginClimb; // 0x0280
	UPROPERTY(VisibleAnywhere, BlueprintAssignable, BlueprintCallable, Category="A2")
	FDelegateGrabOneParam OnEndClimb; // 0x0290
	UPROPERTY(VisibleAnywhere, BlueprintAssignable, BlueprintCallable, Category="A2")
	FDelegateGrabOneParam OnGrabbed; // 0x02A0
	UPROPERTY(VisibleAnywhere, BlueprintAssignable, BlueprintCallable, Category="A2")
	FDelegateGrabOneParam OnReleased; // 0x02B0
	UPROPERTY(VisibleAnywhere, BlueprintAssignable, BlueprintCallable, Category="A2")
	FDelegateStolen OnStolen; // 0x02C0
	UPROPERTY(VisibleAnywhere, BlueprintAssignable, BlueprintCallable, Category="A2")
	FDelegateThrown OnThrown; // 0x02D0

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	UGrabbableComponent();
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	// Non-reflected hooks (set by the owning actor, e.g. conveyors / grind rails). Each is a TFunction in shipping.
	TFunction<FVector(const FVector&, const FVector&)> ConveyorVelocityFunc; // shipping +0x2E0
	TFunction<bool()> IsGrabConveyorFunc; // shipping +0x320
	TFunction<bool()> IsConveyorGrindRailFunc; // shipping +0x360
	TFunction<bool(const FVector&)> ShouldEndClimbFunc; // shipping +0x3A0
	float UnknownFloat3E0 = -1.f; // shipping +0x3E0 (usage not identified yet)
	bool bIsPooledGrabbable = false; // shipping +0x260 (between bGrabbedByPlayer +0x25C and bIsClimbable +0x261). Set by the grab-pool
	                                 // cache; UGrabComponent::ReleaseGrabbed returns the owner to GrabPool, GetGrabbableForPrimitive skips it.

	UFUNCTION()
	FVector GetConveyorVelocity(const FVector& Pos, const FVector& PlayerVelocity) const; // thunk 0x145326970
	UFUNCTION()
	bool GetIsConveyorGrindRail() const; // thunk 0x145326a80
	UFUNCTION()
	bool GetIsGrabConveyor() const; // thunk 0x145326ab0
	UFUNCTION()
	void OnRep_DisableGrabbing(); // thunk 0x145327160
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetAllowPaddling(bool bAllow); // thunk 0x145327a30
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetGrabbingDisabled(bool bDisabled); // thunk 0x145327e30
	UFUNCTION()
	bool ShouldEndClimb(const FVector& Pos) const; // thunk 0x145327f50
};
