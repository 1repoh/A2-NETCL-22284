// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "SandboxEngineTypes.h"
#include "UObject/NoExportTypes.h"
#include "UPrefabFolder.generated.h"

class UObjectPrefabDefinition;

// shipping size 0xB0
UCLASS(Blueprintable, BlueprintType)
class SANDBOXENGINE_API UPrefabFolder : public UObject
{
	GENERATED_BODY()

public:
	UPROPERTY()
	TArray<TObjectPtr<UPrefabFolder>> SubFolders; // 0x0028
	UPROPERTY()
	TMap<FString, TObjectPtr<UPrefabFolder>> SubFolderMaps; // 0x0038
	UPROPERTY()
	TArray<TObjectPtr<UObjectPrefabDefinition>> PrefabDefinitions; // 0x0088

	UFUNCTION()
	UPrefabFolder* FindOrMakeSubFolder(const FString& Name); // thunk 0x1446a5e80

	UPrefabFolder* ParentFolder = nullptr; // shipping +0x98 (non-reflected)
	FString FolderName;                    // shipping +0xA0 (non-reflected)
};
