// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Components/StaticMeshComponent.h"
#include "UA2CosmeticInterface.h"
#include "UA2BatchableStaticMeshComponent.generated.h"

class UA2AnimationSubsystem;
class UA2CosmeticLoadout;

// shipping size 0x610
UCLASS(Blueprintable, BlueprintType, Config=Engine, EditInlineNew)
class A2_API UA2BatchableStaticMeshComponent : public UStaticMeshComponent, public IA2CosmeticInterface
{
	GENERATED_BODY()

public:
	UPROPERTY(VisibleAnywhere, Instanced, Category="A2")
	TObjectPtr<UA2CosmeticLoadout> CosmeticLoadout; // 0x05E8
	UPROPERTY()
	TObjectPtr<UA2AnimationSubsystem> AnimationSubsystem; // 0x05F0

	UFUNCTION(BlueprintCallable, Category="A2")
	UA2CosmeticLoadout* GetCosmeticLoadout(); // thunk 0x14484ce80

	UA2BatchableStaticMeshComponent(const FObjectInitializer& ObjectInitializer); // 0x1453d74a0 (forwards the initializer)

	// Animation attachment (bin1 #13, Theo-approved; names inferred). Used by APlayerRenderer's wearables 0x145413b90.
	/** 0x1453dc280: lazily fetches AnimationSubsystem (+0x5F0), then stores the instance id and socket. */
	void SetAnimationAttachment(int32 InInstanceId, FName InSocketName);
	/** 0x1453e7ac0: AnimationInstanceId = -1, AnimationSocketName = NAME_None. */
	void ClearAnimationAttachment();

	// Non-reflected; ctor 0x1453d74a0 stores -1 / NAME_None.
	int32 AnimationInstanceId = -1; // shipping +0x5F8 (asserted in the .cpp)
	FName AnimationSocketName;      // shipping +0x5FC (asserted in the .cpp)
};
