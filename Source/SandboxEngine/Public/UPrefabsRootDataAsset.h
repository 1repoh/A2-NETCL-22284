// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "SandboxEngineTypes.h"
#include "UPrefabsRootDataAsset.generated.h"

class UObjectPrefabCollection;

// shipping size 0x38
UCLASS(Blueprintable, BlueprintType)
class SANDBOXENGINE_API UPrefabsRootDataAsset : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	// slot 58, 0x1446ddda0
	virtual FPrimaryAssetId GetPrimaryAssetId() const override;

	UPROPERTY(EditAnywhere, Category="A2")
	TObjectPtr<UObjectPrefabCollection> PrefabCollection; // 0x0030
};
