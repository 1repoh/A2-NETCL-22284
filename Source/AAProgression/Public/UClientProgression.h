// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AAProgressionTypes.h"
#include "Subsystems/WorldSubsystem.h"
#include "UObject/NoExportTypes.h"
#include "USharedProgression.h"
#include "UClientProgression.generated.h"

class UA2GlyphMeshComponent;
class UA2PlayerQuestComponent;

// shipping size 0x470
UCLASS(Blueprintable, BlueprintType)
class AAPROGRESSION_API UClientProgression : public UWorldSubsystem, public ISharedProgression
{
	GENERATED_BODY()

public:
	// QuestEntries (shipping +0x150) is inherited from ISharedProgression (interface subobject +0x30, member +0x120).

	// slot 87, 0x144693730
	virtual bool ShouldCreateSubsystem(UObject* Outer) const override;

	// shipping +0x3F8 (non-reflected): guards GlyphMeshComponents.
	FCriticalSection GlyphMeshComponentsLock;

	// 0x14468e1a0: GlyphMeshComponents.Add(QuestID, Glyph) under GlyphMeshComponentsLock (called from UA2GlyphMeshComponent::BeginPlay).
	void RegisterGlyphMeshComponent(const FGuid& QuestID, UA2GlyphMeshComponent* Glyph);
	// 0x144694210: GlyphMeshComponents.Remove(QuestID) under GlyphMeshComponentsLock (called from UA2GlyphMeshComponent::EndPlay).
	void UnregisterGlyphMeshComponent(const FGuid& QuestID);
	// shipping +0x3E0 (non-reflected): quests currently running on this client (IsQuestRunning / StopQuest).
	TArray<FGuid> RunningQuests;
	// 0x144693840 (caller A2 UProgressionButtonComponent::OnPressed 0x145470530): when QuestID is not running yet, it is added to
	// RunningQuests and its QuestDelegates entry (if any) broadcasts OnQuestStarted. Name INFERRED (counterpart of StopQuest).
	void StartQuest(const FGuid& QuestID);

	// 0x14468c8e0 (UA2PlayerQuestComponent::OnRep_QuestProgression): merges the replicated progression into QuestInstance, drops quests
	// the server no longer has, recalculates and broadcasts OnQuestProgressionUpdated.
	void ApplyQuestProgression(const FA2QuestProgression& Progression);
	// 0x14468de20 (UA2ProgressionBinderSystem::OnWorldBeginPlay): ingests the core quest bundle and, once the instance is initialized,
	// recalculates and broadcasts.
	void SetCoreQuestBundle(const FAAQuestBundle& Bundle);
	// 0x144692cc0 (UA2ProgressionBinderSystem persistence load): keeps the stored quests that carry any progress and a valid ID, then
	// hands the result to PlayerQuestComponent->CacheAndSendQuestProgression (inlined in shipping).
	void SetPersistedQuestProgression(const FA2QuestProgression& Progression);

	// 0x144690ff0: swaps PlayerQuestComponent and hands the old component's progression to the new one. Called from AVRPawn::BeginPlay.
	void SetPlayerQuestComponent(UA2PlayerQuestComponent* NewPlayerQuestComponent);

	UPROPERTY(BlueprintAssignable)
	FA2OnClientQuestProgressionUpdated OnQuestProgressionUpdated; // 0x0260
	UPROPERTY(BlueprintReadOnly, Transient, Category="A2")
	FAAPlayerQuestInstance QuestInstance; // 0x0270
	UPROPERTY(Transient, Instanced)
	TObjectPtr<UA2PlayerQuestComponent> PlayerQuestComponent; // 0x03F0
	UPROPERTY(Transient)
	TMap<FGuid, TObjectPtr<UA2GlyphMeshComponent>> GlyphMeshComponents; // 0x0420

	UFUNCTION(BlueprintCallable, Category="A2")
	void ClearProgress(const FGuid& QuestID); // thunk 0x1446947b0
	UFUNCTION(BlueprintPure, Category="A2")
	FAAPlayerQuestInstance GetQuestInstance(); // thunk 0x1446956c0
	UFUNCTION(BlueprintPure, Category="A2")
	bool IsQuestRunning(const FGuid& QuestID) const; // thunk 0x1446959b0
	UFUNCTION(BlueprintCallable, Category="A2")
	void ResetQuests() const; // thunk 0x144695d20
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetGlyphMeshComponentColors(const FGuid& MasterQuestID, const FA2GlyphColors& Colors); // thunk 0x144696290
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetProgress(const FGuid& QuestID, const uint8 Progress); // thunk 0x144696420
	UFUNCTION(BlueprintCallable, Category="A2")
	void StopQuest(const FGuid& QuestID, EQuestDelegateEndReason EndReason); // thunk 0x144696bc0
	UFUNCTION(BlueprintCallable, Category="A2")
	void TurnInQuests() const; // thunk 0x144697230
	UFUNCTION(BlueprintCallable, Category="A2")
	void TurnInTargetQuests(const TSet<FGuid>& TargetQuests) const; // thunk 0x144697290
	UFUNCTION(BlueprintCallable, Category="A2")
	bool GetQuestDataByID(const FGuid& QuestID, FAAQuestEntry& QuestEntry); // thunk 0x144695450
};
