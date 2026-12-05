// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "StandinActorTypes.generated.h"

class AStandInMeshActor;
class UMaterialInterface;
class UStaticMesh;
class UTexture2D;

// size 0x40
USTRUCT(BlueprintType)
struct STANDINACTOR_API FStandinProxyEntry
{
	GENERATED_BODY()

	UPROPERTY(VisibleAnywhere, Category="A2")
	TLazyObjectPtr<AStandInMeshActor> StandinActor; // 0x0000
	UPROPERTY(VisibleAnywhere, Category="A2")
	TObjectPtr<UStaticMesh> StaticMesh; // 0x0018
	UPROPERTY(VisibleAnywhere, Category="A2")
	TObjectPtr<UMaterialInterface> Material; // 0x0020
	UPROPERTY(VisibleAnywhere, Category="A2")
	TArray<TObjectPtr<UTexture2D>> Textures; // 0x0028
	UPROPERTY(VisibleAnywhere, Category="A2")
	FName Key; // 0x0038
};

