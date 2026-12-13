-- External Definitions, Please do not touch
-- =========================================================================
local RunnerTeamChanger: TeamChangeComponent = nil
local KillerTeamChanger: TeamChangeComponent = nil
local GameScore: ScoreComponent = nil
local GameTimer: GameTimeComponent = nil
local GameStateManager: GameStateManagerComponent = nil
local BasicTimer: TimerComponent = nil
local ResetTrigger: ToggleableComponent = nil
local ResetTriggerTeleporter: DeathrunResetTeleporterComponent = nil
local Forcefield1: PhysicalComponent = nil
local Forcefield2: PhysicalComponent = nil
local KillerForcefield: PhysicalComponent = nil
local TrapTrapDoor: ToggleableComponent = nil
local TrapSpinner: ToggleableComponent = nil
local TrapSpinner2: ToggleableComponent = nil
local TrapGrabHandles: ToggleableComponent = nil
local TrapGrabHandles2: ToggleableComponent = nil
local TrapFallingBlock: ToggleableComponent = nil
local TrapFallingBlock2: ToggleableComponent = nil
local TrapFallingBlock3: ToggleableComponent = nil
local TrapFallingBlock4: ToggleableComponent = nil
local TrapFan: ToggleableComponent = nil
local TrapStickySlime: ToggleableComponent = nil
local TrapStickySlime2: ToggleableComponent = nil
local TrapBunnyHop1: ToggleableComponent = nil
local TrapBunnyHop2: ToggleableComponent = nil
local TrapBunnyHop3: ToggleableComponent = nil
local TrapBunnyHop4: ToggleableComponent = nil
local TrapBunnyHop5: ToggleableComponent = nil
local TrapBunnyHop6: ToggleableComponent = nil
local TrapBunnyHop7: ToggleableComponent = nil
local TrapBunnyHop8: ToggleableComponent = nil
local TrapBunnyHop9: ToggleableComponent = nil
local TrapBunnyHop10: ToggleableComponent = nil
local TrapBunnyHop11: ToggleableComponent = nil
local TrapBunnyHop12: ToggleableComponent = nil
local TrapDoorway: ToggleableComponent = nil
local TrapDoorway2: ToggleableComponent = nil
local TrapBlocker: ToggleableComponent = nil
local SpleefBlocker: ToggleableComponent = nil
local SpinnerBlocker1: ToggleableComponent = nil
local SpinnerBlocker2: ToggleableComponent = nil
local LaserBlocker1: ToggleableComponent = nil
local LaserBlocker2: ToggleableComponent = nil
local RotatingBlocker1: ToggleableComponent = nil
local RotatingBlocker2: ToggleableComponent = nil
local StartButton: BasicButtonComponent = nil
local Trap1Button: BasicButtonComponent = nil
local Trap2Button: BasicButtonComponent = nil
local Trap3Button: BasicButtonComponent = nil
local Trap4Button: BasicButtonComponent = nil
local Trap5Button: BasicButtonComponent = nil
local Trap6Button: BasicButtonComponent = nil
local Trap7Button: BasicButtonComponent = nil
local Trap7Button2: BasicButtonComponent = nil
local Trap8Button: BasicButtonComponent = nil
local Trap9Button: BasicButtonComponent = nil
local Trap10Button: BasicButtonComponent = nil
local Trap11Button: BasicButtonComponent = nil
local LastTrapButton: BasicButtonComponent = nil
local EndTrigger: PhysicalComponent = nil
local TrapLaser1: ToggleableComponent = nil
local TrapLaser2: ToggleableComponent = nil
local TrapLaser3: ToggleableComponent = nil
local TrapLaser4: ToggleableComponent = nil
local TrapLaser5: ToggleableComponent = nil
local TrapLaser6: ToggleableComponent = nil
local TrapLaser7: ToggleableComponent = nil
local TrapLaser8: ToggleableComponent = nil
local TrapLaser9: ToggleableComponent = nil
local TrapLaser10: ToggleableComponent = nil
local TrapLaser11: ToggleableComponent = nil
local TrapLaser12: ToggleableComponent = nil
local TrapLaser13: ToggleableComponent = nil
local TrapRotatingPlatform1: SlidingPlatformComponent = nil
local TrapRotatingPlatform2: SlidingPlatformComponent = nil
local TrapRotatingPlatform3: SlidingPlatformComponent = nil
local TrapSlidingPlatform1: SlidingPlatformComponent = nil
local TrapSlidingPlatform2: SlidingPlatformComponent = nil
local TrapSlidingPlatform3: SlidingPlatformComponent = nil
local TrapSlidingPlatform4: SlidingPlatformComponent = nil
local TrapSlidingPlatform5: SlidingPlatformComponent = nil
local TrapSlidingPlatform6: SlidingPlatformComponent = nil
local TrapSlidingPlatform7: SlidingPlatformComponent = nil
local TrapSlidingPlatform8: SlidingPlatformComponent = nil
local TrapLightsOut: ToggleableComponent = nil
local TrapDeathBall: BallSpawnerComponent = nil
killerTeamSizeOnGameStart = 0
runnerTeamSizeOnGameStart = 0

Trap3FallingBlockArray = {}

Trap7BunnyhopArray = {}

Trap8LaserArray = {}

Trap10SlidingPlatformArray = {}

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
            GameTimer:resetTimer()
            GameTimer:pauseTimer()
            GameTimer:setRoundTime(props.matchLengthSeconds * 1000)
            EnableForcefields()
            ResetTrigger:luaDisable()
        end,
        nextState = State.WAITING_TO_START,
        basicTimerLength = 5
    },
	[State.WAITING_TO_START] = {
        onEnter = function()
            GameTimer:luaSetGameBegun(false)
        end,
	},
	[State.GAME_BEGIN] = {
        onEnter = function()
            GameTimer:startTimerWithCountdown(6000)
            Gamemode:StartGame()
        end,
	},
    [State.RUNNING] = {
        onEnter = function()
            runnerTeamSizeOnGameStart = RunnerTeamChanger:getTeamSize()
            killerTeamSizeOnGameStart = KillerTeamChanger:getTeamSize()
            GameTimer:luaSetGameBegun(true)
            DisableForcefields()
        end,
    },
    [State.OVERTIME_COUNTDOWN] = {
        onEnter = function()
            GameTimer:setRoundTime(0)
            GameTimer:startTimerWithCountdown(5000)
            SpleefBlocker:luaEnable()
        end
	},
    [State.OVERTIME_RUNNING] = {
        onEnter = function()
            GameTimer:setClockBounce(true)
            SpleefBlocker:luaDisable()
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
            GameTimer:resetTimer()
            Gamemode:StopGame()
            EnableForcefields()
            ResetGameComponents()
            ResetTriggerTeleporter:toggleRegularResetTeleporter()
            ResetTrigger:luaEnable()
        end,
		nextState = State.BEGIN_PLAY,
        basicTimerLength = 5
	},  	
}

function SwitchState(state: number)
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

function OnTimerFinished(): ()
    if (currentState == State.OVERTIME_RUNNING) then
        return
	end
	log("Delegate_OnTimerFinished")
	GameTimer:pauseTimer()
    GameTimer:resetTimer()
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
        playerScoredID = -1,
        timestamp = 0,
    });
    GameScore:incrementScore(goalInfo)
    SwitchState(State.GAME_EXIT)
end

function CheckWhoHitEndTrigger(pawnID: number): ()
        local team = VRPawn.getTeamIndexByID(pawnID)
        if (team == 0) then
            EndTrigger:disableCollisionLua()
            ResetTriggerTeleporter:toggleSpleefTeleporter()
            ResetTrigger:luaEnable()
            GameTimer:setRoundTime(0)
            SwitchState(State.OVERTIME_COUNTDOWN)
        end
end

function OnTimerCountdownFinished(): ()
    log("OnTimerCountdownFinished")
    if (countdownFinishedDirections[currentState]) then
        log("SwitchState to " .. countdownFinishedDirections[currentState])
        SwitchState(countdownFinishedDirections[currentState])
    end
end

function PlayerJoinedTeam(): ()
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
                    playerScoredID = -1,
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
                    playerScoredID = -1,
	                timestamp = 0,
                });
                GameScore:incrementScore(goalInfo)
            end
            SwitchState(State.GAME_EXIT)
        end
    elseif ((RunnerTeamChanger:getTeamSize() == 0) and (KillerTeamChanger:getTeamSize() == 0)) then
        ResetGameComponents()
    end
end

function EnableForcefields(): ()
    Forcefield1:showLua()
    Forcefield1:setDefaultCollision()
    Forcefield2:showLua()
    Forcefield2:setDefaultCollision()
end
function DisableForcefields(): ()
    Forcefield1:hideLua()
    Forcefield1:disableCollisionLua()
end
function ResetGameComponents(): ()
    StartButton:luaEnableButton()
    Trap1Button:luaEnableButton()
    Trap2Button:luaEnableButton()
    Trap3Button:luaEnableButton()
    Trap4Button:luaEnableButton()
    Trap5Button:luaEnableButton()
    Trap6Button:luaEnableButton()
    Trap7Button:luaEnableButton()
    Trap7Button2:luaEnableButton()
    Trap8Button:luaEnableButton()
    Trap9Button:luaEnableButton()
    LastTrapButton:luaEnableButton()
    KillerForcefield:hideLua()
    KillerForcefield:disableCollisionLua()
    -- TeamChangeBlocker:hideLua()
    -- TeamChangeBlocker:disableCollisionLua()
    TrapTrapDoor:luaDisable()
    TrapSpinner:luaDisable()
    TrapSpinner2:luaDisable()
    TrapGrabHandles:luaDisable()
    TrapGrabHandles2:luaDisable()
    TrapFan:luaDisable()
    TrapStickySlime:luaDisable()
    TrapStickySlime2:luaDisable()
    TrapBunnyHop1:luaDisable()
    TrapBunnyHop2:luaDisable()
    TrapBunnyHop3:luaDisable()
    TrapBunnyHop5:luaDisable()
    TrapBunnyHop6:luaDisable()
    TrapBunnyHop7:luaDisable()
    TrapBunnyHop8:luaDisable()
    TrapBunnyHop9:luaDisable()
    TrapBunnyHop10:luaDisable()
    TrapBunnyHop11:luaDisable()
    TrapBunnyHop12:luaDisable()
    TrapDoorway:luaDisable()
    TrapDoorway2:luaDisable()
    TrapBlocker:luaDisable()
    SpinnerBlocker1:luaDisable()
    SpinnerBlocker2:luaDisable()
    LaserBlocker1:luaDisable()
    LaserBlocker2:luaDisable()
    RotatingBlocker1:luaDisable()
    RotatingBlocker2:luaDisable()
    TrapFallingBlock:luaDisable()
    TrapFallingBlock2:luaDisable()
    TrapFallingBlock3:luaDisable()
    TrapFallingBlock4:luaDisable()
    TrapLaser1:luaDisable()
    TrapLaser2:luaDisable()
    TrapLaser3:luaDisable()
    TrapLaser4:luaDisable()
    TrapLaser5:luaDisable()
    TrapLaser6:luaDisable()
    TrapLaser7:luaDisable()
    TrapLaser8:luaDisable()
    TrapLaser9:luaDisable()
    TrapLaser10:luaDisable()
    TrapLaser11:luaDisable()
    TrapLaser12:luaDisable()
    TrapLaser13:luaDisable()
    EndTrigger:setTriggerCollision()
    for i in Trap10SlidingPlatformArray do
        Trap10SlidingPlatformArray[i]:setIsBlack(false)
    end
    TrapLightsOut:luaDisable()
    TrapDeathBall:killBall(0)
end

function OnStartGameButtonPress(): ()
    log(currentState)
    if currentState == 1 then
        KillerForcefield:showLua()
        KillerForcefield:setDefaultCollision()
        Forcefield2:hideLua()
        Forcefield2:disableCollisionLua()
        SwitchState(State.GAME_BEGIN)
    end
end

function ActivateTrap1(): ()
    TrapTrapDoor:luaEnable()
end

function ActivateTrap2(): ()
    TrapSpinner:luaEnable()
    TrapSpinner2:luaEnable()
    SpinnerBlocker1:luaEnable()
    SpinnerBlocker2:luaEnable()
end

function ActivateTrap3(): ()
    -- don't activate these traps anymore cuz they sucked
    -- TrapGrabHandles:luaEnable()
    -- TrapGrabHandles2:luaEnable()
    Promise.new(function () 
        local RandomizedBlockArray = table.clone(Trap3FallingBlockArray)
        RandomizedBlockArray = shuffle(RandomizedBlockArray)
        for i in RandomizedBlockArray do
            RandomizedBlockArray[i]:luaEnable()
            LuauClock.timeout(0.5):await()
        end
        table.clear(RandomizedBlockArray)
    end )
end

function shuffle(tbl)
    for i = #tbl, 2, -1 do
      local j = math.random(i)
      tbl[i], tbl[j] = tbl[j], tbl[i]
    end
    return tbl
end


function ActivateTrap4(): ()
    TrapFan:luaEnable()
end

function ActivateTrap5(): ()
    TrapStickySlime:luaEnable()
    TrapStickySlime2:luaEnable()
end

function ActivateTrap6(): ()
    Promise.new(function () 
        for i=#Trap7BunnyhopArray, 1, -2 do
            Trap7BunnyhopArray[i]:luaEnable()
            Trap7BunnyhopArray[i-1]:luaEnable()
            LuauClock.timeout(0.5):await()
        end
    end )
end

function ActivateDoorwayTrap1(): ()
    TrapDoorway:luaEnable()
    Trap7Button2:luaDisableButton()
end

function ActivateDoorwayTrap2(): ()
    TrapDoorway2:luaEnable()
    Trap7Button:luaDisableButton()
end

function ActivateTrap8(): ()
    -- don't activate these traps anymore cuz they sucked
    -- TrapGrabHandles:luaEnable()
    -- TrapGrabHandles2:luaEnable()
    LaserBlocker1:luaEnable()
    LaserBlocker2:luaEnable()
    Promise.new(function () 
        local RandomizedLaserArray = table.clone(Trap8LaserArray)
        RandomizedLaserArray = shuffle(RandomizedLaserArray)
        for i in RandomizedLaserArray do
            RandomizedLaserArray[i]:luaEnable()
            LuauClock.timeout(0.25):await()
        end
        table.clear(RandomizedLaserArray)
    end )

end

function ActivateTrap9(): ()
    TrapRotatingPlatform1:luaEnable()
    TrapRotatingPlatform2:luaEnable()
    TrapRotatingPlatform3:luaEnable()
    RotatingBlocker1:luaEnable()
    RotatingBlocker2:luaEnable()
end

function ActivateTrap10(): ()
    Promise.new(function () 
        for i in Trap10SlidingPlatformArray do
            Trap10SlidingPlatformArray[i]:setIsBlack(true)
        end
        TrapLightsOut:luaEnable()
        LuauClock.timeout(15):await()
        for i in Trap10SlidingPlatformArray do
            Trap10SlidingPlatformArray[i]:setIsBlack(false)
        end
        TrapLightsOut:luaDisable()
    end )
end

function ActivateTrap11(): ()
    TrapDeathBall:spawnBall(false, Vector.new(0,0,0))
    local Ball = TrapDeathBall:getSpawnedBall()
    Ball:setVelocity(TrapDeathBall:getForwardVectorLuau() * -1750)
end

function ActivateLastTrap(): ()
    TrapBlocker:luaEnable()
end

function BeginPlay()
	BasicTimer.finished.Listen(BasicTimerFinished)
	GameTimer.onCountdownEnd.Listen(OnTimerCountdownFinished)
	GameTimer.onTimerStopped.Listen(OnTimerFinished)
	GameTimer.enterGameState.Listen(SwitchState)
	KillerTeamChanger.teamSizeDecreased.Listen(PlayerLeftTeam)
	RunnerTeamChanger.teamSizeDecreased.Listen(PlayerLeftTeam)
    StartButton.onButtonPressEvent.Listen(OnStartGameButtonPress)
    Trap1Button.onButtonPressEvent.Listen(ActivateTrap1)
    Trap2Button.onButtonPressEvent.Listen(ActivateTrap2)
    Trap3Button.onButtonPressEvent.Listen(ActivateTrap3)
    Trap4Button.onButtonPressEvent.Listen(ActivateTrap4)
    Trap5Button.onButtonPressEvent.Listen(ActivateTrap5)
    Trap6Button.onButtonPressEvent.Listen(ActivateTrap6)
    Trap7Button.onButtonPressEvent.Listen(ActivateDoorwayTrap1)
    Trap7Button2.onButtonPressEvent.Listen(ActivateDoorwayTrap2)
    Trap8Button.onButtonPressEvent.Listen(ActivateTrap8)
    Trap9Button.onButtonPressEvent.Listen(ActivateTrap9)
    Trap10Button.onButtonPressEvent.Listen(ActivateTrap10)
    Trap11Button.onButtonPressEvent.Listen(ActivateTrap11)
    LastTrapButton.onButtonPressEvent.Listen(ActivateLastTrap)
    EndTrigger.onOverlapByPlayerServer.Listen(CheckWhoHitEndTrigger)
    table.insert(Trap3FallingBlockArray, TrapFallingBlock)
    table.insert(Trap3FallingBlockArray, TrapFallingBlock2)
    table.insert(Trap3FallingBlockArray, TrapFallingBlock3)
    table.insert(Trap3FallingBlockArray, TrapFallingBlock4)
    table.insert(Trap7BunnyhopArray, TrapBunnyHop1)
    table.insert(Trap7BunnyhopArray, TrapBunnyHop2)
    table.insert(Trap7BunnyhopArray, TrapBunnyHop3)
    table.insert(Trap7BunnyhopArray, TrapBunnyHop4)
    table.insert(Trap7BunnyhopArray, TrapBunnyHop5)
    table.insert(Trap7BunnyhopArray, TrapBunnyHop6)
    table.insert(Trap7BunnyhopArray, TrapBunnyHop7)
    table.insert(Trap7BunnyhopArray, TrapBunnyHop8)
    table.insert(Trap7BunnyhopArray, TrapBunnyHop9)
    table.insert(Trap7BunnyhopArray, TrapBunnyHop10)
    table.insert(Trap7BunnyhopArray, TrapBunnyHop11)
    table.insert(Trap7BunnyhopArray, TrapBunnyHop12)
    table.insert(Trap8LaserArray, TrapLaser1)
    table.insert(Trap8LaserArray, TrapLaser2)
    table.insert(Trap8LaserArray, TrapLaser3)
    table.insert(Trap8LaserArray, TrapLaser4)
    table.insert(Trap8LaserArray, TrapLaser5)
    table.insert(Trap8LaserArray, TrapLaser6)
    table.insert(Trap8LaserArray, TrapLaser7)
    table.insert(Trap8LaserArray, TrapLaser8)
    table.insert(Trap8LaserArray, TrapLaser9)
    table.insert(Trap8LaserArray, TrapLaser10)
    table.insert(Trap8LaserArray, TrapLaser11)
    table.insert(Trap8LaserArray, TrapLaser12)
    table.insert(Trap8LaserArray, TrapLaser13)
    table.insert(Trap10SlidingPlatformArray, TrapSlidingPlatform1)
    table.insert(Trap10SlidingPlatformArray, TrapSlidingPlatform2)
    table.insert(Trap10SlidingPlatformArray, TrapSlidingPlatform3)
    table.insert(Trap10SlidingPlatformArray, TrapSlidingPlatform4)
    table.insert(Trap10SlidingPlatformArray, TrapSlidingPlatform5)
    table.insert(Trap10SlidingPlatformArray, TrapSlidingPlatform6)
    table.insert(Trap10SlidingPlatformArray, TrapSlidingPlatform7)
    table.insert(Trap10SlidingPlatformArray, TrapSlidingPlatform8)
    
    ResetGameComponents()

    GameTimer:resetTimer()
    GameTimer:pauseTimer()
    GameTimer:setRoundTime(props.matchLengthSeconds * 1000)
    -- disable forcefields temporarily for trailer
    --EnableForcefields()
    ResetTrigger:luaDisable()
    SwitchState(State.WAITING_TO_START)
end

function EndPlay()
	table.clear(Trap3FallingBlockArray)
    table.clear(Trap7BunnyhopArray)
    table.clear(Trap8LaserArray)
    table.clear(Trap10SlidingPlatformArray)
end