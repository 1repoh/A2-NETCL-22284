-- External Definitions, Please do not touch
-- =========================================================================
function Invoke_SetGoalColorByIndex(index: number): () end
function Invoke_ResetGoalColor(resetBlocks: boolean): () end
function Invoke_UpdateCppTeam(team: number): () end
function Invoke_GameStartTimer(): () end
function Invoke_PauseTimer(): () end
function Invoke_ResetTimer(): () end
function Invoke_StartBasicTimer(number): () end
function Invoke_SetMaxTime(number): () end
function Invoke_LuaStartCountdown(number): () end
function Invoke_LuaSkipCountdown(): () end
function Invoke_LuaStartCountup(): () end
function Invoke_LuaStopCountup(): () end
function Invoke_LuaSetGameBegun(boolean): () end

function Invoke_OpenForceFieldF(): () end
function Invoke_CloseForceFieldF(): () end

function Invoke_IncrementScore(goalInfo: FGoalInfo): () end
function Invoke_ResetScore(): () end
function Invoke_EnableGoalEffects(): () end
function Invoke_DisableGoalEffects(): () end

function Invoke_UpdateGameStateManager(number): () end

function Invoke_SpawnBall(): () end
function Invoke_SmoothResetBall(): () end

primaryScoreboard = Score.nilValue
primaryBall = DiscEntity.nilValue
primarySpawner = BallSpawner.nilValue
props = {
	matchLengthSeconds = 0,
	mercyWinDifference = 12,
	overtimeLengthSeconds = 0,
    __call = function()
        return 15
    end
}

-- =========================================================================

-- currentState is the currentState of the gamemode
State = {
	NOT_RUNNING = 0, -- Game is not running

	WAITING_TO_START = 1, -- Server just started up, Wait 20 seconds before starting the game

	GAME_BEGIN_ENTER = 2, -- Game is waiting to start

	GAME_BEGIN = 3,

	RUNNING = 5, -- Running

	TEAM_SCORED_ENTER = 6, -- Team has scored, Wait

	TEAM_SCORED = 7, -- Team has scored, Wait

	BEGIN_PLAY = 14, -- Server just started up, Wait 20 seconds before starting the game

	PRACTICE_START = 15,
	PRACTICE_ON_SCORED = 16,
	PRACTICE_FLING_BALL = 17,
    PRACTICE_RUNNING = 18,
    PRACTICE_ON_PASS_CAUGHT = 19,
}

StateNames = {
	[State.NOT_RUNNING] = "NOT_RUNNING",
	[State.WAITING_TO_START] = "WAITING_TO_START",
	[State.GAME_BEGIN_ENTER] = "GAME_BEGIN_ENTER",
	[State.GAME_BEGIN] = "GAME_BEGIN",
	[State.RUNNING] = "RUNNING",
	[State.TEAM_SCORED_ENTER] = "TEAM_SCORED_ENTER",
	[State.TEAM_SCORED] = "TEAM_SCORED",
	[State.BEGIN_PLAY] = "BEGIN_PLAY",
	[State.PRACTICE_START] = "PRACTICE_START",
	[State.PRACTICE_ON_SCORED] = "PRACTICE_ON_SCORED",
	[State.PRACTICE_FLING_BALL] = "PRACTICE_FLING_BALL",
    [State.PRACTICE_RUNNING] = "PRACTICE_RUNNING",
    [State.PRACTICE_ON_PASS_CAUGHT] = "PRACTICE_ON_PASS_CAUGHT",
}

countdownFinishedDirections = {
}

currentState = State.NOT_RUNNING

MAX_OVERTIME_COUNT = 2
currentOvertimeCount = 0

usingForcefield = "F"

----

function Debug_OnGameStart(): ()
	OnGameStart()
end
function OnGameStart()
    SwitchState(State.GAME_START_COUNTDOWN)
end

stateMachineOnEnters = {
	[State.NOT_RUNNING] = nil,
    [State.BEGIN_PLAY] = {
        onEnter = function() 
            if primarySpawner == nil then
                --log("spawner is nil")
            else
                primaryBall = primarySpawner.getSpawnedBall(primarySpawner)
                if primaryBall == nil then
                    --log("now ball is nil")
                end
            end
            --Invoke_PauseTimer()
            --Invoke_SetMaxTime(props.matchLengthSeconds * 1000)
            if primaryBall ~= nil then
                primaryBall:unFreeze(true)
            end
        end,
        nextState = State.WAITING_TO_START,
        basicTimerLength = 5
    },
	[State.WAITING_TO_START] = {
        onEnter = function() 
            if primarySpawner == nil then
                --log("spawner is nil")
            else
                primaryBall = primarySpawner.getSpawnedBall(primarySpawner)
                if primaryBall == nil then
                    --log("now ball is nil")
                end
            end
            --Invoke_PauseTimer()
            if primaryBall ~= nil then
                primaryBall:unFreeze(true)
            end
        end,
        nextState = State.GAME_BEGIN,
        basicTimerLength = 5
	},
	[State.GAME_BEGIN_ENTER] = {
        onEnter = function()
            if usingForcefield == "F" then
                --Invoke_CloseForceFieldF()
            end
            currentOvertimeCount = 0
        end,
		nextState = State.GAME_BEGIN,
        basicTimerLength = 2.5
        
	},
	[State.GAME_BEGIN] = {
        onEnter = function()
            if primarySpawner == nil then
                --log("spawner is nil")
            else
                primaryBall = primarySpawner.getSpawnedBall(primarySpawner)
                if primaryBall == nil then
                    --log("now ball is nil")
                end
            end
        end,
		nextState = State.PRACTICE_START,
        basicTimerLength = .25
	},
	[State.TEAM_SCORED_ENTER] = {
		onEnter = function()
            --Invoke_PauseTimer()
            --Invoke_DisableGoalEffects()
			--Invoke_StartBasicTimer(1)
		end,
		nextState = State.TEAM_SCORED,
        basicTimerLength = 0.25
	},
	[State.TEAM_SCORED] = {
        onEnter = function()
            --Invoke_StartBasicTimer(1)
		end,
		nextState = State.NEXT_POINT_COUNTDOWN,
        basicTimerLength = 5
	},	
    [State.PRACTICE_START] = {
        onEnter = function()
            Invoke_ResetTimer()
            Invoke_ResetScore()
            Invoke_SetMaxTime(0)
            Invoke_ResetGoalColor(true)
            if usingForcefield == "F" then
                --Invoke_CloseForceFieldF()
            end
            Invoke_LuaStartCountup()
        end,
        nextState = State.PRACTICE_RUNNING,
        basicTimerLength = 1
	},		
    [State.PRACTICE_ON_SCORED] = {
        onEnter = function()
            Invoke_DisableGoalEffects()
        end,
		nextState = State.PRACTICE_RUNNING,
        basicTimerLength = 1.5
	},	
    [State.PRACTICE_FLING_BALL] = {
        onEnter = function() 
        end,
		nextState = State.PRACTICE_RUNNING,
        basicTimerLength = 5
	},	
    [State.PRACTICE_RUNNING] = {
        onEnter = function() 
            Invoke_EnableGoalEffects()
        end,
	},	
    [State.PRACTICE_ON_PASS_CAUGHT] = {
        onEnter = function() 
        end,
	},	
}

function SwitchState(state: number)
    Invoke_UpdateGameStateManager(state)
    currentState = state
    --log("Switching to state: " .. StateNames[state])
    stateMachineOnEnters[currentState].onEnter()
    local length = stateMachineOnEnters[currentState].basicTimerLength
    if length ~= nil then
        Invoke_StartBasicTimer(length)
    end
end

netVarManager = NetVarManager.nilValue;
-- Called when this script starts up
function BeginPlay()
	--log("Begining Play!")
	--log("primaryScoreboard is " .. primaryScoreboard:getTeamPoints(1))
    Invoke_DisableGoalEffects()
    SwitchState(State.BEGIN_PLAY)
    --netVarManager = NetVarManager.Get();
end

function Debug_MoveBall() 
end

function Delegate_BasicTimerFinished()
    --log("basic timer")
    if primarySpawner == nil then
        --log("spawner is nil")
    else
        primaryBall = primarySpawner.getSpawnedBall(primarySpawner)
        if primaryBall == nil then
            --log("now ball is nil")
        end
    end
	--log("Basic timer finished at: " .. StateNames[currentState])
    if (stateMachineOnEnters[currentState].nextState) then
        SwitchState(stateMachineOnEnters[currentState].nextState)
    end
end


function Delegate_OnTimerCountdownFinished(): ()
    if primarySpawner == nil then
        --log("spawner is nil")
    else
        primaryBall = primarySpawner.getSpawnedBall(primarySpawner)
        if primaryBall == nil then
            --log("now ball is nil")
        end
    end
end

-- ====== Input events ======
function Delegate_OnTeamScored(goalInfo: FGoalInfo): ()
    if primarySpawner == nil then
        --log("spawner is nil")
    else
        primaryBall = primarySpawner.getSpawnedBall(primarySpawner)
        if primaryBall == nil then
            --log("now ball is nil")
        end
    end
    if currentState == State.PRACTICE_RUNNING then
        Invoke_IncrementScore(goalInfo)
        Invoke_DisableGoalEffects()
        SwitchState(State.PRACTICE_ON_SCORED)
    end
end

function Delegate_OnBallHitsBackWall(disc: DiscEntity)
    local id = disc.networkedLastPlayerToHoldThis
    local teamIndex;
    if id == -1 then
        teamIndex = 0;
    else
        teamIndex = VRPawn.GetTeamIndexByID(id)
    end
    --Invoke_EnableGoalEffects()
    -- this function is named incorrectly as of 11/21/2023
    -- all it does is change back wall color and play a sound
    Invoke_SetGoalColorByIndex(teamIndex)
    -- commented out because we dont want to change goalie block colors anymore
    -- if teamIndex == 0 then
    --     Invoke_UpdateCppTeam(1)
    -- else
    --     Invoke_UpdateCppTeam(0)
    -- end
end

function Delegate_OnUseForceFieldF(): ()
    if usingForcefield ~= "F" then
        usingForcefield = "F"
        --Invoke_CloseForceFieldF()
    end
end

function Delegate_OnEndGameButtonPress(): ()
    SwitchState(State.GAME_EXIT)
end
