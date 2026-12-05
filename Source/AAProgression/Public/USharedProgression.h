// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AAProgressionTypes.h"
#include "UObject/Interface.h"
#include "UObject/NoExportTypes.h"
#include "USharedProgression.generated.h"


// shipping size 0x28
UINTERFACE(NotBlueprintable)
class AAPROGRESSION_API USharedProgression : public UInterface
{
	GENERATED_BODY()
};

class AAPROGRESSION_API ISharedProgression
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category="A2")
	virtual bool GetQuestDataByID(const FGuid& QuestID, FAAQuestEntry& QuestEntry); // thunk 0x144695450

	// 0x14468af00: Instance.CalculatedState[QuestID], evaluating it first when missing (zeroed state if it still is).
	FAARuntimeQuestState GetQuestState(FAAPlayerQuestInstance& Instance, const FGuid& QuestID);

	// Interface subobject +0x120 (non-reflected; UServerProgression/UClientProgression put the subobject at +0x30, so +0x150 there):
	// quest definitions by ID (0x138-byte set elements, lookup 0x144684770). The interface carries 0x230 bytes of native data in shipping;
	// the rest (+0x08..+0x120, +0x170..+0x230) is not identified yet.
	TMap<FGuid, FAAQuestEntry> QuestEntries;
};
