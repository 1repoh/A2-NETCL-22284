// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "AAProgressionTypes.h"
#include "Subsystems/WorldSubsystem.h"
#include "UA2ProgressionBinderSystem.generated.h"


// shipping size 0x48
UCLASS(Blueprintable, BlueprintType)
class A2_API UA2ProgressionBinderSystem : public UWorldSubsystem
{
	GENERATED_BODY()

public:

	UFUNCTION()
	void OnQuestProgressionUpdated(const FAAPlayerQuestInstance& QuestProgression); // thunk 0x1452f69f0


protected:
	void ApplyQuestProgression(const FAAPlayerQuestInstance& QuestProgression); // shipping 0x14545e970


public:
	UA2ProgressionBinderSystem();
	virtual void Initialize(FSubsystemCollectionBase& Collection) override; // 0x1454694f0
	virtual void OnWorldBeginPlay(UWorld& InWorld) override;            // 0x145471fb0
};
