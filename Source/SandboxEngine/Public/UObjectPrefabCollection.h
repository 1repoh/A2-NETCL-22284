// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "SandboxEngineTypes.h"
#include "UObjectPrefabCollection.generated.h"

class UObjectPrefabDefinition;
class UTexture;

// shipping size 0x80
UCLASS(Blueprintable, BlueprintType)
class SANDBOXENGINE_API UObjectPrefabCollection : public UDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, Category="A2")
	FString folderName; // 0x0030
	UPROPERTY(EditAnywhere, Category="A2")
	TArray<TObjectPtr<UObjectPrefabDefinition>> objects; // 0x0040
	UPROPERTY(EditAnywhere, Category="A2")
	TArray<TObjectPtr<UObjectPrefabCollection>> subCollections; // 0x0050
	UPROPERTY()
	TObjectPtr<UObjectPrefabCollection> parentCollection; // 0x0060
	UPROPERTY(EditAnywhere, Category="A2")
	FString globalDefinitions; // 0x0068
	UPROPERTY(EditAnywhere, Category="A2")
	TObjectPtr<UTexture> AssetTexture; // 0x0078
};
