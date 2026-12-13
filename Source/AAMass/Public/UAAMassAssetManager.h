// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AAMassTypes.h"
#include "Engine/AssetManager.h"
#include "UAAMassAssetManager.generated.h"

class UMassEntityConfigAsset;

// shipping size 0x4E0
UCLASS(Blueprintable, BlueprintType)
class AAMASS_API UAAMassAssetManager : public UAssetManager
{
	GENERATED_BODY()

public:

	UFUNCTION(BlueprintPure, Category="A2")
	static UAAMassAssetManager* GetAAMassAssetManager(); // thunk 0x144e5d1d0
	UFUNCTION(BlueprintCallable, Category="A2")
	void Load(UMassEntityConfigAsset* EntityConfig); // thunk 0x144e5d200

	virtual void PostInitialAssetScan() override; // 0x144e5d800

private:
	TArray<FAssetData> MassDataAssets; // +0x4D0 (all "AAMassDataAsset" primary assets, filled in PostInitialAssetScan)
};
