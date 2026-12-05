// @reconstructed
// NOTE: done: BlueTest, RedTest, Increment/DecrementScoreBlue/Red (empty in shipping), GetTeamPoints, IncrementScoresTest (impl 0x1453a32d0, which only
// NOTE: destroys its argument), SetTeamPoints (adds Points), plus the control flow of IncrementScore (0x1453a2df0) and ResetScore (0x1453bab20).
// NOTE: left: the Luau property-bag (NetVars) writes in IncrementScore/ResetScore. Each is a by-name lookup on the ULuauBehavior property bag at
// NOTE: +0x2D0 (0x14463fe20 number/string, 0x1446b1ee0 vector) then a setter (0x144643f30 number, 0x144644120 string, UVectorNetVar::SetValue).
// NOTE: The SandboxEngine stubs don't declare these yet, so they're TODOs with the exact field names. BindLuauClasses (0x145397550) registers the
// NOTE: Luau class "Score" (property "teamCount", method "GetTeamPoints"); TODO(luau).
// NOTE: No virtuals file (the ctor/vtable were not dumped).
#include "UScoreComponent.h"

// native thunk 0x14533d6f0
void UScoreComponent::BindLuauClasses(ULuauVM* LuauVM)
{
	// TODO(luau, ida 0x145397550): register the global Luau class "Score": a "teamCount" getter/setter (sub_1453cc1f0 / sub_1453cce20)
	// and the method "GetTeamPoints" (sub_1453a12f0 via sub_1453855a0).
}

// native thunk 0x14533d770
void UScoreComponent::BlueTest()
{
	TeamPoints[0] += FMath::RandRange(1, 3);
}

// native thunk 0x1452e3e80 (empty body)
void UScoreComponent::DecrementScoreBlue()
{
}

// native thunk 0x1452e3e80 (empty body)
void UScoreComponent::DecrementScoreRed()
{
}

// native thunk 0x14533dc30
int32 UScoreComponent::GetTeamPoints(int32 TeamIndex)
{
	return TeamPoints[TeamIndex];
}

// native thunk 0x14533dd70
void UScoreComponent::IncrementScore(const FGoalInfo& GoalInfo)
{
	AActor* Owner = GetOwner();
	if (Owner && Owner->GetLocalRole() == ROLE_Authority)
	{
		// TODO(ida 0x1453a2df0): property-bag writes, in this order:
		//   "lastPlayerScored" = GoalInfo.PlayerScored (string)
		//   "lastPlayerScoredID" = (float)GoalInfo.PlayerScoredID
		//   "lastGoalLocation" = GoalInfo.GoalPosition (vector)
		//   "lastGoalDistance" = GoalInfo.Distance
		//   "lastGoalSpeed" = GoalInfo.Velocity (vector)
		//   "points" = (float)GoalInfo.GoalPoints
		//   "lastGoalBounces" = (float)GoalInfo.Bounces
		//   "lastGoalPasses" = (float)GoalInfo.Passes
		//   "scoringTeam" = (float)GoalInfo.ScoringTeam
		//   "playerScoredTeam" = (float)GoalInfo.PlayerScoredTeam
		const bool bBlue = GoalInfo.ScoringTeam == 0 || bCombineScores;
		const FName ScoreField = bBlue ? FName("blueScore") : FName("magentaScore");
		const float NewTeamScore = (float)(GoalInfo.GoalPoints + (bBlue ? TeamPoints[0] : TeamPoints[1]));
		// TODO(ida 0x1453a2df0): property-bag number ScoreField = NewTeamScore
		(void)ScoreField;
		(void)NewTeamScore;
	}
}

// native thunk 0x1452e3e80 (empty body)
void UScoreComponent::IncrementScoreBlue()
{
}

// native thunk 0x1452e3e80 (empty body)
void UScoreComponent::IncrementScoreRed()
{
}

// native thunk 0x14533df10, impl 0x1453a32d0 (does nothing with the goals)
void UScoreComponent::IncrementScoresTest(const TArray<FGoalInfo>& GoalInfo)
{
}

// native thunk 0x14533e360
void UScoreComponent::RedTest()
{
	TeamPoints[1] += FMath::RandRange(1, 3);
}

// native thunk 0x14533e4c0
void UScoreComponent::ResetScore()
{
	for (int32 i = 0; i < TeamPoints.Num(); ++i)
	{
		TeamPoints[i] = 0;
	}
	// TODO(ida 0x1453bab20): property-bag numbers "blueScore" = 0, "magentaScore" = 0, "points" = 0
}

// native thunk 0x14533fda0
void UScoreComponent::SetTeamPoints(int32 TeamIndex, int32 Points)
{
	TeamPoints[TeamIndex] += Points;
}
