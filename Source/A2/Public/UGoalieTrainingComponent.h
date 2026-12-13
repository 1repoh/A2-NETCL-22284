// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "ULuauBehavior.h"
#include "ULuauPlugin.h"
#include "UObject/NoExportTypes.h"
#include "UGoalieTrainingComponent.generated.h"

class ADiscEntity;
class AModuleSlot;
class AVRPawn;
class USceneComponent;

// shipping size 0x550
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UGoalieTrainingComponent : public ULuauBehavior, public ILuauPlugin
{
	GENERATED_BODY()

public:
	UGoalieTrainingComponent(); // 0x1454993e0
	virtual void LuauSlot195_OnGameDataChanged() override;                       // slot 195, 0x1454b6430
	virtual void LuauSlot203_BuildDefaults(FNetworkedObject* Defaults) override; // slot 203, 0x1454b4160 (Super first)
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FBlueprintAction);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FBlueprintDiscAction, ADiscEntity*, Disc);
	UPROPERTY(BlueprintReadOnly, Category="A2")
	TArray<FVector> HardcodedShotTargets; // 0x0458
	UPROPERTY(BlueprintAssignable)
	FBlueprintDiscAction BlueprintOnDiscSpawned; // 0x0468
	UPROPERTY(BlueprintReadWrite, Category="A2")
	TObjectPtr<AVRPawn> Player; // 0x0478
	UPROPERTY(BlueprintReadOnly, Category="A2")
	TObjectPtr<AModuleSlot> Slot; // 0x0480
	UPROPERTY(BlueprintReadWrite, Category="A2")
	TArray<TObjectPtr<USceneComponent>> TraceTargetsArray; // 0x0488
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool bIsEnabled = false; // 0x0498
	UPROPERTY(BlueprintReadOnly, Category="A2")
	int32 GoalieDifficulty = 0; // 0x049C
	UPROPERTY(BlueprintReadOnly, Category="A2")
	int32 MostSavesOnEasy = 0; // 0x04A0
	UPROPERTY(BlueprintReadOnly, Category="A2")
	int32 MostSavesOnMedium = 0; // 0x04A4
	UPROPERTY(BlueprintReadOnly, Category="A2")
	int32 MostSavesOnHard = 0; // 0x04A8
	UPROPERTY(BlueprintReadOnly, Category="A2")
	int32 MostSavesOnZen = 0; // 0x04AC
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString HighScorePlayerEasy; // 0x04B0
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString HighScorePlayerMedium; // 0x04C0
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString HighScorePlayerHard; // 0x04D0
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString HighScorePlayerZen; // 0x04E0
	UPROPERTY(BlueprintAssignable)
	FBlueprintAction BlueprintOnDisabled; // 0x04F0
	UPROPERTY(BlueprintAssignable)
	FBlueprintAction BlueprintOnEnabled; // 0x0500
	UPROPERTY(BlueprintAssignable)
	FBlueprintAction BlueprintEndBecausePlayerLeft; // 0x0510
	UPROPERTY(BlueprintAssignable)
	FBlueprintAction BlueprintGoalieDifficultyChanged; // 0x0520
	UPROPERTY(BlueprintAssignable)
	FBlueprintAction BlueprintUpdateLeaderboard; // 0x0530
	UPROPERTY(BlueprintAssignable)
	FBlueprintAction SpawnNextBall; // 0x0540

	UFUNCTION(BlueprintCallable, Category="A2")
	void EndBecausePlayerLeft(); // thunk 0x145322940
	UFUNCTION(BlueprintCallable, Category="A2")
	AVRPawn* GetRelevantPawn(); // thunk 0x145322b20
	UFUNCTION(BlueprintCallable, Category="A2")
	void GetSlot(); // thunk 0x145322b50
	UFUNCTION(BlueprintCallable, Category="A2")
	void LuaDisable(); // thunk 0x145322ba0
	UFUNCTION(BlueprintCallable, Category="A2")
	void LuaEnable(); // thunk 0x145322bc0
	UFUNCTION(BlueprintCallable, Category="A2")
	void PlayerHasJoined(); // thunk 0x1453232b0
	UFUNCTION(BlueprintCallable, Category="A2")
	ADiscEntity* RequestTrainingBallAtLocation(const FVector& Location, const FVector& Rotation); // thunk 0x1453234c0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetDifficulty(int32 NewDifficulty); // thunk 0x145323940
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetMostSavesOnDifficulty(int32 Difficulty, int32 NewMostSaves, const FString& PlayerName); // thunk 0x1453239d0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SpawnNextBallOnServer(); // thunk 0x145323d90
};
