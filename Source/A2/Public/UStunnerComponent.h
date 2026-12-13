// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Components/SceneComponent.h"
#include "UStunnerComponent.generated.h"

class AActor;
class UHapticFeedbackEffect_Base;
class UPrimitiveComponent;
class UStunnableComponent;

// shipping size 0x270
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UStunnerComponent : public USceneComponent
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UHapticFeedbackEffect_Base> hapticStun; // 0x0230
	UPROPERTY(EditDefaultsOnly, Category="A2")
	bool isLeftHand = false; // 0x0238
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float stunRadius = 0.f; // 0x023C
	UPROPERTY()
	TArray<TObjectPtr<UPrimitiveComponent>> potentialStunnables; // 0x0240
	UPROPERTY(Replicated)
	bool stunnerActive = false; // 0x0250

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UFUNCTION(Server, Reliable)
	void Server_Activate(bool shouldActivate); // thunk 0x145342de0
	UFUNCTION(Server, Reliable)
	void Server_Stun(AActor* actor); // thunk 0x1452df1c0 (_Implementation = vtable slot 190, 0x1453f4ae0)

	UStunnerComponent(); // shipping 0x1453d8db0
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override; // slot 121, 0x1454017a0

	// Non-reflected members. Shipping has NO writer besides the ctor/Tick: OwnerStunnable is never assigned (not even by the ctor;
	// UObject memory is zeroed), ActiveTimeRemaining is only set to -1 by the ctor and counted down by Tick. Verified: every
	// function referencing UStunnerComponent/UStunnableComponent::StaticClass, and all dword stores to +0x260 in 0x145300000..0x145600000.
	UStunnableComponent* OwnerStunnable = nullptr; // shipping +0x258: stunned instead of the target when the target is blocking
	float ActiveTimeRemaining = -1.f; // shipping +0x260: when it runs out the stunner deactivates itself
};
