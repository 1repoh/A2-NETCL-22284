// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Actor.h"
#include "AA2IKPoseableMesh.generated.h"

class UPoseableMeshComponent;

// shipping size 0x2A0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AA2IKPoseableMesh : public AActor
{
	GENERATED_BODY()

public:
	UPROPERTY(Instanced)
	TObjectPtr<UPoseableMeshComponent> MeshComponent; // 0x0298

	AA2IKPoseableMesh(const FObjectInitializer& ObjectInitializer); // 0x14535d7e0
};
