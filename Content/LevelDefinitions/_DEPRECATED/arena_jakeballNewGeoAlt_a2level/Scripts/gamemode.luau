-- External Definitions, Please do not touch
-- =========================================================================
local CenterDiscCylinder: PhysicalComponent = nil
local primaryBall: DiscEntity = nil
local primarySpawner: BallSpawnerComponent = nil

local GameScore: ScoreComponent = nil

local GameTimer: GameTimeComponent = nil

local MidfieldDiscPhysical: PhysicalComponent = nil
local MidfieldToggleable: ToggleableComponent = nil

local MidfieldDiscPhysical2: PhysicalComponent = nil
local MidfieldToggleable2: ToggleableComponent = nil

local RedGoalToggleable: ToggleableComponent = nil
local BlueGoalToggleable: ToggleableComponent = nil

local RedGoal: GoalComponent = nil
local BlueGoal: GoalComponent = nil

local GameStateManager: GameStateManagerComponent = nil

local BlueCooldownVolume: ToggleableComponent = nil
local RedCooldownVolume: ToggleableComponent = nil

local BasicTimer: TimerComponent = nil

local BoostBuffToggleable: ToggleableComponent = nil


function RemoveDebuffs()
	MidfieldDiscPhysical:hideLua()
	MidfieldToggleable:luaDisable()
	MidfieldDiscPhysical2:hideLua()
	MidfieldToggleable2:luaDisable()

	RedCooldownVolume:luaDisable()
	BlueCooldownVolume:luaDisable()
end

function ShowDebuffVolume()
	MidfieldDiscPhysical:showLua()
	MidfieldToggleable:luaEnable()
end

function ShowDebuffVolume2()
	MidfieldDiscPhysical2:showLua()
	MidfieldToggleable2:luaEnable()
end



function EnableGoalEffects()
	RedGoalToggleable:luaEnable()
	BlueGoalToggleable:luaEnable()
end

function DisableGoalEffects()
	RedGoalToggleable:luaDisable()
	BlueGoalToggleable:luaDisable()
end



function ApplyBlueSideDebuff()
	BlueCooldownVolume:luaEnable()
end
function ApplyRedSideDebuff()
	RedCooldownVolume:luaEnable()
end

isBallGrounded = false
waitForBallGrounded = false
team1points = 0
team2points = 0
props = {
	matchLengthSeconds = 0,
	mercyWinDifference = 12,
	overtimeLengthSeconds = 0,
	__call = function()
		return 15
	end,
}

log()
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



function OnTimerFinished(): ()
	log("OnTimerFinished")
	-- logic for "keep the ball up" functionality
	-- make sure we handle all states of the game when the timer could end
	if currentState == State.RUNNING or currentState == State.TEAM_SCORED 
	or currentState == State.TEAM_SCORED_ENTER or currentState == State.NEXT_POINT_COUNTDOWN 
	then
		if team1points == team2points then
			if (currentState == State.TEAM_SCORED or currentState == State.TEAM_SCORED_ENTER) then
				SwitchState(State.OVERTIME_COUNTDOWN)
				return
			end
			SwitchState(State.OVERTIME_RUNNING)
			return
		end

		if not isBallGrounded then
			-- this is to keep the timer at 0 during this wait
			GameTimer:luaSetRoundTime(0)
			waitForBallGrounded = true
			primarySpawner:beginListeningForBallGrounded()
			return
		end
    end

	-- if we are somehow in this function and the we are in overtime (and the points are still equal) do nothing
    if ((currentState == State.OVERTIME_RUNNING) and (team1points == team2points)) then
        return
	end
	--
	GameTimer:pauseTimer()
	log("DisableGoalEffects OnTimerFinished, about to exit")
	DisableGoalEffects()
	SwitchState(State.GAME_EXIT)
end



countdownFinishedDirections = {
	[State.GAME_START_COUNTDOWN] = State.RUNNING,
	[State.NEXT_POINT_COUNTDOWN] = State.RUNNING,
	[State.OVERTIME_COUNTDOWN] = State.OVERTIME_RUNNING,
}

----
-- function Debug_SetTimer10Minutes(): ()
-- 	Invoke_SetMaxTime(600000)
-- end
-- function Debug_SetTimer1Minutes(): ()
-- 	Invoke_SetMaxTime(60000)
-- end
-- function Debug_SetTimer15Seconds(): ()
-- 	Invoke_SetMaxTime(15000)
-- end

function Debug_OnGameStart(): ()
	OnGameStart()
end
function OnGameStart()
	SwitchState(State.GAME_START_COUNTDOWN)


end

function OnBallHitsStartTrigger()
	if currentState == State.WAITING_TO_START then
		primarySpawner:smoothResetBall()
		primaryBall:freeze(true)
		SwitchState(State.GAME_BEGIN_ENTER)
	end
end

stateMachineOnEnters = {
	[State.NOT_RUNNING] = nil,
	[State.RUNNING] = {
        onEnter = function()
			BoostBuffToggleable:luaDisable()
            GameTimer:luaSetGameBegun(true)
            log("About to EnableGoalEffects in State.Running")
            EnableGoalEffects()
            RemoveDebuffs()
        end,
    },
    [State.BEGIN_PLAY] = {
        onEnter = function() 
            if primarySpawner == nil then
                --log("spawner is nil")
            else
                primaryBall = primarySpawner:getSpawnedBall()
                if primaryBall == nil then
                    --log("now ball is nil")
                end
            end
            log(GameTimer)
            
            team1points = 0
            team2points = 0
            
            GameTimer:resetTimer()

            GameTimer:pauseTimer()
            			
			GameTimer:luaSetRoundTime(props.matchLengthSeconds * 1000)
			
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
				primaryBall = primarySpawner:getSpawnedBall()
				if primaryBall == nil then
					--log("now ball is nil")
				end
			end
			GameTimer:luaSetGameBegun(false)

			log(CenterDiscCylinder)
			CenterDiscCylinder:showLua()

			if primaryBall ~= nil then
				primaryBall:unFreeze(true)
			end
		end,
	},
	[State.GAME_BEGIN_ENTER] = {
		onEnter = function()
			currentOvertimeCount = 0
			Gamemode:startGame()
		end,
		nextState = State.GAME_BEGIN,
		basicTimerLength = 3,
	},
	[State.GAME_BEGIN] = {
		onEnter = function()
			if primarySpawner == nil then
				--log("spawner is nil")
			else
				primaryBall = primarySpawner:getSpawnedBall()
				if primaryBall == nil then
					--log("now ball is nil")
				end
			end
			if primaryBall ~= nil then
				primaryBall:addSmoothOffset(Vector.new(0, 0, -90))
				--primaryBall:addSpin(50)
			end
		end,
		nextState = State.GAME_START_COUNTDOWN,
		basicTimerLength = 1,
	},
    [State.GAME_START_COUNTDOWN] = {
        onEnter = function()
            GameScore:resetScore()

            GameTimer:luaStartCountdown(15000)
        end,
    },
    [State.NEXT_POINT_COUNTDOWN] = {
        onEnter = function()
            GameTimer:luaStartCountdown(15000)
        end,
    },
	[State.TEAM_SCORED_ENTER] = {
		onEnter = function()
            -- RedTimer:pauseTimer()
			-- GameTimer:pauseTimer()
            DisableGoalEffects()
			-- BasicTimer:start(1)
		end,
		nextState = State.TEAM_SCORED,
        basicTimerLength = 4
	},
	[State.TEAM_SCORED] = {
        onEnter = function()
            if primarySpawner == nil then
                --log("spawner is nil")
            else
                primaryBall = primarySpawner:getSpawnedBall()
                if primaryBall == nil then
                    --log("now ball is nil")
                end
            end
            if primaryBall ~= nil then
                primaryBall:unFreeze(true)
            end
		end,
		nextState = State.NEXT_POINT_COUNTDOWN,
        basicTimerLength = 1
	},
	[State.TIMER_ENDED] = {
		onEnter = function() end,
		nextState = State.GAME_EXIT,
		basicTimerLength = 3,
	},
    [State.OVERTIME_ENTER] = {
        onEnter = function()
			DisableGoalEffects()
        end,
		nextState = State.OVERTIME_COUNTDOWN,
        basicTimerLength = 4
	},
    [State.OVERTIME_COUNTDOWN] = {
        onEnter = function() 
            if primarySpawner == nil then
                --log("spawner is nil")
            else
                primaryBall = primarySpawner:getSpawnedBall()
                if primaryBall == nil then
                    --log("now ball is nil")
                end
            end
            if primaryBall ~= nil then
                primaryBall:unFreeze(true)
            end
            GameTimer:luaStartCountdown(15000)
        end
	},
    [State.OVERTIME_RUNNING] = {
        onEnter = function()
            EnableGoalEffects()
            RemoveDebuffs()
            if primarySpawner == nil then
                --log("spawner is nil")
            else
                primaryBall = primarySpawner:getSpawnedBall()
                if primaryBall == nil then
                    --log("now ball is nil")
                end
            end
            if primaryBall ~= nil then
                primaryBall:unFreeze(true)
            end
            GameTimer:luaStartCountup()
        end
	},

	[State.GAME_EXIT] = {
		onEnter = function()
			if primarySpawner == nil then
                --log("spawner is nil")
            else
                primaryBall = primarySpawner:getSpawnedBall()
                if primaryBall == nil then
                    --log("now ball is nil")
                end
            end
            if primaryBall ~= nil then
                primaryBall:unFreeze(true)
            end
            isBallGrounded = false
            
			GameTimer:luaSetGameBegun(false)

			DisableGoalEffects()
			RemoveDebuffs()
			--Invoke_ShowCenterDiscCylinder()
			GameTimer:pauseTimer()
			-- Invoke_OpenForceFieldA()
		end,
		nextState = State.BEGIN_PLAY,
        basicTimerLength = 2
	},  		
    [State.PRACTICE_START] = {
        onEnter = function()
            GameTimer:resetTimer()
           			
            GameScore:resetScore()
            
            GameTimer:luaSetRoundTime(0)
            
			GameTimer:luaStartCountup()
        end,
        nextState = State.PRACTICE_RUNNING,
        basicTimerLength = 1
	},		
    [State.PRACTICE_ON_SCORED] = {
        onEnter = function()
        end,
		nextState = State.PRACTICE_FLING_BALL,
		basicTimerLength = 1,
	},
	[State.PRACTICE_FLING_BALL] = {
		onEnter = function() end,
		nextState = State.PRACTICE_RUNNING,
		basicTimerLength = 5,
	},
	[State.PRACTICE_RUNNING] = {
		onEnter = function() end,
	},
	[State.PRACTICE_ON_PASS_CAUGHT] = {
		onEnter = function() end,
	},
}

function SwitchState(state: number)
	GameStateManager:updateGameState(state)
	currentState = state
	log("Switching to state: " .. StateNames[state])
	stateMachineOnEnters[currentState].onEnter()
	local length = stateMachineOnEnters[currentState].basicTimerLength
	if length ~= nil then
		log("Finished Switching to state, Starting basic timer: " .. length)
		BasicTimer:start(length)
	end
end


function OnBallHitsMidfieldTrigger()
	if currentState == State.NEXT_POINT_COUNTDOWN then
		GameTimer:luaSkipCountdown()
	elseif (currentState == State.OVERTIME_COUNTDOWN) then
		GameTimer:luaSkipCountdown()
    end
end




function Debug_MoveBall() end

function BallNowGrounded()
	log("ballisnow grounded luau")
	isBallGrounded = true
	if waitForBallGrounded then
		log("we were waiting for ballgrounded, not go to on timer finished again")
		waitForBallGrounded = false
		if (primarySpawner ~= nil) then
			primarySpawner:stopListeningForBallGrounded()
		end
		OnTimerFinished()
	else
		log("ball was sending grounded events, but we weren't waiting for the ball to be grounded in luau, so we manually set listen to false")
		log("how did we get here?")
		if (primarySpawner ~= nil) then
			primarySpawner:stopListeningForBallGrounded()
		end
	end
end



function BasicTimerFinished()
	log("Basic Timer Finished")
	if primarySpawner == nil then
		--log("spawner is nil")
	else
		primaryBall = primarySpawner:getSpawnedBall()
		if primaryBall == nil then
			--log("now ball is nil")
		end
	end
	if hasShotDiscWaitingForCountdown then
        hasShotDiscWaitingForCountdown = false;
	end
	--log("Basic timer finished at: " .. StateNames[currentState])
	if stateMachineOnEnters[currentState].nextState then
		SwitchState(stateMachineOnEnters[currentState].nextState)
	end
end



function OnTimerCountdownFinished(): ()
	if primarySpawner == nil then
		--log("spawner is nil")
	else
		primaryBall = primarySpawner:getSpawnedBall()
		if primaryBall == nil then
			--log("now ball is nil")
		end
	end
	log("Countdown timer finished at " .. StateNames[currentState])
	if currentState == State.GAME_START_COUNTDOWN then
        primaryBall:unFreeze(true);
		--log("TimerCountdownFinished and we are in Game_Start_Countdown")
		local randomX = math.random(0, 2 * math.pi)
		--log("local randomX = math.random(0, 2*math.pi)")
		local randomY = math.random(0, 2 * math.pi)
		--log("local randomY = math.random(0, 2*math.pi)")
		local b = math.tan(math.rad(15))
		--log("local b = math.tan(math.rad(15))")
		local randomVector = Vector.new(math.cos(randomX), math.sin(randomY), 0)
		--log("local randomVector = Vec3(math.cos(randomX), math.sin(randomY),0)")
		local z = Vector.new(0, 0, 1)
		--log("local z = Vec3(0,0,1)")
		randomVector = randomVector * b
		--log("randomVector = randomVector * b")
		randomVector = randomVector + z
		--log("randomVector = randomVector + z")
		--randomVector:normalize(1)
		--log("--randomVector:normalize(1)")
		local randomVelocity = randomVector * 3500
		--log("local randomVelocity = randomVector * 3500")
		if primaryBall ~= nil then
			primaryBall:setVelocity(randomVelocity)
		end
		hasShotDiscWaitingForCountdown = true
		--log("hasShotDiscWaitingForCountdown = true")

		CenterDiscCylinder:hideLua()

		--log("CenterDiscCylinder:hideLua()")
		BasicTimer:start(1)
		--log("Invoke_StartBasicTimer(1)")
	end
	if countdownFinishedDirections[currentState] then
		log("SwitchState to " .. countdownFinishedDirections[currentState])
		SwitchState(countdownFinishedDirections[currentState])
	end
end


-- ====== Input events ======
function OnTeamScored(goalInfo: GoalInfo): ()
	
    if primarySpawner == nil then
        --log("spawner is nil")
    else
        primaryBall = primarySpawner:getSpawnedBall()
        if primaryBall == nil then
            --log("now ball is nil")
        end
    end

    -- keep track of points in luau so we don't have to request them from netvars every time
    local teamNum = goalInfo.scoringTeam
    if (teamNum == 0) then
        team1points += goalInfo.goalPoints
		Gamemode:setTeamScore(0, team1points)
    elseif (teamNum == 1) then
        team2points += goalInfo.goalPoints
		Gamemode:setTeamScore(1, team2points)
    end



    if currentState == State.PRACTICE_RUNNING then

		-- this actually spawns the boost buff which
		-- just does an IsOverlapping check on all
		-- actors one time
		BoostBuffToggleable:luaEnable()

        GameScore:incrementScore(goalInfo)
        --SwitchState(State.PRACTICE_ON_SCORED)
    elseif currentState == State.RUNNING then

		-- this actually spawns the boost buff which
		-- just does an IsOverlapping check on all
		-- actors one time
		BoostBuffToggleable:luaEnable()

        -- apply debuffs and buffs based on who scored
        if teamNum == 1 then 
            ApplyBlueSideDebuff()
            ShowDebuffVolume()
        end
        if teamNum == 0 then 
            ApplyRedSideDebuff()
            ShowDebuffVolume2()
        end
        -- increment the score on the cpp side
        GameScore:incrementScore(goalInfo)

        -- freeze ball for a very short time
        if primaryBall ~= nil then
            primaryBall:freeze(true)
            primaryBall:setVelocity(Vector.new(0,0,0))
        end

        -- check for mercy rule to instantly end game
        if ((team1points >= team2points + props.mercyWinDifference) or (team2points >= team1points + props.mercyWinDifference)) then
            SwitchState(State.GAME_EXIT)
            return
        end


        if (waitForBallGrounded) then 
            primarySpawner:stopListeningForBallGrounded()
            waitForBallGrounded = false
            isBallGrounded = false
			-- if we were waiting for the ball to be grounded but then we scored
			-- check if we should go into overtime or just end the game
            if (team1points == team2points) then
                SwitchState(State.OVERTIME_ENTER)
                return
			else
				SwitchState(State.GAME_EXIT)
				return
			end
        end

		SwitchState(State.TEAM_SCORED_ENTER)
	elseif currentState == State.OVERTIME_RUNNING then

		-- this actually spawns the boost buff which
		-- just does an IsOverlapping check on all
		-- actors one time
		BoostBuffToggleable:luaEnable()

		if primaryBall ~= nil then
			primaryBall:freeze(true)
		end

		GameTimer:luaStopCountup()

		GameScore:incrementScore(goalInfo)

		SwitchState(State.GAME_EXIT)
	else
		--log("Scored a goal when there is no match running")
	end
end



function Delegate_TogglePracticeMode(): ()
	if
		currentState == State.PRACTICE_RUNNING
		or currentState == State.PRACTICE_START
		or currentState == State.PRACTICE_ON_SCORED
		or currentState == State.PRACTICE_FLING_BALL
	then
		GameTimer:luaStopCountup()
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

-- Called when this script starts up
function BeginPlay()
	log("beginplay disablegoaleffects")
	DisableGoalEffects()
	SwitchState(State.BEGIN_PLAY)

	log(Gamemode)
	Gamemode:setTeamScore(0, 0)
	Gamemode:setTeamScore(1, 0)

	BasicTimer.Finished.Listen(BasicTimerFinished)
	primarySpawner.OnBallGrounded.Listen(BallNowGrounded)
	GameTimer.OnCountdownEnd.Listen(OnTimerCountdownFinished)
	GameTimer.OnTimerStopped.Listen(OnTimerFinished)
	GameTimer.EnterGameState.Listen(SwitchState)
	RedGoal.OnGoalScored.Listen(OnTeamScored)
	BlueGoal.OnGoalScored.Listen(OnTeamScored)
	CenterDiscCylinder.OnTwoWayOverlapByDisc.Listen(OnBallHitsStartTrigger)
	MidfieldDiscPhysical.OnTwoWayOverlapByDisc.Listen(OnBallHitsMidfieldTrigger)
	MidfieldDiscPhysical2.OnTwoWayOverlapByDisc.Listen(OnBallHitsMidfieldTrigger)
	GameStateManager.SkipGameState.Listen(SkipGameStateBasicTimer)
	GameStateManager.ForceBallHitStartTrigger.Listen(OnBallHitsStartTrigger)
end

function SkipGameStateBasicTimer()
	BasicTimer:stopAndResetTimer()
	BasicTimerFinished()
end
