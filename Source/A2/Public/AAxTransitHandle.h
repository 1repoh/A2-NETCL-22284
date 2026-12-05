// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Actor.h"
#include "AAxTransitHandle.generated.h"

class UBoxComponent;
class UGrabbableComponent;

// shipping size 0x2A8
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AAxTransitHandle : public AActor
{
	GENERATED_BODY()

public:
	UPROPERTY(Instanced)
	TObjectPtr<UBoxComponent> CollisionComponent; // 0x0298
	UPROPERTY(Instanced)
	TObjectPtr<UGrabbableComponent> GrabbableComponent; // 0x02A0

	AAxTransitHandle();
};
