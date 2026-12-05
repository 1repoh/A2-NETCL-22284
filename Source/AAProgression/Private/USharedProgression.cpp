// @reconstructed
// NOTE: Done: GetQuestState 0x14468af00 (evaluation path 0x14468d700 is a TODO), GetQuestDataByID (ISharedProgression vtable slot 2 = 0x14468ae70, shared by UServerProgression and UClientProgression).
// NOTE: QuestEntries moved here from UClientProgression (it lives in the interface subobject: +0x120 in ISharedProgression = +0x150 in both subsystems).
#include "USharedProgression.h"

// native thunk 0x144695450 -> 0x14468ae70
bool ISharedProgression::GetQuestDataByID(const FGuid& QuestID, FAAQuestEntry& QuestEntry)
{
	if (const FAAQuestEntry* Found = QuestEntries.Find(QuestID))
	{
		QuestEntry = *Found; // 0x144687440 FAAQuestEntry copy-assign
		return true;
	}
	return false;
}

// 0x14468af00
FAARuntimeQuestState ISharedProgression::GetQuestState(FAAPlayerQuestInstance& Instance, const FGuid& QuestID)
{
	if (!Instance.CalculatedState.Contains(QuestID))
	{
		// TODO(ida 0x14468d700): evaluates QuestID into Instance.CalculatedState. Called as (this, Instance, {QuestID, empty TSet-like visited
		//   set}, 0, 0, <out array>). Not reconstructed.
		if (!Instance.CalculatedState.Contains(QuestID))
		{
			return FAARuntimeQuestState();
		}
	}
	return Instance.CalculatedState[QuestID];
}
