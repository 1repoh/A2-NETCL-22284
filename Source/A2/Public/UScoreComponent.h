// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "UImGuiDebuggable.h"
#include "ULuauBehavior.h"
#include "ULuauPlugin.h"
#include "UObject/NoExportTypes.h"
#include "UScoreComponent.generated.h"

class ULuauVM;

// shipping size 0x5B0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UScoreComponent : public ULuauBehavior, public ILuauPlugin, public IImGuiDebuggable
{
	GENERATED_BODY()

public:
	UScoreComponent(); // 0x14538c310
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FDelegateMostPassesGoal, int32, passes, const FString&, playerScored, int32, scoringTeam);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FDelegateMostBouncesGoal, int32, bounces, const FString&, playerScored, int32, scoringTeam);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FDelegateLongestGoal, float, goalDistance, const FString&, playerScored, int32, scoringTeam);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FDelegateFastestGoal, const FVector&, goalSpeed, const FString&, playerScored, int32, scoringTeam);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FDelegateOnScored, const FGoalInfo&, goalInfo);
	UPROPERTY(VisibleAnywhere, BlueprintAssignable, BlueprintCallable, Category="A2")
	FDelegateOnScored OnScored; // 0x0478
	UPROPERTY(VisibleAnywhere, BlueprintAssignable, BlueprintCallable, Category="A2")
	FDelegateFastestGoal UpdateFastestGoal; // 0x0488
	UPROPERTY(VisibleAnywhere, BlueprintAssignable, BlueprintCallable, Category="A2")
	FDelegateLongestGoal UpdateLongestGoal; // 0x0498
	UPROPERTY(VisibleAnywhere, BlueprintAssignable, BlueprintCallable, Category="A2")
	FDelegateMostBouncesGoal UpdateBouncesGoal; // 0x04A8
	UPROPERTY(VisibleAnywhere, BlueprintAssignable, BlueprintCallable, Category="A2")
	FDelegateMostPassesGoal UpdatePassesGoal; // 0x04B8
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool bCombineScores = false; // 0x04C8
	UPROPERTY()
	FVector LastGoalLocation; // 0x04D0
	UPROPERTY()
	FVector LastGoalSpeed; // 0x04E8
	UPROPERTY()
	FVector FastestGoalSpeed; // 0x0500
	UPROPERTY()
	int32 LastPoints = 0; // 0x0518
	UPROPERTY()
	int32 LastPasses = 0; // 0x051C
	UPROPERTY()
	int32 LastBounces = 0; // 0x0520
	UPROPERTY()
	int32 MostBounces = 0; // 0x0524
	UPROPERTY()
	int32 MostPasses = 0; // 0x0528
	UPROPERTY()
	float LastGoalDistance = 0.f; // 0x052C
	UPROPERTY()
	float LongestGoalDistance = 0.f; // 0x0530
	UPROPERTY()
	int32 ScoringTeam = 0; // 0x0534
	UPROPERTY()
	int32 LastPlayerScoredTeam = 0; // 0x0538
	UPROPERTY()
	FString LastPlayerScored; // 0x0540
	UPROPERTY()
	int32 LastPlayerScoredID = 0; // 0x0550
	UPROPERTY()
	FString FastestPlayerScored; // 0x0558
	UPROPERTY()
	FString LongestPlayerScored; // 0x0568
	UPROPERTY()
	FString BouncesPlayerScored; // 0x0578
	UPROPERTY()
	FString PassesPlayerScored; // 0x0588
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TArray<int32> TeamPoints; // 0x0598
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 TeamCount = 0; // 0x05A8

	UFUNCTION()
	static void BindLuauClasses(ULuauVM* LuauVM); // thunk 0x14533d6f0
	UFUNCTION(BlueprintCallable, Category="A2")
	void BlueTest(); // thunk 0x14533d770
	UFUNCTION(BlueprintCallable, Category="A2")
	void DecrementScoreBlue(); // thunk 0x1452e3e80
	UFUNCTION(BlueprintCallable, Category="A2")
	void DecrementScoreRed(); // thunk 0x1452e3e80
	UFUNCTION(BlueprintCallable, Category="A2")
	int32 GetTeamPoints(int32 TeamIndex); // thunk 0x14533dc30
	UFUNCTION(BlueprintCallable, Category="A2")
	void IncrementScore(const FGoalInfo& GoalInfo); // thunk 0x14533dd70
	UFUNCTION(BlueprintCallable, Category="A2")
	void IncrementScoreBlue(); // thunk 0x1452e3e80
	UFUNCTION(BlueprintCallable, Category="A2")
	void IncrementScoreRed(); // thunk 0x1452e3e80
	UFUNCTION(BlueprintCallable, Category="A2")
	void IncrementScoresTest(const TArray<FGoalInfo>& GoalInfo); // thunk 0x14533df10
	UFUNCTION(BlueprintCallable, Category="A2")
	void RedTest(); // thunk 0x14533e360
	UFUNCTION(BlueprintCallable, Category="A2")
	void ResetScore(); // thunk 0x14533e4c0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetTeamPoints(int32 TeamIndex, int32 Points); // thunk 0x14533fda0

	// ULuauBehavior overrides (plain virtuals)
	virtual void LuauSlot195_OnGameDataChanged() override;                                  // slot 195, 0x1453ac370 (no Super call)
	virtual void LuauSlot200_UnbindNetVars() override;                                      // slot 200, 0x1453984b0
	virtual void LuauSlot202_ApplyDefaults(FNetworkedObject* Defaults, FNetworkedObject* Properties) override; // slot 202, 0x1453a4980 (no Super call)
};
