// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Actor.h"
#include "AA2GameplayStatReceptacleActor.generated.h"

class UStaticMeshComponent;

// shipping size 0x2A0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AA2GameplayStatReceptacleActor : public AActor
{
	GENERATED_BODY()

public:
	// ctor 0x145452fc0 (InternalConstructor 0x1452e1a20 forwards the initializer)
	AA2GameplayStatReceptacleActor(const FObjectInitializer& ObjectInitializer);

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UStaticMeshComponent> StaticMeshComponent; // 0x0298

	virtual void Tick(float DeltaTime) override; // slot 158, 0x14303e6e0

protected:
	virtual void BeginPlay() override; // slot 114, 0x143033410
};
