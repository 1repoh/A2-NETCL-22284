// @reconstructed
// NOTE: Done: GetPrimaryAssetId (slot 58, 0x1446ddda0). No native UFUNCTIONs; ctor/dtor are the default ones.
#include "UPrefabsRootDataAsset.h"

// slot 58, 0x1446ddda0: type "PrefabsRoot", name = the object's own FName (+0x18). No Super call.
FPrimaryAssetId UPrefabsRootDataAsset::GetPrimaryAssetId() const
{
	return FPrimaryAssetId(FPrimaryAssetType(FName(TEXT("PrefabsRoot"))), GetFName());
}
