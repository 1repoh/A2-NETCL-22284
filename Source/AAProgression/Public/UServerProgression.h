// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AAProgressionTypes.h"
#include "GameplayTagContainer.h"
#include "Subsystems/WorldSubsystem.h"
#include "USharedProgression.h"
#include "UServerProgression.generated.h"

class APawn;
class UA2PlayerQuestComponent;

// shipping size 0x308
UCLASS(Blueprintable, BlueprintType)
class AAPROGRESSION_API UServerProgression : public UWorldSubsystem, public ISharedProgression
{
	GENERATED_BODY()

public:
	// slot 87 0x1446937a0
	virtual bool ShouldCreateSubsystem(UObject* Outer) const override;
	// slot 88 0x14468bae0
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

	// 0x14468abf0: PawnMapping lookup through the pawn's world's UServerProgression (logs and returns null on failure).
	static UA2PlayerQuestComponent* GetPlayerQuestComponent(APawn* Pawn);
	// 0x144694270: called by AA2QuestMasterActor at the end of a day/week/month. Repetition is not read in shipping, and the body only
	// looks the component's instance up (the result is unused).
	void UpdateQuests(APawn* Pawn, EA2QuestRepetition Repetition);

	// ---- server quest engine (non-reflected; behind the UA2PlayerQuestComponent server RPCs) ----
	// 0x14468be60 (Server_SetQuestProgressionAndInitializeQuests): stores Progression on the component, (re)creates its instance from it,
	// binds the instance delegates, resolves all quests and sends every known bundle to the owning client.
	void InitializePlayerQuests(UA2PlayerQuestComponent* Component, const FA2QuestProgression& Progression);
	// 0x144688bd0 (Server_ClearProgress)
	void ClearProgress(APawn* Pawn, const FGuid& QuestID);
	// 0x1446910d0 (Server_SetProgress, UA2QuestProgressComponent::SetProgressFromServer)
	void SetProgress(APawn* Pawn, const FGuid& QuestID, uint8 Progress);
	// 0x144692f30 (Server_SetQuests): re-resolves every player instance, forwards the bundle to each client, then ingests it. Pawn is unused.
	void SetQuests(APawn* Pawn, const FAAQuestBundle& Bundle, bool bIsRemoving);
	// 0x144693ee0 (Server_TurnInQuests): recalculates the player's quests allowing completion and master quest turn-in for TargetQuests.
	void TurnInQuests(APawn* Pawn, const TSet<FGuid>& TargetQuests);

	UPROPERTY(Transient)
	TMap<TObjectPtr<APawn>, TObjectPtr<UA2PlayerQuestComponent>> PawnMapping; // 0x0260

	// shipping +0x2B0 (non-reflected): per-player quest state ("PlayerInstances" in the log records), pair stride 0x180, find 0x1446846c0.
	TMap<TWeakObjectPtr<UA2PlayerQuestComponent>, FAAPlayerQuestInstance> PlayerInstances;
	// shipping +0x300 (non-reflected): "Quest.Type.Master", requested in Initialize.
	FGameplayTag MasterQuestTag;

	UFUNCTION(BlueprintCallable, Category="A2")
	bool GetQuestDataByID(const FGuid& QuestID, FAAQuestEntry& QuestEntry); // thunk 0x144695450
};
