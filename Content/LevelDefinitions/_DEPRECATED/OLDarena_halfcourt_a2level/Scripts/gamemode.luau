-- External Definitions, Please do not touch
-- =========================================================================
function Invoke_GameStartTimer(): () end
function Invoke_PauseTimer(): () end
function Invoke_ResetTimer(): () end
function Invoke_StartBasicTimer(number: number): () end
function Invoke_SetMaxTime(number: number): () end
function Invoke_LuaStartCountdown(number: number): () end
function Invoke_LuaSkipCountdown(): () end
function Invoke_LuaStartCountup(): () end
function Invoke_LuaStopCountup(): () end
function Invoke_LuaSetGameBegun(boolean): () end

function Invoke_IncrementScore(goalInfo: FGoalInfo): () end
function Invoke_ResetScore(): () end
function Invoke_EnableGoalEffects(): () end
function Invoke_DisableGoalEffects(): () end
function Invoke_OpenForceFieldF() : () end
function Invoke_CloseForceFieldF() : () end
function Invoke_OpenPracticeForceField() : () end
function Invoke_ClosePracticeForceField() : () end

function Invoke_UpdateGameStateManager(number: UInt8Value): () end

function Invoke_ApplyBlueSideDebuff(): () end
function Invoke_ApplyRedSideDebuff(): () end
function Invoke_RemoveDebuffs(): () end
function Invoke_ShowDebuffVolume(): () end

function Invoke_SpawnBall(): () end
function Invoke_SmoothResetBall(): () end

function Invoke_HideCenterDiscCylinder(): () end
function Invoke_ShowCenterDiscCylinder(): () end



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

	GAME_START_COUNTDOWN = 4,

	RUNNING = 5, -- Running

	TEAM_SCORED_ENTER = 6, -- Team has scored, Wait

	TEAM_SCORED = 7, -- Team has scored, Wait

	NEXT_POINT_COUNTDOWN = 8, -- Game is waiting to start

	TIMER_ENDED = 9, -- Game is over, Wait

	GAME_EXIT = 10, -- Game is over, Wait

	OVERTIME_ENTER = 11,
	OVERTIME_COUNTDOWN = 12,
	OVERTIME_RUNNING = 13,
	BEGIN_PLAY = 14, -- Server just started up, Wait 20 seconds before starting the game

	PRACTICE_START = 15,
	PRACTICE_ON_SCORED = 16,
	PRACTICE_FLING_BALL = 17,
    PRACTICE_RUNNING = 18,
    PRACTICE_ON_PASS_CAUGHT = 19,

	-- OVERTIME_PREP_TIME = 11
}

StateNames = {
	[State.NOT_RUNNING] = "NOT_RUNNING",
	[State.WAITING_TO_START] = "WAITING_TO_START",
	[State.GAME_BEGIN_ENTER] = "GAME_BEGIN_ENTER",
	[State.GAME_BEGIN] = "GAME_BEGIN",
	[State.GAME_START_COUNTDOWN] = "GAME_START_COUNTDOWN",
	[State.RUNNING] = "RUNNING",
	[State.TEAM_SCORED_ENTER] = "TEAM_SCORED_ENTER",
	[State.TEAM_SCORED] = "TEAM_SCORED",
	[State.NEXT_POINT_COUNTDOWN] = "NEXT_POINT_COUNTDOWN",
	[State.TIMER_ENDED] = "TIMER_ENDED",
	[State.GAME_EXIT] = "GAME_EXIT",
	[State.OVERTIME_ENTER] = "OVERTIME_ENTER",
	[State.OVERTIME_COUNTDOWN] = "OVERTIME_COUNTDOWN",
	[State.OVERTIME_RUNNING] = "OVERTIME_RUNNING",
	[State.BEGIN_PLAY] = "BEGIN_PLAY",
	[State.PRACTICE_START] = "PRACTICE_START",
	[State.PRACTICE_ON_SCORED] = "PRACTICE_ON_SCORED",
	[State.PRACTICE_FLING_BALL] = "PRACTICE_FLING_BALL",
    [State.PRACTICE_RUNNING] = "PRACTICE_RUNNING",
    [State.PRACTICE_ON_PASS_CAUGHT] = "PRACTICE_ON_PASS_CAUGHT",
}

currentState = State.NOT_RUNNING

MAX_OVERTIME_COUNT = 2
currentOvertimeCount = 0

hasShotDiscWaitingForCountdown = false

function Delegate_OnTimerFinished(): ()
	log("Delegate_OnTimerFinished")
    -- overtime logic
    if (currentState == State.RUNNING) then
        local team1 = primaryScoreboard:getTeamPoints(0)
        local team2 = primaryScoreboard:getTeamPoints(1)
        if team1 == team2 then
            SwitchState(State.OVERTIME_RUNNING)
            return
        end
    end
    --
	Invoke_PauseTimer()
    log("DisableGoalEffects")
	Invoke_DisableGoalEffects()
    SwitchState(State.GAME_EXIT)
end

countdownFinishedDirections = {
	[State.GAME_START_COUNTDOWN] = State.RUNNING,
	[State.NEXT_POINT_COUNTDOWN] = State.RUNNING,
	[State.OVERTIME_COUNTDOWN] = State.OVERTIME_RUNNING,
}





----
function Debug_SetTimer10Minutes(): ()
	Invoke_SetMaxTime(600000)
end
function Debug_SetTimer1Minutes(): ()
	Invoke_SetMaxTime(60000)
end
function Debug_SetTimer15Seconds(): ()
	Invoke_SetMaxTime(15000)
end

function Debug_OnGameStart(): ()
	OnGameStart()
end
function OnGameStart()
    SwitchState(State.GAME_START_COUNTDOWN)
end



function Delegate_OnBallHitsStartTrigger()
    if currentState == State.WAITING_TO_START then 
        Invoke_SmoothResetBall()
        primaryBall:freeze(true)
        SwitchState(State.GAME_BEGIN_ENTER)
    end
end

stateMachineOnEnters = {
	[State.NOT_RUNNING] = nil,
	[State.RUNNING] = {
        onEnter = function() 
            Invoke_LuaSetGameBegun(true)
            log("About to EnableGoalEffects in State.Running")
            Invoke_EnableGoalEffects()
            Invoke_RemoveDebuffs()
        end,
    },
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
            Invoke_ResetTimer()
            Invoke_PauseTimer()
            Invoke_SetMaxTime(props.matchLengthSeconds * 1000)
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
            Invoke_LuaSetGameBegun(false)
            Invoke_ShowCenterDiscCylinder()
            --Invoke_PauseTimer()
            if primaryBall ~= nil then
                primaryBall:unFreeze(true)
            end
        end
	},
	[State.GAME_BEGIN_ENTER] = {
        onEnter = function()
            currentOvertimeCount = 0
        end,
		nextState = State.GAME_BEGIN,
        basicTimerLength = 3
        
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
            if primaryBall ~= nil then
                primaryBall:addSmoothOffset(Vec3(0,0,-90))
                primaryBall:addSpin(50)
            end
        end,
		nextState = State.GAME_START_COUNTDOWN,
        basicTimerLength = 1
	},
    [State.GAME_START_COUNTDOWN] = {
        onEnter = function()
			Invoke_ResetScore()
            Invoke_LuaStartCountdown(15000)
        end,
    },
    [State.NEXT_POINT_COUNTDOWN] = {
        onEnter = function() 
            if primarySpawner == nil then
                --log("spawner is nil")
            else
                primaryBall = primarySpawner.getSpawnedBall(primarySpawner)
                if primaryBall == nil then
                    --log("now ball is nil")
                end
            end
            Invoke_LuaStartCountdown(15000)
            if primaryBall ~= nil then
                primaryBall:unFreeze(false)
                primaryBall:setVelocity(Vec3(-1,1,-1))
            end
        end,
    },
	[State.TEAM_SCORED_ENTER] = {
		onEnter = function()
            --Invoke_PauseTimer()
            Invoke_DisableGoalEffects()
			Invoke_StartBasicTimer(1)
		end,
		nextState = State.TEAM_SCORED,
        basicTimerLength = 1
	},
	[State.TEAM_SCORED] = {
        onEnter = function()
            Invoke_StartBasicTimer(1)
		end,
		nextState = State.NEXT_POINT_COUNTDOWN,
        basicTimerLength = 5
	},
	[State.TIMER_ENDED] = {
		onEnter = function()
		end,
		nextState = State.GAME_EXIT,
        basicTimerLength = 3
	},
    [State.OVERTIME_ENTER] = {
        onEnter = function()
	        Invoke_DisableGoalEffects()
            Invoke_ResetTimer()
            Invoke_SetMaxTime(0)
            Invoke_PauseTimer()
        end,
		nextState = State.OVERTIME_COUNTDOWN,
        basicTimerLength = 10
	},
    [State.OVERTIME_COUNTDOWN] = {
        onEnter = function() 
            Invoke_LuaStartCountdown(15000)
        end
	},
    [State.OVERTIME_RUNNING] = {
        onEnter = function()
            Invoke_EnableGoalEffects()
            Invoke_SetMaxTime(0)
            Invoke_LuaStartCountdown(0)
            Invoke_LuaStartCountup()
        end
	},

    [State.GAME_EXIT] = {
        onEnter = function()
            Invoke_LuaSetGameBegun(false)
            Invoke_DisableGoalEffects()
            Invoke_RemoveDebuffs()
            --Invoke_ShowCenterDiscCylinder()
            Invoke_PauseTimer()
			-- Invoke_OpenForceFieldA()
        end,
		nextState = State.BEGIN_PLAY,
        basicTimerLength = 5
	},  		
    [State.PRACTICE_START] = {
        onEnter = function()
            Invoke_ResetTimer()
            Invoke_ResetScore()
            Invoke_SetMaxTime(0)
            Invoke_EnableGoalEffects()
            Invoke_LuaStartCountup()
        end,
        nextState = State.PRACTICE_RUNNING,
        basicTimerLength = 1
	},		
    [State.PRACTICE_ON_SCORED] = {
        onEnter = function()
        end,
		nextState = State.PRACTICE_FLING_BALL,
        basicTimerLength = 1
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
}

function SwitchState(state: number)
    Invoke_UpdateGameStateManager(state)
    currentState = state
    log("Switching to state: " .. StateNames[state])
    stateMachineOnEnters[currentState].onEnter()
    local length = stateMachineOnEnters[currentState].basicTimerLength
    if length ~= nil then
        Invoke_StartBasicTimer(length)
    end
end

-- Called when this script starts up
function BeginPlay()
	--log("Begining Play!")
	--log("primaryScoreboard is " .. primaryScoreboard:getTeamPoints(1))
    log("beginplay disablegoaleffects")
    Invoke_DisableGoalEffects()
    SwitchState(State.BEGIN_PLAY)
    --netVarManager = NetVarManager.Get();
end


function Delegate_OnBallHitsMidfieldTrigger()
    if(currentState == State.NEXT_POINT_COUNTDOWN) then 
        Invoke_LuaSkipCountdown()
        SwitchState(State.RUNNING)
    end
end

function Debug_MoveBall() 
end

function Delegate_BasicTimerFinished()
    if primarySpawner == nil then
        --log("spawner is nil")
    else
        primaryBall = primarySpawner.getSpawnedBall(primarySpawner)
        if primaryBall == nil then
            --log("now ball is nil")
        end
    end
    if hasShotDiscWaitingForCountdown then 
        if primaryBall ~= nil then
            primaryBall:unFreeze(true);
        end
        hasShotDiscWaitingForCountdown = false;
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
	log("Countdown timer finished at " .. StateNames[currentState])
    if currentState == State.GAME_START_COUNTDOWN then
        log("TimerCountdownFinished and we are in Game_Start_Countdown")
        local randomX = math.random(0, 2*math.pi)
        log("local randomX = math.random(0, 2*math.pi)")
        local randomY = math.random(0, 2*math.pi)
        log("local randomY = math.random(0, 2*math.pi)")
        local b = math.tan(math.rad(15))
        log("local b = math.tan(math.rad(15))")
        local randomVector = Vec3(math.cos(randomX), math.sin(randomY),0)
        log("local randomVector = Vec3(math.cos(randomX), math.sin(randomY),0)")
        local z = Vec3(0,0,1)
        log("local z = Vec3(0,0,1)")
        randomVector = randomVector * b
        log("randomVector = randomVector * b")
        randomVector = randomVector + z
        log("randomVector = randomVector + z")
        --randomVector:normalize(1)
        log("--randomVector:normalize(1)")
        local randomVelocity = randomVector * 3500
        log("local randomVelocity = randomVector * 3500")
        if primaryBall ~= nil then
            primaryBall:setVelocity(randomVelocity)
        end
        hasShotDiscWaitingForCountdown = true
        log("hasShotDiscWaitingForCountdown = true")
        Invoke_HideCenterDiscCylinder()
        log("Invoke_HideCenterDiscCylinder()")
        Invoke_StartBasicTimer(1)
        log("Invoke_StartBasicTimer(1)")
    end
    if (countdownFinishedDirections[currentState]) then
        log("SwitchState to " .. countdownFinishedDirections[currentState])
        SwitchState(countdownFinishedDirections[currentState])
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
    local teamNum = goalInfo.scoringTeam
    if currentState == State.PRACTICE_RUNNING then
        Invoke_IncrementScore(goalInfo)
        --SwitchState(State.PRACTICE_ON_SCORED)
    elseif currentState == State.RUNNING then
        if teamNum == 1 then 
            Invoke_ApplyBlueSideDebuff()
            Invoke_ShowDebuffVolume()
        end
        if teamNum == 0 then 
            Invoke_ApplyRedSideDebuff()
            Invoke_ShowDebuffVolume()
        end
        local team1 = primaryScoreboard:getTeamPoints(0)
        local team2 = primaryScoreboard:getTeamPoints(1)
        Invoke_IncrementScore(goalInfo)
        if primaryBall ~= nil then
            primaryBall:freeze(true)
            primaryBall:setVelocity(primaryBall:getVelocity() / 10)
        end
        if (teamNum == 0 and (team1 + goalInfo.goalPoints >= team2 + props.mercyWinDifference)) or (teamNum == 1 and (team2 + goalInfo.goalPoints >= team1 + props.mercyWinDifference)) then
            SwitchState(State.GAME_EXIT)
            return
        end

        SwitchState(State.TEAM_SCORED_ENTER)
    elseif currentState == State.OVERTIME_RUNNING then
        if primaryBall ~= nil then
            primaryBall:freeze(true)
        end
        Invoke_LuaStopCountup()
        Invoke_IncrementScore(goalInfo)
        SwitchState(State.GAME_EXIT)
    else 
		--log("Scored a goal when there is no match running")
    end
end

function Delegate_TogglePracticeMode(): ()
    if currentState == State.PRACTICE_RUNNING or currentState == State.PRACTICE_START or currentState == State.PRACTICE_ON_SCORED or currentState == State.PRACTICE_FLING_BALL then
        Invoke_LuaStopCountup()
        --Invoke_OpenForceFieldA()
        SwitchState(State.GAME_EXIT)
        --log("EXITED PRACTICE MODE")
    else
        SwitchState(State.PRACTICE_START)
        --log("BEGIN PRACTICE MODE")
    end
end

function Delegate_OnEndGameButtonPress(): ()
    SwitchState(State.GAME_EXIT)
end
