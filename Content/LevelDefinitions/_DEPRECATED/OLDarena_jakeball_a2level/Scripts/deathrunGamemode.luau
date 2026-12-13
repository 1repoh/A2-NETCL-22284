-- External Definitions, Please do not touch
-- =========================================================================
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

function Invoke_UpdateGameStateManager(number): () end

function Invoke_DisableForcefields(): () end
function Invoke_EnableForcefields(): () end
function Invoke_EnableBlueGoal(): () end

function Invoke_ResetGameComponents(): () end

function Invoke_ActivateResetTrigger(): () end
function Invoke_DisableResetTrigger(): () end

function Invoke_SpawnBall(): () end
function Invoke_SmoothResetBall(): () end

primaryScoreboard = Score.nilValue
primaryBall = DiscEntity.nilValue
primarySpawner = BallSpawner.nilValue
runnerTeamChanger = teamChange.nilValue
killerTeamChanger = teamChange.nilValue

killerTeamSizeOnGameStart = 0
runnerTeamSizeOnGameStart = 0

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

    GAME_EXIT = 10,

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
    [State.GAME_BEGIN] = State.RUNNING,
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
            Invoke_LuaSetGameBegun(false)
            Invoke_ResetTimer()
            Invoke_PauseTimer()
            Invoke_SetMaxTime(props.matchLengthSeconds * 1000)
            Invoke_EnableForcefields()
            Invoke_DisableResetTrigger()
        end,
        nextState = State.WAITING_TO_START,
        basicTimerLength = 5
    },
	[State.WAITING_TO_START] = {
        onEnter = function()
        end,
	},
	[State.GAME_BEGIN] = {
        onEnter = function()
            Invoke_LuaStartCountdown(6000)
        end,
	},
    [State.RUNNING] = {
        onEnter = function()
            log("entered running")
            runnerTeamSizeOnGameStart = runnerTeamChanger.currentTeamSize
            killerTeamSizeOnGameStart = killerTeamChanger.currentTeamSize
            Invoke_LuaSetGameBegun(true)
            Invoke_DisableForcefields()
        end,
    },
	[State.TEAM_SCORED_ENTER] = {
		onEnter = function()
		end,
		nextState = State.TEAM_SCORED,
        basicTimerLength = 0.25
	},
	[State.TEAM_SCORED] = {
        onEnter = function()
		end,
		nextState = State.NEXT_POINT_COUNTDOWN,
        basicTimerLength = 5
	},	
    [State.PRACTICE_START] = {
        onEnter = function()
            Invoke_ResetTimer()
            Invoke_SetMaxTime(0)
            Invoke_LuaStartCountup()
        end,
        nextState = State.PRACTICE_RUNNING,
        basicTimerLength = 1
	},		
    [State.PRACTICE_ON_SCORED] = {
        onEnter = function()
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
        end,
	},	
    [State.PRACTICE_ON_PASS_CAUGHT] = {
        onEnter = function() 
        end,
	},	
    [State.GAME_EXIT] = {
        onEnter = function()
            Invoke_LuaSetGameBegun(false)
            Invoke_PauseTimer()
            Invoke_EnableForcefields()
            Invoke_ResetGameComponents()
            Invoke_ActivateResetTrigger()
        end,
		nextState = State.BEGIN_PLAY,
        basicTimerLength = 5
	},  	
}

function SwitchState(state: number)
    Invoke_UpdateGameStateManager(state)
    currentState = state
    stateMachineOnEnters[currentState].onEnter()
    local length = stateMachineOnEnters[currentState].basicTimerLength
    if length ~= nil then
        Invoke_StartBasicTimer(length)
    end
end

netVarManager = NetVarManager.nilValue;
-- Called when this script starts up
function BeginPlay()
    SwitchState(State.BEGIN_PLAY)
    --netVarManager = NetVarManager.Get();
end

function Debug_MoveBall() 
end

function Delegate_BasicTimerFinished()
    if (stateMachineOnEnters[currentState].nextState) then
        SwitchState(stateMachineOnEnters[currentState].nextState)
    end
end

function Delegate_OnTimerFinished(): ()
	log("Delegate_OnTimerFinished")
	Invoke_PauseTimer()
    SwitchState(State.GAME_EXIT)
end

function Delegate_CheckWhoHitEndTrigger(pawnID: number): ()
    local team = VRPawn.GetTeamIndexByID(pawnID)
    if (team == 0) then
        Invoke_EnableBlueGoal()
    end
end

function Delegate_OnTimerCountdownFinished(): ()
    log("OnTimerCountdownFinished")
    if (countdownFinishedDirections[currentState]) then
        log("SwitchState to " .. countdownFinishedDirections[currentState])
        SwitchState(countdownFinishedDirections[currentState])
    end
end

function Delegate_OnTeamScored(goalInfo: FGoalInfo): ()
    --if (currentState == State.RUNNING) then
        SwitchState(State.GAME_EXIT)
    --end
end

function Delegate_PlayerJoinedTeam(): ()
end

function Delegate_PlayerLeftTeam(): ()
    log("player left team... run check to see if either team is empty to end the game")
    if (currentState == State.RUNNING) then
        if ((runnerTeamChanger.currentTeamSize == 0) or (killerTeamChanger.currentTeamSize == 0)) then
            SwitchState(State.GAME_EXIT)
        end
    elseif ((runnerTeamChanger.currentTeamSize == 0) and (killerTeamChanger.currentTeamSize == 0)) then
        Invoke_ResetGameComponents()
    end
end

function Delegate_OnStartGameButtonPress(): ()
    if currentState == 1 then
        SwitchState(State.GAME_BEGIN)
    end
end