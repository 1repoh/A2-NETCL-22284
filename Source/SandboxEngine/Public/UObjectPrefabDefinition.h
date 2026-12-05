// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "SandboxEngineTypes.h"
#include "UObjectPrefabDefinition.generated.h"

class AActor;
class UObjectPrefabDefinitionSettings;

// shipping size 0x50
UCLASS(Blueprintable, BlueprintType)
class SANDBOXENGINE_API UObjectPrefabDefinition : public UDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, Category="A2")
	TSubclassOf<AActor> Blueprint; // 0x0030
	UPROPERTY(EditAnywhere, Category="A2")
	TObjectPtr<UObjectPrefabDefinitionSettings> Settings; // 0x0038
};
