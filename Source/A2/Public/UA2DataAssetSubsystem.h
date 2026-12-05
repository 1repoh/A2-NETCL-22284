// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "UA2DataAssetSubsystem.generated.h"

class UDataTable;
class UObject;
class UQuestAssets;

// shipping size 0x48
UCLASS(Blueprintable, BlueprintType)
class A2_API UA2DataAssetSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	bool CreateSubsystem = false; // 0x0030
	UPROPERTY(EditAnywhere, Category="A2")
	TObjectPtr<UDataTable> QuestDataTable; // 0x0038
	UPROPERTY(EditAnywhere, Category="A2")
	TObjectPtr<UQuestAssets> QuestAssets; // 0x0040

	UFUNCTION(BlueprintPure, Category="A2")
	static UQuestAssets* GetQuestAssets(const UObject* WorldContextObject); // thunk 0x1452e3990
	UFUNCTION(BlueprintPure, Category="A2")
	static UDataTable* GetQuestDataTable(const UObject* WorldContextObject); // thunk 0x1452e3a20

	virtual bool ShouldCreateSubsystem(UObject* Outer) const override;
};
