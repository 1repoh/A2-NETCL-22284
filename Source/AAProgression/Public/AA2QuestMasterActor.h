// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AAProgressionTypes.h"
#include "GameFramework/Actor.h"
#include "Engine/TimerHandle.h"
#include "AA2QuestMasterActor.generated.h"


// shipping size 0x2A8
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class AAPROGRESSION_API AA2QuestMasterActor : public AActor
{
	GENERATED_BODY()

public:
	// 0x144684d00 (forwards the incoming initializer)
	AA2QuestMasterActor(const FObjectInitializer& ObjectInitializer);

	// slot 114 0x144688250
	virtual void BeginPlay() override;

	UFUNCTION()
	void TestUpdateQuestsDayRepetition(); // thunk 0x1446971d0
	UFUNCTION()
	void TestUpdateQuestsMonthRepetition(); // thunk 0x1446971f0
	UFUNCTION()
	void TestUpdateQuestsWeekRepetition(); // thunk 0x144697210

private:
	// 0x144693d10: shared body of the three Test* UFUNCTIONs.
	void TestUpdateQuests(EA2QuestRepetition Repetition);
	// 0x144693340: LastUpdate = UtcNow, then a one-shot timer to 1 s after the next UTC midnight -> UpdateQuestsEndOfDay.
	void SetupEndOfDayTimer();
	// 0x144694320
	void UpdateQuestsEndOfDay();

	FDateTime LastUpdate; // shipping +0x298
	FTimerHandle EndOfDayTimerHandle; // shipping +0x2A0
};
