// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Components/ActorComponent.h"
#include "UObject/NoExportTypes.h"
#include "UReactiveHitComponent.generated.h"

class UMaterialInstanceDynamic;

// shipping size 0x108
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UReactiveHitComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FDelegateReactiveHit);
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool bSubsystemTickEnabled = false; // 0x00A8
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool enabled = false; // 0x00C0
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float materialFadeDuration = 0.f; // 0x00C4
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float activationCooldown = 0.f; // 0x00C8
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FLinearColor flashColor; // 0x00CC
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FLinearColor baseColor; // 0x00DC
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FName materialParameterName; // 0x00EC
	UPROPERTY(BlueprintAssignable, BlueprintCallable)
	FDelegateReactiveHit OnReactionActivated; // 0x00F8

	UFUNCTION(NetMulticast, Reliable, BlueprintCallable, Category="A2")
	void ActivateReaction(); // thunk 0x14401eba0
	UFUNCTION(BlueprintPure, Category="A2")
	UMaterialInstanceDynamic* GetMaterial() const; // thunk 0x1453396a0
	UFUNCTION()
	void ReceiveReactionActivated(); // thunk 0x145339ea0
	UFUNCTION(BlueprintCallable, Category="A2")
	void ResetColor(); // thunk 0x145339fb0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetMaterial(UMaterialInstanceDynamic* _material); // thunk 0x14533a480

	UReactiveHitComponent(); // 0x14538c170

	virtual void BeginPlay() override; // slot 118, 0x1453960f0
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override; // slot 121, 0x1453c9bd0
	virtual void OnComponentDestroyed(bool bDestroyingHierarchy) override; // slot 141, 0x1453a9560

protected:
	UMaterialInstanceDynamic* Material = nullptr; // shipping +0x0B0 (non-reflected)
	float FadeTimeRemaining = 0.f; // shipping +0x0B8 (set to materialFadeDuration by ReceiveReactionActivated)
	float CooldownRemaining = -1.f; // shipping +0x0BC (set to activationCooldown by ActivateReaction, counted down by TickComponent)

	// 0x1453f32e0 / 0x1454046b0: add to / remove from AAxGameState::ReactiveHitManagerComponent->Components.
	bool RegisterWithManager();
	bool UnregisterFromManager();
};
