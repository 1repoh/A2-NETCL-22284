// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "UGoalieTrainingComponent.h"
#include "ULuauBehavior.h"
#include "ULuauPlugin.h"
#include "UObject/NoExportTypes.h"
#include "UShootingTrainingComponent.generated.h"

class ADiscEntity;
class AModuleSlot;
class AVRPawn;

// shipping size 0x530
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UShootingTrainingComponent : public ULuauBehavior, public ILuauPlugin
{
	GENERATED_BODY()

public:
	UShootingTrainingComponent(); // ctor 0x145499f10
	virtual void LuauSlot195_OnGameDataChanged() override;                       // slot 195, 0x1454b6c90
	virtual void LuauSlot203_BuildDefaults(FNetworkedObject* Defaults) override; // slot 203, 0x1454b49f0 (Super first)
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FBlueprintAction);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FBlueprintDiscAction, ADiscEntity*, Disc);
	UPROPERTY(BlueprintAssignable)
	FBlueprintDiscAction BlueprintOnDiscSpawned; // 0x0458
	UPROPERTY(BlueprintReadWrite, Category="A2")
	TObjectPtr<AVRPawn> Player; // 0x0468
	UPROPERTY(BlueprintReadOnly, Category="A2")
	TObjectPtr<AModuleSlot> Slot; // 0x0470
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool bIsEnabled = false; // 0x0478
	UPROPERTY(BlueprintReadOnly, Category="A2")
	int32 ShootingDifficulty = 0; // 0x047C
	UPROPERTY(BlueprintReadOnly, Category="A2")
	int32 MostGoalsOnEasy = 0; // 0x0480
	UPROPERTY(BlueprintReadOnly, Category="A2")
	int32 MostGoalsOnMedium = 0; // 0x0484
	UPROPERTY(BlueprintReadOnly, Category="A2")
	int32 MostGoalsOnHard = 0; // 0x0488
	UPROPERTY(BlueprintReadOnly, Category="A2")
	int32 MostGoalsOnZen = 0; // 0x048C
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString HighScorePlayerEasy; // 0x0490
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString HighScorePlayerMedium; // 0x04A0
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString HighScorePlayerHard; // 0x04B0
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString HighScorePlayerZen; // 0x04C0
	UPROPERTY(BlueprintAssignable)
	FBlueprintAction BlueprintOnDisabled; // 0x04D0
	UPROPERTY(BlueprintAssignable)
	FBlueprintAction BlueprintOnEnabled; // 0x04E0
	UPROPERTY(BlueprintAssignable)
	FBlueprintAction BlueprintEndBecausePlayerLeft; // 0x04F0
	UPROPERTY(BlueprintAssignable)
	FBlueprintAction BlueprintShootingDifficultyChanged; // 0x0500
	UPROPERTY(BlueprintAssignable)
	FBlueprintAction BlueprintUpdateLeaderboard; // 0x0510
	UPROPERTY(BlueprintAssignable)
	FBlueprintAction SpawnNextBall; // 0x0520

	UFUNCTION(BlueprintCallable, Category="A2")
	void EndBecausePlayerLeft(); // thunk 0x14533d970
	UFUNCTION(BlueprintCallable, Category="A2")
	AVRPawn* GetRelevantPawn(); // thunk 0x14533db40
	UFUNCTION(BlueprintCallable, Category="A2")
	void GetSlot(); // thunk 0x14533db90
	UFUNCTION(BlueprintCallable, Category="A2")
	void LuaDisable(); // thunk 0x14533e300
	UFUNCTION(BlueprintCallable, Category="A2")
	void LuaEnable(); // thunk 0x14533e320
	UFUNCTION(BlueprintCallable, Category="A2")
	void PlayerHasJoined(); // thunk 0x14533e340
	UFUNCTION(BlueprintCallable, Category="A2")
	ADiscEntity* RequestTrainingBallAtLocation(const FVector& Location, const FVector& Rotation); // thunk 0x1453234c0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetDifficulty(int32 NewDifficulty); // thunk 0x14533efe0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetMostGoalsOnDifficulty(int32 Difficulty, int32 NewMostGoals, const FString& PlayerName); // thunk 0x14533fb10
	UFUNCTION(BlueprintCallable, Category="A2")
	void SpawnNextBallOnServer(); // thunk 0x14533ff20
};
