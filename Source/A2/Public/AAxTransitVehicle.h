// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Actor.h"
#include "AAxTransitVehicle.generated.h"

class UStaticMeshComponent;

// shipping size 0x2A0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AAxTransitVehicle : public AActor
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UStaticMeshComponent> MeshComponent; // 0x0298

	AAxTransitVehicle();
};
