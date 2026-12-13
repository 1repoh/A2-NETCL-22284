// @reconstructed
// NOTE: Done: SerializeCompiledData (slot 87, 0x1446d20c0).
#include "USandboxCompiledProjectQuestData.h"

// slot 87, 0x1446d20c0
void USandboxCompiledProjectQuestData::SerializeCompiledData(FArchive& Ar)
{
	Super::SerializeCompiledData(Ar); // 0x1446d1da0
	FAAQuestFullTable::StaticStruct()->SerializeTaggedProperties(Ar, (uint8*)&QuestData, FAAQuestFullTable::StaticStruct(), nullptr); // +0x160
}
