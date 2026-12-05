// @wip ctor 0x14540acf0 done (mc #47); BeginPlay/Tick overrides not declared yet
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Actor.h"
#include "AA2PhysicsSyncHelper.generated.h"

class UPropMovementComponent;
class USphereComponent;

// shipping size 0x2A8
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AA2PhysicsSyncHelper : public AActor
{
	GENERATED_BODY()

public:
	// shipping ctor 0x14540acf0 (ictor 0x1452ec2c0); default ctor (AActor::AActor() 0x1434ee930 called with `this` only)
	AA2PhysicsSyncHelper();

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<USphereComponent> SphereComp; // 0x0298
	UPROPERTY(EditDefaultsOnly, Instanced, Category="A2")
	TObjectPtr<UPropMovementComponent> PropMovement; // 0x02A0
};
