// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Components/ActorComponent.h"
#include "UReactiveHitManagerComponent.generated.h"

class UReactiveHitComponent;

// shipping size 0xB8
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UReactiveHitManagerComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UPROPERTY()
	TArray<TObjectPtr<UReactiveHitComponent>> Components; // 0x00A8

	UReactiveHitManagerComponent(); // 0x1453d82c0 (ICF-shared with UHUDIndicatorManagerComponent)

	virtual void BeginPlay() override; // slot 118, 0x1446cc040 (folded jmp Super)
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override; // slot 121, 0x1453fd290
};
