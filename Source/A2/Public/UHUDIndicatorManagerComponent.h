// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Components/ActorComponent.h"
#include "UHUDIndicatorManagerComponent.generated.h"

class UHUDIndicatorComponent;

// shipping size 0xB8
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UHUDIndicatorManagerComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UPROPERTY()
	TArray<TObjectPtr<UHUDIndicatorComponent>> Components; // 0x00A8

	UHUDIndicatorManagerComponent(); // 0x1453d82c0 (ICF-shared with UReactiveHitManagerComponent)

	virtual void BeginPlay() override; // slot 118, 0x1446cc040 (folded jmp Super)
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override; // slot 121, 0x1453fd290
};
