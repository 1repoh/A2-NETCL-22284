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
	// 0x144694270: called by AA2QuestMasterActor at the end of a day/week/month. Repetition is not read in shipping.
	void UpdateQuests(APawn* Pawn, EA2QuestRepetition Repetition);

	UPROPERTY(Transient)
	TMap<TObjectPtr<APawn>, TObjectPtr<UA2PlayerQuestComponent>> PawnMapping; // 0x0260

	// shipping +0x2B0 (non-reflected): quest components queued by UpdateQuests. Consumer not identified yet.
	TSet<TWeakObjectPtr<UA2PlayerQuestComponent>> QuestComponentsToUpdate;
	// shipping +0x300 (non-reflected): "Quest.Type.Master", requested in Initialize.
	FGameplayTag MasterQuestTag;

	UFUNCTION(BlueprintCallable, Category="A2")
	bool GetQuestDataByID(const FGuid& QuestID, FAAQuestEntry& QuestEntry); // thunk 0x144695450
};
