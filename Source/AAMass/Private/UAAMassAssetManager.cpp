// @reconstructed
// NOTE: Both functions are reconstructed. GetAAMassAssetManager is a tail-call to UAssetManager::Get() (0x143627990) with no cast check.
// NOTE: PostInitialAssetScan caches the asset data of every "AAMassDataAsset" primary asset in MassDataAssets (+0x4D0).
// NOTE: Load pre-builds the entity template: EntityConfig->Config (+0x30).GetOrCreateEntityTemplate(*GetWorld()) (0x1448DD970). There is no null check in shipping.
#include "UAAMassAssetManager.h"
#include "MassEntityConfigAsset.h"
#include "Engine/World.h"

// native thunk 0x144e5d1d0 (impl 0x144e5d7c0)
UAAMassAssetManager* UAAMassAssetManager::GetAAMassAssetManager()
{
	return static_cast<UAAMassAssetManager*>(&UAssetManager::Get());
}

// native thunk 0x144e5d200 (impl 0x144e5d7d0)
void UAAMassAssetManager::Load(UMassEntityConfigAsset* EntityConfig)
{
	EntityConfig->GetOrCreateEntityTemplate(*GetWorld());
}

// 0x144e5d800
void UAAMassAssetManager::PostInitialAssetScan()
{
	Super::PostInitialAssetScan();
	if (UAssetManager* AssetManager = UAssetManager::GetIfInitialized())
	{
		AssetManager->GetPrimaryAssetDataList(FPrimaryAssetType(TEXT("AAMassDataAsset")), MassDataAssets);
	}
}
