// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "UObject/NoExportTypes.h"
#include "UA2SceneGameObjectRenderer.generated.h"

class UA2InstancedStaticMeshComponent;

// shipping size 0xA8
UCLASS(Blueprintable, BlueprintType)
class A2_API UA2SceneGameObjectRenderer : public UObject
{
	GENERATED_BODY()

public:
	UPROPERTY(Instanced)
	TObjectPtr<UA2InstancedStaticMeshComponent> ISMComponent; // 0x0028
};
