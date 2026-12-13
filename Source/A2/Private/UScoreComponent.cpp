// @reconstructed
// NOTE: done: BlueTest, RedTest, Increment/DecrementScoreBlue/Red (empty in shipping), GetTeamPoints, IncrementScoresTest (impl 0x1453a32d0, which only
// NOTE: destroys its argument), SetTeamPoints (adds Points), plus the control flow of IncrementScore (0x1453a2df0) and ResetScore (0x1453bab20).
// NOTE: ULuauBehavior slots 195 / 200 / 202 reconstructed from the vtable (0x1453ac370 / 0x1453984b0 / 0x1453a4980).
#include "UScoreComponent.h"
#include "A2LuauClasses.h"
#include "NetVarRef.h"
#include "NetVarStore.h"
#include "NetworkedVariable.h"

// Leaf node of a FindLeaf result (shipping dereferences the optional unchecked, as here).
static FNetworkedVariable* ScoreLeafNode(const TOptional<FNetVarRef>& Ref)
{
	const FNetVarId& Id = Ref.GetValue().Id;
	return (Id.Local.PoolSelect == 0 ? Id.StoreData->Records0 : Id.StoreData->Records1).GetData()[Id.Local.Index]->Node;
}

// Game-data vector write (GameDataRef +0x288 -> leaf lookup 0x144711ee0 -> vector setter). An unbound ref / missing field is skipped,
// like ULuauBehavior::SetGameDataNumber.
static void ScoreSetGameDataVector(UScoreComponent* Score, FName Field, const FVector& Value)
{
	if (Score->GameDataRef.Holder == nullptr)
	{
		return;
	}
	const TOptional<FNetVarRef> Leaf = Score->GameDataRef.FindLeaf(Field, false);
	if (Leaf.IsSet())
	{
		NetVarSetVector(Leaf.GetValue(), Value);
	}
}

// native thunk 0x14533d6f0
void UScoreComponent::BindLuauClasses(ULuauVM* LuauVM)
{
	// impl 0x145397550: class "Score" on _G, property "teamCount" (member +0x5A8, getter 0x1453cc1f0 / setter 0x1453cce20), function
	// "GetTeamPoints" (0x1453a12f0; the UFUNCTION, already reachable through reflection)
	if (lua_State* L = A2LuauClasses::StateOf(LuauVM))
	{
		LuauBinding::EnsureGlobalClassTable(L, "Score");
	}
	A2LuauClasses::IntProperty("teamCount", &UScoreComponent::TeamCount);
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
		// game-data writes (0x1453a2df0: every lookup goes through GameDataRef +0x288, not the serverData bag), in shipping order
		SetGameDataString(FName("lastPlayerScored"), GoalInfo.PlayerScored);
		SetGameDataNumber(FName("lastPlayerScoredID"), (float)GoalInfo.PlayerScoredID);
		ScoreSetGameDataVector(this, FName("lastGoalLocation"), GoalInfo.GoalPosition);
		SetGameDataNumber(FName("lastGoalDistance"), GoalInfo.Distance);
		ScoreSetGameDataVector(this, FName("lastGoalSpeed"), GoalInfo.Velocity);
		SetGameDataNumber(FName("points"), (float)GoalInfo.GoalPoints);
		SetGameDataNumber(FName("lastGoalBounces"), (float)GoalInfo.Bounces);
		SetGameDataNumber(FName("lastGoalPasses"), (float)GoalInfo.Passes);
		SetGameDataNumber(FName("scoringTeam"), (float)GoalInfo.ScoringTeam);
		SetGameDataNumber(FName("playerScoredTeam"), (float)GoalInfo.PlayerScoredTeam);
		const bool bBlue = GoalInfo.ScoringTeam == 0 || bCombineScores;
		const FName ScoreField = bBlue ? FName("blueScore") : FName("magentaScore");
		const float NewTeamScore = (float)(GoalInfo.GoalPoints + (bBlue ? TeamPoints[0] : TeamPoints[1]));
		SetGameDataNumber(ScoreField, NewTeamScore);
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
	// 0x1453bab20
	SetGameDataNumber(FName("blueScore"), 0.f);
	SetGameDataNumber(FName("magentaScore"), 0.f);
	SetGameDataNumber(FName("points"), 0.f);
}

// native thunk 0x14533fda0
void UScoreComponent::SetTeamPoints(int32 TeamIndex, int32 Points)
{
	TeamPoints[TeamIndex] += Points;
}

// ctor 0x14538c310: TeamCount = 2 and TeamPoints filled with TeamCount entries of -1 (slot 195 indexes [0] and [1] unchecked, so they must
// exist before game data binds), the behaviour's ComponentName (+0x360) = "score" (Luau component lookup), +0x430 cleared.
UScoreComponent::UScoreComponent()
{
	TeamCount = 2; // +0x5A8
	for (int32 Index = 0; Index < TeamCount; ++Index)
	{
		TeamPoints.Add(-1); // +0x598
	}
	ComponentName = TEXT("score"); // +0x360
}

// slot 195, 0x1453ac370 (no Super call). Every game-data field is read first (each leaf optional released after its read), then the
// cached members are updated in shipping order; record holders are pushed back into game data, and the score / record delegates fire.
void UScoreComponent::LuauSlot195_OnGameDataChanged()
{
	auto ReadNumber = [this](const char* Field)
	{
		TOptional<FNetVarRef> Ref = GameDataRef.FindLeaf(FName(Field), false); // +0x288, 0x14463fe20
		const float Value = static_cast<FNetworkedNumber*>(ScoreLeafNode(Ref))->Value;
		Ref.Reset();
		return Value;
	};
	auto ReadVector = [this](const char* Field)
	{
		TOptional<FNetVarRef> Ref = GameDataRef.FindLeaf(FName(Field), false); // 0x144711ee0 (same lookup)
		const FVector Value = static_cast<FNetworkedVector3*>(ScoreLeafNode(Ref))->Value;
		Ref.Reset();
		return Value;
	};
	auto ReadString = [this](const char* Field)
	{
		TOptional<FNetVarRef> Ref = GameDataRef.FindLeaf(FName(Field), false);
		FString Value = static_cast<FNetworkedString*>(ScoreLeafNode(Ref))->Value;
		Ref.Reset();
		return Value;
	};

	const float NewBlueScore = ReadNumber("blueScore");
	const float NewMagentaScore = ReadNumber("magentaScore");
	const FVector NewGoalLocation = ReadVector("lastGoalLocation");
	const float NewGoalDistance = ReadNumber("lastGoalDistance");
	const FVector NewGoalSpeed = ReadVector("lastGoalSpeed");
	const FString NewPlayerScored = ReadString("lastPlayerScored");
	const float NewPlayerScoredID = ReadNumber("lastPlayerScoredID");
	const FVector NewFastestGoal = ReadVector("fastestGoal");
	const FString NewFastestPlayer = ReadString("fastestGoalPlayerScored");
	const float NewLongestGoal = ReadNumber("longestGoal");
	const FString NewLongestPlayer = ReadString("longestGoalPlayerScored");
	const float NewPoints = ReadNumber("points");
	const float NewGoalPasses = ReadNumber("lastGoalPasses");
	const float NewGoalBounces = ReadNumber("lastGoalBounces");
	const float NewMostPasses = ReadNumber("mostGoalPasses");
	const FString NewPassesPlayer = ReadString("passesGoalPlayerScored");
	const float NewMostBounces = ReadNumber("mostGoalBounces");
	const float NewScoringTeam = ReadNumber("scoringTeam");
	const float NewPlayerScoredTeam = ReadNumber("playerScoredTeam");
	const FString NewBouncesPlayer = ReadString("bouncesGoalPlayerScored");

	LastPoints = (int32)NewPoints; // +0x518
	if (NewPlayerScoredTeam != (float)LastPlayerScoredTeam) // +0x538
	{
		LastPlayerScoredTeam = (int32)NewPlayerScoredTeam;
	}
	if (NewGoalLocation != LastGoalLocation) // +0x4D0
	{
		LastGoalLocation = NewGoalLocation;
	}
	if (LastPlayerScored != NewPlayerScored) // +0x540
	{
		LastPlayerScored = NewPlayerScored;
	}
	if (NewPlayerScoredID != (float)LastPlayerScoredID) // +0x550
	{
		LastPlayerScoredID = (int32)NewPlayerScoredID;
	}
	if (NewGoalDistance != LastGoalDistance) // +0x52C
	{
		const bool bNewLongest = NewGoalDistance > NewLongestGoal;
		LastGoalDistance = NewGoalDistance;
		if (bNewLongest)
		{
			SetGameDataNumber(FName("longestGoal"), LastGoalDistance);
			SetGameDataString(FName("longestGoalPlayerScored"), LastPlayerScored);
		}
	}
	if (NewGoalSpeed != LastGoalSpeed) // +0x4E8
	{
		LastGoalSpeed = NewGoalSpeed;
		if (LastGoalSpeed.Size() >= NewFastestGoal.Size())
		{
			ScoreSetGameDataVector(this, FName("fastestGoal"), LastGoalSpeed);
			SetGameDataString(FName("fastestGoalPlayerScored"), LastPlayerScored);
		}
	}
	if ((float)LastPasses != NewGoalPasses) // +0x51C
	{
		LastPasses = (int32)NewGoalPasses;
		if (LastPasses > MostPasses) // +0x528
		{
			SetGameDataNumber(FName("mostGoalPasses"), (float)LastPasses);
			SetGameDataString(FName("passesGoalPlayerScored"), LastPlayerScored);
		}
	}
	if ((float)LastBounces != NewGoalBounces) // +0x520
	{
		LastBounces = (int32)NewGoalBounces;
		if (LastBounces > MostBounces) // +0x524
		{
			SetGameDataNumber(FName("mostGoalBounces"), (float)LastBounces);
			SetGameDataString(FName("bouncesGoalPlayerScored"), LastPlayerScored);
		}
	}
	if ((float)ScoringTeam != NewScoringTeam) // +0x534
	{
		ScoringTeam = (int32)NewScoringTeam;
	}

	// Team score changes (TeamPoints +0x598, [0] = blue, [1] = magenta): the goal info is built from the cached members before the store,
	// OnScored (+0x478) fires for a non-zero score, and a score past 99 resets the board.
	auto OnTeamScoreChanged = [this](int32 TeamIndex, float NewScore)
	{
		FGoalInfo Info;
		Info.ScoringTeam = ScoringTeam;
		Info.Velocity = LastGoalSpeed;
		Info.Distance = LastGoalDistance;
		Info.GoalPosition = LastGoalLocation;
		Info.PlayerScored = LastPlayerScored;
		Info.GoalPoints = LastPoints;
		Info.Bounces = LastBounces;
		Info.Passes = LastPasses;
		Info.PlayerScoredTeam = LastPlayerScoredTeam;
		Info.PlayerScoredID = LastPlayerScoredID;
		TeamPoints[TeamIndex] = (int32)NewScore;
		if (NewScore != 0.f)
		{
			OnScored.Broadcast(Info);
		}
		if (NewScore > 99.f)
		{
			ResetScore();
		}
	};
	if (NewBlueScore != (float)TeamPoints[0])
	{
		OnTeamScoreChanged(0, NewBlueScore);
	}
	if (NewMagentaScore != (float)TeamPoints[1])
	{
		OnTeamScoreChanged(1, NewMagentaScore);
	}

	if (FastestPlayerScored != NewFastestPlayer) // +0x558
	{
		FastestPlayerScored = NewFastestPlayer;
	}
	if (LongestPlayerScored != NewLongestPlayer) // +0x568
	{
		LongestPlayerScored = NewLongestPlayer;
	}
	if (BouncesPlayerScored != NewBouncesPlayer) // +0x578
	{
		BouncesPlayerScored = NewBouncesPlayer;
	}
	if (PassesPlayerScored != NewPassesPlayer) // +0x588
	{
		PassesPlayerScored = NewPassesPlayer;
	}

	if (NewLongestGoal > LongestGoalDistance) // +0x530
	{
		LongestGoalDistance = NewLongestGoal;
		UpdateLongestGoal.Broadcast(LongestGoalDistance, LongestPlayerScored, LastPlayerScoredTeam); // +0x498
	}
	// The fastest-goal record only fires for a named holder (case-sensitive compare against "none").
	if (NewFastestGoal.Size() >= FastestGoalSpeed.Size() && !FastestPlayerScored.Equals(TEXT("none"), ESearchCase::CaseSensitive)) // +0x500
	{
		FastestGoalSpeed = NewFastestGoal;
		UpdateFastestGoal.Broadcast(FastestGoalSpeed, FastestPlayerScored, LastPlayerScoredTeam); // +0x488
	}
	if (NewMostPasses > (float)MostPasses)
	{
		MostPasses = (int32)NewMostPasses;
		UpdatePassesGoal.Broadcast(MostPasses, PassesPlayerScored, LastPlayerScoredTeam); // +0x4B8
	}
	if (NewMostBounces > (float)MostBounces)
	{
		MostBounces = (int32)NewMostBounces;
		UpdateBouncesGoal.Broadcast(MostBounces, BouncesPlayerScored, LastPlayerScoredTeam); // +0x4A8
	}
}

// slot 200, 0x1453984b0: TeamPoints is emptied and refilled with TeamCount entries of -1, then the base unbind (0x1446cd5e0).
void UScoreComponent::LuauSlot200_UnbindNetVars()
{
	TeamPoints.Empty();
	for (int32 i = 0; i < TeamCount; ++i)
	{
		TeamPoints.Add(-1);
	}
	Super::LuauSlot200_UnbindNetVars();
}

// slot 202, 0x1453a4980 (no Super call): the score fields of the game-data schema, appended to Properties in shipping order.
void UScoreComponent::LuauSlot202_ApplyDefaults(FNetworkedObject* Defaults, FNetworkedObject* Properties)
{
	auto AddNode = [Properties](FNetworkedVariable* Node)
	{
		const int32 Index = Properties->Children.Add(FNetVarNodePtr(Node));
		Properties->ChildIndices.Add(Node->Name, Index);
	};
	auto AddNumber = [&AddNode](const char* Name, float Value)
	{
		FNetworkedNumber* Node = new FNetworkedNumber(FName(Name), Value); // Malloc 0x48, type 3
		NetVarTrackNumberAllocation(Node);
		AddNode(Node);
	};
	auto AddVector = [&AddNode](const char* Name)
	{
		FNetworkedVector3* Node = new FNetworkedVector3(FName(Name), FVector::ZeroVector); // Malloc 0x50, type 7
		NetVarTrackVector3Allocation(Node);
		AddNode(Node);
	};
	auto AddString = [&AddNode](const char* Name)
	{
		FNetworkedString* Node = new FNetworkedString(FName(Name), FString(TEXT("none"))); // Malloc 0x50, type 4
		NetVarTrackStringAllocation(Node);
		AddNode(Node);
	};
	AddNumber("blueScore", 0.f);
	AddNumber("magentaScore", 0.f);
	AddVector("lastGoalLocation");
	AddNumber("lastGoalDistance", 0.f);
	AddVector("lastGoalSpeed");
	AddString("lastPlayerScored");
	AddNumber("lastPlayerScoredID", -1.f);
	AddVector("fastestGoal");
	AddString("fastestGoalPlayerScored");
	AddNumber("longestGoal", 0.f);
	AddString("longestGoalPlayerScored");
	AddNumber("mostBouncesGoal", 0.f);
	AddString("bouncesGoalPlayerScored");
	AddNumber("mostPassesGoal", 0.f);
	AddString("passesGoalPlayerScored");
	AddNumber("points", 0.f);
	AddNumber("lastGoalBounces", 0.f);
	AddNumber("lastGoalPasses", 0.f);
	AddNumber("mostGoalBounces", 0.f);
	AddNumber("mostGoalPasses", 0.f);
	AddNumber("scoringTeam", 0.f);
	AddNumber("playerScoredTeam", 0.f);
}
