// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Components/ActorComponent.h"
#include "UStunnableComponent.generated.h"

class UHapticFeedbackEffect_Base;
class USphereComponent;
class UStunnerComponent;

// shipping size 0x100
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UStunnableComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UHapticFeedbackEffect_Base> hapticStunned; // 0x00A8
	UPROPERTY(EditAnywhere, Category="A2")
	float stunnerDistanceForBlocking = 0.f; // 0x00B0
	UPROPERTY()
	TArray<TObjectPtr<UStunnerComponent>> localStunners; // 0x00B8
	UPROPERTY(EditDefaultsOnly, Instanced, Category="A2")
	TObjectPtr<USphereComponent> collider; // 0x00C8
	UPROPERTY(EditAnywhere, Category="A2")
	float timeStayStunned = 0.f; // 0x00D0
	UPROPERTY(EditAnywhere, Category="A2")
	float timeGracePeriod = 0.f; // 0x00D4
	UPROPERTY(ReplicatedUsing=OnRep_IsStunned)
	bool isStunned = false; // 0x00D8
	UPROPERTY(ReplicatedUsing=OnRep_IsBlocking)
	bool isBlocking = false; // 0x00D9
	UPROPERTY(BlueprintAssignable)
	FOnStunnedSignature onStunnedDelegate; // 0x00E0
	UPROPERTY(BlueprintAssignable)
	FOnStartedBlockingSignature onStartedBlocking; // 0x00F0

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UFUNCTION()
	void OnRep_IsBlocking(); // thunk 0x145342be0
	UFUNCTION()
	void OnRep_IsStunned(); // thunk 0x145342c00
	UFUNCTION(Server, Reliable)
	void Server_SetBlocking(bool shouldBlock); // thunk 0x145342f00 (_Implementation = vtable slot 149, 0x1453f4ac0)

	UStunnableComponent(); // shipping 0x1453d8c70
	virtual void BeginPlay() override; // slot 118, 0x1453e13f0
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override; // slot 121, 0x145401740

	// Non-reflected: counts down every server tick; a stun is allowed once it is <= -timeGracePeriod (set by UStunnerComponent::Server_Stun).
	float StunTimer = -100.f; // shipping +0xDC
};
