// @reconstructed A2 fork reconstruction: ctor declared (shipping 0x145754FB0)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "StandinActorTypes.h"
#include "AStandInMeshActor.generated.h"

class UStaticMeshComponent;

// shipping size 0x2A0
UCLASS(Blueprintable, BlueprintType, Config=Engine, NotPlaceable)
class STANDINACTOR_API AStandInMeshActor : public AActor
{
	GENERATED_BODY()

public:
	// A2 fork reconstruction: shipping ctor 0x145754FB0 creates the default subobject that cooked levels use as archetype.
	AStandInMeshActor(const FObjectInitializer& ObjectInitializer);

	UPROPERTY(VisibleAnywhere, Instanced, Category="A2")
	TObjectPtr<UStaticMeshComponent> StaticMeshComponent; // 0x0298

	// stand-in: skip the real class's native (non-property) export data
	virtual void Serialize(FArchive& Ar) override;
};
