// @reconstructed
// NOTE: Done: PostLoad (slot 20, 0x144729300). No native UFUNCTIONs; ctor/dtor are the default ones.
#include "UObjectPrefabDefinitionSettings.h"

// 0x149C09FD8
uint16 UObjectPrefabDefinitionSettings::HighestLoadedAssetID = 0;

// slot 20, 0x144729300: tracks the highest AssetID (+0x88), then tail-calls UObject::PostLoad 0x1412d3050.
void UObjectPrefabDefinitionSettings::PostLoad()
{
	if (AssetID > HighestLoadedAssetID)
	{
		HighestLoadedAssetID = AssetID;
	}
	Super::PostLoad();
}

// ctor 0x144717e70 (shipping; UObject() first)
UObjectPrefabDefinitionSettings::UObjectPrefabDefinitionSettings()
{
	LODSettings.MaxDrawDistance = 5000.f; // +0xFC (qword store also zeroes MinDrawDistance +0x100)
	LODSettings.MinDrawDistance = 0.f;
}
