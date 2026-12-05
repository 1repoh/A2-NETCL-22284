// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Actor.h"
#include "AA2RedCoinTimedQuestManagerActor.generated.h"

class AA2ProgressionButtonActor;
class AA2RedCoinTimedQuestActor;
class AVRPawn;

// shipping size 0x2B8
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AA2RedCoinTimedQuestManagerActor : public AActor
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, Category="A2")
	TArray<FA2RedCoinTimedQuestArray> Groups; // 0x02A0
	UPROPERTY(EditAnywhere, Category="A2")
	int32 NumberOfGroupCompletionsToComplete = 0; // 0x02B0
	UPROPERTY(EditAnywhere, Category="A2")
	EA2RedCoinTimedQuestManagerThrusterResponseType ThrusterResponseType; // 0x02B4

	UFUNCTION()
	void OnButtonPressedLocally(AA2ProgressionButtonActor* Button, AVRPawn* VRPawn); // thunk 0x1452f5f30
	UFUNCTION()
	void OnRedCoinTimedQuestEndedLocally(AA2RedCoinTimedQuestActor* RedCoinTimedQuestActor, const bool bCompleteNotFail, const AVRPawn* Pawn); // thunk 0x1452f6ac0
	UFUNCTION()
	void OnThrustersStateChanged(const AVRPawn* Pawn, const bool bOn); // thunk 0x1452f6e30

	AA2RedCoinTimedQuestManagerActor();
	virtual void BeginPlay() override;

private:
	/** shipping 0x145463b70: fails the currently active quest (if any) and clears the active indices. */
	bool FailActiveQuest();
	/** shipping 0x14548d320: undoes the thruster response applied when the quest was started. */
	void RemoveThrusterResponse(const AVRPawn* Pawn);

	int32 ActiveGroupIndex = -1; // shipping +0x298
	int32 ActivePairIndex = -1;  // shipping +0x29C
};
