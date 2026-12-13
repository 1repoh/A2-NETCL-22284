-- External Definitions, Please do not touch
-- =================================
function Invoke_OnScored(goalInfo: FGoalInfo): () end;
function Invoke_UpdateCppTeam(team: number): () end;
function Invoke_UpdateGoalShape(goal: number): () end;
props = {
	team = 0
}
-- =================================

function BeginPlay()
end

function Delegate_OnGoal(goalInfo: FGoalInfo)
	if goalInfo.distance > 1150 then
		goalInfo.goalPoints = 3
	else
		goalInfo.goalPoints = 2
	end
	Invoke_OnScored(goalInfo)
end

function Delegate_OnLoadGoalA()
	log("Switched to goal A")
	Invoke_UpdateGoalShape(0)
end

function Delegate_OnLoadGoalB()
	Invoke_UpdateGoalShape(1)
end

function Delegate_OnLoadGoalC()
	Invoke_UpdateGoalShape(2)
end

function Delegate_OnLoadGoalD()
	Invoke_UpdateGoalShape(3)
end

function Delegate_OnLoadGoalE()
	Invoke_UpdateGoalShape(4)
end

function Debug_FakeScore()
	log("Scored on goal: " .. props.team)
	--Invoke_OnScored(goalInfo)
end