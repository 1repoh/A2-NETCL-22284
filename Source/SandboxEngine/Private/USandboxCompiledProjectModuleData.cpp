// @reconstructed
// NOTE: Done: BeginDestroy (slot 22, 0x1446cb220) and SerializeCompiledData (slot 87, 0x1446d2000).
#include "USandboxCompiledProjectModuleData.h"
#include "NetVarStore.h"

// slot 22, 0x1446cb220
void USandboxCompiledProjectModuleData::BeginDestroy()
{
	LevelNode.Reset(); // `if (Node) NetVarReleaseNode(Node)` (0x14465c730), then cleared
	Super::BeginDestroy(); // UObject::BeginDestroy 0x1412ca8e0
}

// slot 87, 0x1446d2000
void USandboxCompiledProjectModuleData::SerializeCompiledData(FArchive& Ar)
{
	Super::SerializeCompiledData(Ar); // 0x1446d1da0
	Ar << Scripts;                    // +0x168, 0x1410373e0
	if (!Ar.IsLoading())
	{
		NetVarSerializeNode(Ar, LevelNode.Get()); // 0x1446628d0
	}
	else
	{
		LevelNode = NetVarDeserializeNode(Ar); // 0x14465b360 (no error check here, unlike USandboxProjectModuleData)
	}
}
