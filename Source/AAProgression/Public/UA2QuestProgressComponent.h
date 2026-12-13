// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AAProgressionTypes.h"
#include "Components/ActorComponent.h"
#include "UObject/NoExportTypes.h"
#include "UA2QuestProgressComponent.generated.h"

class APawn;

// shipping size 0xD8
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class AAPROGRESSION_API UA2QuestProgressComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UA2QuestProgressComponent(); // ctor 0x144684f40
	UPROPERTY(BlueprintAssignable)
	FA2OnLocalQuestUpdated OnLocalQuestUpdated; // 0x00A8
	UPROPERTY(EditAnywhere, Category="A2")
	uint8 DefaultProgress = 0; // 0x00B8
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FName QuestName; // 0x00BC
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FGuid QuestID; // 0x00C4

	UFUNCTION(BlueprintPure, Category="A2")
	uint8 GetProgressOnLocalClient() const; // thunk 0x1446950b0
	UFUNCTION(BlueprintPure, Category="A2")
	uint8 GetProgressOnServerForPawn(APawn* Pawn) const; // thunk 0x1446951d0
	UFUNCTION()
	void OnQuestProgressionUpdated(const FAAPlayerQuestInstance& QuestProgression); // thunk 0x144695c30
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetProgressFromLocalClient(APawn* Pawn, const uint8 Progress) const; // thunk 0x144696540
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetProgressFromServer(APawn* Pawn, const uint8 Progress) const; // thunk 0x144696760
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetQuestID(const FGuid& Guid); // thunk 0x144696980
};
