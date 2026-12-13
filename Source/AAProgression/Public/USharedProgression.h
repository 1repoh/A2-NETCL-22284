// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AAProgressionTypes.h"
#include "UObject/Interface.h"
#include "UObject/NoExportTypes.h"
#include "USharedProgression.generated.h"



// Value of ISharedProgression::QuestDelegates (see there). Shipping: two native multicast delegates at +0x00 and +0x20 of the 0x38-byte value.
struct FA2QuestDelegateSet
{
	FSimpleMulticastDelegate OnQuestStarted;                                     // +0x00 (StartQuest 0x144693840)
	TMulticastDelegate<void(EQuestDelegateEndReason)> OnQuestEnded;             // +0x20 (StopQuest 0x144693ad0)
};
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

	// ---- quest engine (non-reflected; names from the log records where shipping has them) ----
	// 0x14468ae10: &QuestEntries[QuestID] or null.
	FAAQuestEntry* FindQuestEntry(const FGuid& QuestID);
	// 0x14468d700 "QuestResolveProgressRecursive": adds Instance.CalculatedState[QuestID] when missing, fills its Progress (children:
	// weighted average; leaves: the stored progress unless outdated) and CompletedVersion, then ResolveState. Returns the Progress.
	uint8 ResolveProgress(FAAPlayerQuestInstance& Instance, const FGuid& QuestID, bool bCanComplete, bool bTurnInMasterQuests, const TSet<FGuid>& TurnInTargets);
	// 0x14468f830 "ResolveState": fills CalculatedState[QuestID].State (dates, prerequisites, completion) and returns the state as uint8
	// (Locked returns 1, as in shipping).
	uint8 ResolveState(FAAPlayerQuestInstance& Instance, const FGuid& QuestID, bool bCanComplete, bool bTurnInMasterQuests, const TSet<FGuid>& TurnInTargets);
	// 0x14468c4f0 "MarkQuestProgressDirty": drops QuestID (and recursively its parent quests and dependent quests) from the calculated
	// state, CompletedQuests and ActiveQuests; marks the instance dirty.
	void MarkQuestProgressDirty(FAAPlayerQuestInstance& Instance, const FGuid& QuestID);
	// 0x14468dd20: resolves every root quest, clears IsDirty and executes Instance.OnQuestProgressionChanged.
	void UpdateQuestInstance(FAAPlayerQuestInstance& Instance, bool bCanComplete, bool bTurnInMasterQuests, const TSet<FGuid>& TurnInTargets);
	// 0x144691880: replaces (or with bIsRemoving only removes) the bundle with Bundle.UniqueID and rebuilds the quest graph.
	void AddQuestBundle(const FAAQuestBundle& Bundle, bool bIsRemoving);

	// Interface subobject layout (UServerProgression/UClientProgression put the subobject at +0x30). +0x00 is the interface vptr.
	TMap<FString, FAAQuestBundle> QuestBundles;        // +0x08 (pair stride 0x58), by UniqueID
	// +0x58: the glyph textures (UA2DataAssetSubsystem::GetQuestAssets), set by UA2ProgressionBinderSystem::OnWorldBeginPlay on the
	// client (UClientProgression +0x88). A raw pointer in shipping too (the asset is held by the data asset subsystem).
	class UQuestAssets* QuestAssets = nullptr;
	TArray<FAAQuestFolder> Folders;                    // +0x60: flattened FolderMap
	TMap<FGuid, FAAQuestFolder> FolderMap;             // +0x70 (pair stride 0x80)
	// +0xC0: quest listeners -> the quests each one registered for (pair stride 0x20). Maintained by RegisterQuestListener 0x1454684e0
	// (adds) and UnregisterQuestListener 0x14548d9b0 (drops the entry); keyed by the listener object pointer (hashed as a pointer).
	TMap<const UObject*, TArray<FGuid>> QuestListeners;
	TArray<FAAQuestEntry> Entries;                     // +0x110: flattened QuestEntries

	// +0x120 (+0x150 in the subsystems): quest definitions by ID (0x138-byte set elements, lookup 0x144684770).
	TMap<FGuid, FAAQuestEntry> QuestEntries;
	// +0x170 (+0x1A0 in the subsystems): quests without a parent quest, rebuilt by AddQuestBundle.
	TArray<FGuid> RootQuests;

	// +0x180..+0x190: not identified.
	// Interface subobject +0x190 (non-reflected; +0x1C0 in UClientProgression): per-quest native delegates. Shipping pair stride 0x50 = FGuid key
	// + the 0x38-byte value (the reflected, property-less USTRUCT FQuestDelegates) + hash links. Broadcast by UClientProgression::StartQuest
	// 0x144693840 (value +0x00, no arguments) and StopQuest 0x144693ad0 (value +0x20, the end reason). FQuestDelegates itself is left as the
	// empty reflected struct, so the value is the native FA2QuestDelegateSet above. Name INFERRED.
	TMap<FGuid, FA2QuestDelegateSet> QuestDelegates;
	// +0x1E0: number of listener registrations per quest (pair stride 0x1C; ++ by RegisterQuestListener, -- by UnregisterQuestListener, the
	// entry is never removed).
	TMap<FGuid, int32> QuestListenerCounts;

	// 0x1454684e0 (this = interface subobject; callers URockWallQuestComponent slot 196 0x145471ba0 and 0x145471a10): when Listener is set,
	// QuestListeners[Listener] gets QuestID appended and QuestListenerCounts[QuestID] is incremented; returns QuestDelegates.FindOrAdd(QuestID).
	FA2QuestDelegateSet& RegisterQuestListener(const FGuid& QuestID, const UObject* Listener);
	// 0x14548d9b0 (callers: RockWall slots 196 / 200, 0x145471a10, 0x14545e470): for every quest of Listener, QuestListenerCounts[quest]
	// is decremented (FindOrAdd) and both delegates of QuestDelegates[quest] drop Listener's bindings (RemoveAll); then the listener entry
	// is removed.
	void UnregisterQuestListener(const UObject* Listener);
};
