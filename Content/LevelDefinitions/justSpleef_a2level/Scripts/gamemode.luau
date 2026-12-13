-- External Definitions, Please do not touch
-- =========================================================================
local GameScore: ScoreComponent = nil
local GameTimer: GameTimeComponent = nil
local GameStateManager: GameStateManagerComponent = nil
local BasicTimer: TimerComponent = nil
local BlueTeam: TeamChangeComponent = nil
local RedTeam: TeamChangeComponent = nil
local SpleefBlocker: PhysicalComponent = nil
local TeamChangeBlocker1: PhysicalComponent = nil
local TeamChangeBlocker2: PhysicalComponent = nil
local TeamChangeBlocker3: PhysicalComponent = nil
local TeamChangeBlocker4: PhysicalComponent = nil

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
    OVERTIME_COUNTDOWN = 12,
	OVERTIME_RUNNING = 13,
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
    [State.TEAM_SCORED_ENTER] = State.GAME_EXIT,
    [State.OVERTIME_COUNTDOWN] = State.OVERTIME_RUNNING
}

currentState = State.NOT_RUNNING
MAX_OVERTIME_COUNT = 2
currentOvertimeCount = 0
usingForcefield = "F"
trapDoorsActive = false

----


function EnableSpleefFloorBlocker(): ()
    SpleefBlocker:showLua()
    SpleefBlocker:setDefaultCollision()
end

function DisableSpleefFloorBlocker(): ()
    SpleefBlocker:hideLua()
    SpleefBlocker:disableCollisionLua()
end

function EnableTeamChangeBlockers(): ()
    TeamChangeBlocker1:showLua()
    TeamChangeBlocker1:setDefaultCollision()
    TeamChangeBlocker2:showLua()
    TeamChangeBlocker2:setDefaultCollision()
    TeamChangeBlocker3:showLua()
    TeamChangeBlocker3:setDefaultCollision()
    TeamChangeBlocker4:showLua()
    TeamChangeBlocker4:setDefaultCollision()
end

function DisableTeamChangeBlockers(): ()
    TeamChangeBlocker1:hideLua()
    TeamChangeBlocker1:disableCollisionLua()
    TeamChangeBlocker2:hideLua()
    TeamChangeBlocker2:disableCollisionLua()
    TeamChangeBlocker3:hideLua()
    TeamChangeBlocker3:disableCollisionLua()
    TeamChangeBlocker4:hideLua()
    TeamChangeBlocker4:disableCollisionLua()
end

stateMachineOnEnters = {
	[State.NOT_RUNNING] = nil,
    [State.BEGIN_PLAY] = {
        onEnter = function() 
        end,
        nextState = State.WAITING_TO_START,
        basicTimerLength = 5
    },
	[State.WAITING_TO_START] = {
        onEnter = function()
            EnableSpleefFloorBlocker()
            DisableTeamChangeBlockers()
            GameTimer:pauseTimer()
            GameTimer:setRoundTime(0)
            GameTimer:resetTimer()
        end,
	},
	[State.GAME_BEGIN] = {
        onEnter = function()
        end,
	},
    [State.RUNNING] = {
        onEnter = function()
        end,
    },
    [State.OVERTIME_COUNTDOWN] = {
        onEnter = function()
            Gamemode:startGame()
            GameTimer:resetTimer()
            GameTimer:pauseTimer()
            GameTimer:setRoundTime(0)
            GameTimer:startTimerWithCountdown(15000)
            GameTimer:setClockBounce(true)
        end
	},
    [State.OVERTIME_RUNNING] = {
        onEnter = function()
            DisableSpleefFloorBlocker()
            EnableTeamChangeBlockers()
        end
	},
	[State.TEAM_SCORED_ENTER] = {
		onEnter = function()
            GameTimer:startCountdown(5000)
		end,
	},
	[State.TEAM_SCORED] = {
        onEnter = function()
		end,
		nextState = State.NEXT_POINT_COUNTDOWN,
        basicTimerLength = 5
	},	
    [State.PRACTICE_START] = {
        onEnter = function()
            GameTimer:resetTimer()
            GameTimer:setRoundTime(0)
            GameTimer:setClockBounce(true)
            GameTimer:startTimer()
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
            GameTimer:luaSetGameBegun(false)
            GameTimer:pauseTimer()
            GameTimer:setRoundTime(0)
            Gamemode:StopGame()
            GameTimer:resetTimer()
        end,
		nextState = State.WAITING_TO_START,
        basicTimerLength = 5
	},  	
}

function SwitchState(state: number)
    log("Switching to state" .. state)
    GameStateManager:updateGameState(state)
    currentState = state
    stateMachineOnEnters[currentState].onEnter()
    local length = stateMachineOnEnters[currentState].basicTimerLength
    if length ~= nil then
        BasicTimer:start(length)
    end
end

function Debug_MoveBall() 
end

function BasicTimerFinished()
    if (stateMachineOnEnters[currentState].nextState) then
        SwitchState(stateMachineOnEnters[currentState].nextState)
    end
end


function OnTimerCountdownFinished(): ()
    if ((BlueTeam:getTeamSize() == 0) and (RedTeam:getTeamSize() == 0)) then
        if (currentState == State.OVERTIME_COUNTDOWN) then
            SwitchState(State.WAITING_TO_START)
            return
        end
        SwitchState(State.GAME_EXIT)
    elseif (countdownFinishedDirections[currentState]) then
        SwitchState(countdownFinishedDirections[currentState])
    end
end

function PlayerJoinedTeam(): ()
    if (currentState == State.WAITING_TO_START) then
        SwitchState(State.OVERTIME_COUNTDOWN)
    end
end

function PlayerLeftTeam(teamSize: number, teamIndex: number): ()
    if (currentState == State.RUNNING or currentState == State.OVERTIME_RUNNING) then
        if (teamSize == 0) then
            if (teamIndex == 0) then
                local goalInfo = GoalInfo.new({
                    scoringTeam = 1,
	                velocity = Vector.new(0, 0, 0),
	                distance = 0,
	                goalPosition = Vector.new(0,0,0),
	                playerScored = "Killers",
	                goalPoints = 1,
	                bounces = 0,
	                passes = 0,
	                playerScoredTeam = 1,
	                timestamp = 0,
                });
                GameScore:incrementScore(goalInfo)
            elseif (teamIndex == 1) then
                local goalInfo = GoalInfo.new({
                    scoringTeam = 0,
	                velocity = Vector.new(0, 0, 0),
	                distance = 0,
	                goalPosition = Vector.new(0,0,0),
	                playerScored = "Runners",
	                goalPoints = 1,
	                bounces = 0,
	                passes = 0,
	                playerScoredTeam = 0,
	                timestamp = 0,
                });
                GameScore:incrementScore(goalInfo)
            end
            SwitchState(State.GAME_EXIT)
        end
    elseif ((teamIndex == 0 and teamSize == 0 and RedTeam:getTeamSize() == 0) or (teamIndex == 1 and teamSize == 0 and BlueTeam:getTeamSize() == 0)) then
        GameTimer:skipCountdown()
    end
end

function BeginPlay()
	BasicTimer.finished.Listen(BasicTimerFinished)
	GameTimer.onCountdownEnd.Listen(OnTimerCountdownFinished)
	RedTeam.teamSizeDecreased.Listen(PlayerLeftTeam)
	BlueTeam.teamSizeDecreased.Listen(PlayerLeftTeam)
    RedTeam.teamSizeIncreased.Listen(PlayerJoinedTeam)
	BlueTeam.teamSizeIncreased.Listen(PlayerJoinedTeam)
    SwitchState(State.BEGIN_PLAY)
end