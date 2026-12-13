--!strict
--#region ExternalReferences
local StartSwitch: ToggleableComponent = nil;
local GameTimer: GameTimeComponent = nil;

local StartAreaVolume: PhysicalComponent = nil;

local ExitAreaVolume1: PhysicalComponent = nil;
local ExitAreaVolume2: PhysicalComponent = nil;
local ExitAreaVolume3: PhysicalComponent = nil;
local ExitAreaVolume4: PhysicalComponent = nil;
local ExitAreaVolume5: PhysicalComponent = nil;

local StartZomeBoundsBlocker1: PhysicalComponent = nil;
local StartZomeBoundsBlocker2: PhysicalComponent = nil;
local StartZomeBoundsBlocker3: PhysicalComponent = nil;

local RegisteredPlayersDataTable: DataTableComponent = nil;
local WarningListDataTable: DataTableComponent = nil;

local LiveSplitsBoard: DataTableComponent = nil;
local ResultsBoard: DataTableComponent = nil;


local StartLineVisual: PhysicalComponent = nil;
local StartLineBlocker: PhysicalComponent = nil;


local RegisterListButton: PhysicalComponent = nil;
local StartGameButton: PhysicalComponent = nil;
local StopGameButton: PhysicalComponent = nil;
local StartRoundButton: PhysicalComponent = nil;
local StopRoundButton: PhysicalComponent = nil;


local RegisterAsGameManager: PhysicalComponent = nil;
local DeregisterAsGameManager: PhysicalComponent = nil;

local EventReplicator: EventComponent = nil;


local Checkpoint1: PhysicalComponent = nil;
local Checkpoint2: PhysicalComponent = nil;
local Checkpoint3: PhysicalComponent = nil;
local Checkpoint4: PhysicalComponent = nil;
local Checkpoint5: PhysicalComponent = nil;
local Checkpoint6: PhysicalComponent = nil;
local Checkpoint7: PhysicalComponent = nil;
local Checkpoint8: PhysicalComponent = nil;
local Checkpoint9: PhysicalComponent = nil;
local Checkpoint10: PhysicalComponent = nil;


local MiniBoard1: DataTableComponent = nil;
local MiniBoard2: DataTableComponent = nil;
local MiniBoard3: DataTableComponent = nil;
local MiniBoard4: DataTableComponent = nil;
local MiniBoard5: DataTableComponent = nil;
local MiniBoard6: DataTableComponent = nil;
local MiniBoard7: DataTableComponent = nil;
local MiniBoard8: DataTableComponent = nil;
local MiniBoard9: DataTableComponent = nil;
local MiniBoard10: DataTableComponent = nil;

local FinishVolume: PhysicalComponent = nil
local MainStatusBoard: DataTableComponent = nil
--#endregion


--#region Configuration
local CountdownTime: number = 5000
local MainRaceCountdownTimer: number = 15000
local MainCountdownRaceZoneLockoutTime: number = 10000
local BadRed = LinearColor.new(1, 0.258, 0.258, 1)
local LightRed = LinearColor.new(1, 0.768, 0.768, 1)
local NumberOfCheckpoints: number = 7
local KnockoutModeEnabled = true


--#endregion


--#region Internal State
-- An entry in the full scoreboard for a Round


-- A player that has registered for this heat. 
-- Gets filled at the very start and does not get cleared until 
-- the full end of the game 

local HasGameManager = true
local GameManagers: {[number]: string} = {}
local GameManagers_Count = 0

local State = {
	NOT_RUNNING = 0,
	PLAYER_LIST_REGISTERING = 1,
	PLAYER_LIST_REGISTERED = 2,
	GAME_STARTED = 3,
	ROUND_COUNTDOWN = 4,
	RACE_RUNNING = 5,
	END_OF_ROUND = 6,
}
local CurrentState = State.NOT_RUNNING

type RegisteredPlayer = {
	PlayerID: number,
	PlayerName: string,
	IsEliminated: boolean,
}

type ScoreEntry = {
	PlayerID: number,
	PlayerName: string,
	CurrentCheckpoint: number,

	Finished: boolean,
	KnockedOut: boolean,
	Disqualified: boolean,	

	CurrentTime: number,
	PreviousTime: number,
}

type ScoreCache = {
	Split: number,
	TotalTime: number,
	PlayerName: string,
	PlayerID: number,
}

local StartTime: number = 0

local PlayersOnPlatform: {[number]: string} = {}
local PlayersOnPlatform_Count = 0

local PlayersInThisRound: {[number]: string} = {}
local PlayersInThisRound_Count = 0

local PlayersNearPlatform: {[number]: string} = {}
local PlayersNearPlatform_Count = 0


local PlayersCurrentlyRacing = 0


local IsRacing = false

-- A cache of the data displayed in the miniboards
local ScoreboardCache: {[number]: ScoreCache} = {}

-- The current state of the scoreboard
local ScoreboardEntries: {[number]: ScoreEntry} = {}
local PlayerToPlace: {[number]: number} = {}


local ExpectedPlayersNextRound: {[number]: string} = {}
local ExpectedPlayersNextRound_Count = 0

local RegisteredPlayers: {[number]: RegisteredPlayer} = {}
local RegisteredPlayers_Count = 0
--#endregion



local function KnockoutFunction(players: number)
	if players > 10 then
		return 3
	end

	if players > 3 then
		return 2
	end

	if players > 3 then
		return 1
	end

	return 0
end




local MiniBoards: {[number]: DataTableComponent?} = {}



-- zero means both are blocked
-- one = "Get On The Platform!"
-- two = "Get Off The Platform!"
local ClientSideStatus: {[number]: number} = {}
local WantedClientSideStatus: {[number]: number} = {}
function HandleClientSideDisplays()
	for PlayerID, WantedStatus in pairs(WantedClientSideStatus) do
		local CurrentStatus = ClientSideStatus[PlayerID]
		if CurrentStatus == WantedStatus then
			continue
		end
		ClientSideStatus[PlayerID] = WantedStatus
		if WantedStatus == 1 then
			log("Server: Show Get On")
			EventReplicator:triggerMulticastEventWithData({
				PlayerIndex = PlayerID,
				ShowGetOn = true,
				ShowGetOff = false,
			})
		elseif WantedStatus == 2 then
			log("Server: Show Get Off")
			EventReplicator:triggerMulticastEventWithData({
				PlayerIndex = PlayerID,
				ShowGetOn = false,
				ShowGetOff = true,
			})
		else 
			log("Server: Hide Both")
			EventReplicator:triggerMulticastEventWithData({
				PlayerIndex = PlayerID,
				ShowGetOn = false,
				ShowGetOff = false,
			})
		end
	end

	WantedClientSideStatus = {}
end




function ShowGetOnThePlatformMessage(PlayerID: number)
	WantedClientSideStatus[PlayerID] = 1
end
function ShowGetOffThePlatformMessage(PlayerID: number)
	WantedClientSideStatus[PlayerID] = 2
end
function HideClientSideMessage(PlayerID: number)
	WantedClientSideStatus[PlayerID] = 0
end



local FakePlayerNameOverrides: {[number]: string} = {}
function GetPlayerName(PlayerID: number)
	if FakePlayerNameOverrides[PlayerID] ~= nil then
		return FakePlayerNameOverrides[PlayerID]
	end
	return VRPawn.getPlayerName(PlayerID)
end

local function RoundToDecimal(num: number, numDecimalPlaces: number)
    local mult = 10^(numDecimalPlaces or 0)
    return math.floor(num * mult + 0.5) / mult
end

function lerp(a: number,b: number,t: number) return a * (1-t) + b * t end
function lerpColor(a,b,t)  
	return LinearColor.new(lerp(a.R,b.R,t),lerp(a.G,b.G,t),lerp(a.B,b.B,t),lerp(a.W,b.W,t)) 
end

function generateRed(negativeTime, maxTime) 
	local t = math.clamp(negativeTime, 0, maxTime) / maxTime 
	return lerpColor(LightRed, BadRed, t)
end
-- --:--:--.--- s

local function MakeTimestampString(Timestamp: number)
	local Minutes = math.floor(Timestamp / 60)
	local Seconds = math.floor(Timestamp % 60)
	local Milliseconds = math.floor((Timestamp * 1000) % 1000)
	return string.format("%02d:%02d.%03d", Minutes, Seconds, Milliseconds)
end

local function MakeTimestampSecond(Timestamp: number)
	-- local Minutes = math.floor(Timestamp / 60)
	local Seconds = math.floor(Timestamp)
	local Milliseconds = math.floor((Timestamp * 1000) % 1000)
	return string.format("%d.%03d", Seconds, Milliseconds)
end


local StatusTextObj = {
	[State.NOT_RUNNING] = { "Press Register", "And Get On The Platform!" },
	[State.PLAYER_LIST_REGISTERING] = { "Registering Players", "Get On The Platform!" },
	[State.PLAYER_LIST_REGISTERED] = { "Press Start", "" },
	[State.GAME_STARTED] = { "Game Started", "Press Start Round!" },
	[State.ROUND_COUNTDOWN] = { "Get Ready to Race!", "" },
	[State.RACE_RUNNING] = {"Go!", ""},
	[State.END_OF_ROUND] = {"Round Finished", "Press Start Round!"}
}
local StatusTextWithGameManager = {
	[State.NOT_RUNNING] = { "Race will start soon", "" },
	[State.PLAYER_LIST_REGISTERING] = { "Registering Players", "Get On The Platform!" },
	[State.PLAYER_LIST_REGISTERED] = { "Players Registered", "Race will start soon!" },
	[State.GAME_STARTED] = { "First Round Starts Soon", "Be Closeby" },
	[State.ROUND_COUNTDOWN] = { "Get Ready to Race!", "" },
	[State.RACE_RUNNING] = {"Go!", ""},
	[State.END_OF_ROUND] = {"Race Finished", "Next Round Soon!"}
}
function UpdateStatusText() 
	local StatusText = StatusTextObj[CurrentState]
	if HasGameManager then
		StatusText = StatusTextWithGameManager[CurrentState]
	end
	SetStatusText(StatusText[1], StatusText[2])
end




function StartCountdown()
	ScoreboardEntries = {}
	DrawBoard()
	GameTimer:setClockBounce(true)
	GameTimer:resetTimer()
	GameTimer:startTimerWithCountdown(MainRaceCountdownTimer)
	LuauClock.timeout(MainCountdownRaceZoneLockoutTime / 1000):andThen(function()
		StartZomeBoundsBlocker1:setDefaultCollision()
		StartZomeBoundsBlocker2:setDefaultCollision()
		StartZomeBoundsBlocker3:setDefaultCollision()
	end)
end

function SetStatusText(Text: string, Text2: string?)
	MainStatusBoard:beginDataTransaction()
	MainStatusBoard:setCellText(Text, 1, 1)
	if Text2 ~= nil then
		MainStatusBoard:setCellText(Text2, 2, 1)
	end
	MainStatusBoard:setCellText("Get On The Platform!", 3, 1)
	MainStatusBoard:setCellText("Get Off The Platform!", 4, 1)
	MainStatusBoard:endDataTransaction()
end


function OnCheckpointOverlapped(CheckpointNumber: number, PlayerID: number)
	if not IsRacing then
		return
	end


	
	-- Here you can call methods on objects or setup listeners
	local RunningPlayer = ScoreboardEntries[PlayerID]
	if RunningPlayer == nil then
		return
	end

	if RunningPlayer.Disqualified or RunningPlayer.Finished or RunningPlayer.KnockedOut then
		return
	end

	-- RunningPlayer.CurrentCheckpoint = CheckpointNumber
	if RunningPlayer.CurrentCheckpoint == CheckpointNumber - 1 then
		RunningPlayer.CurrentCheckpoint = CheckpointNumber
		RunningPlayer.PreviousTime = RunningPlayer.CurrentTime
		RunningPlayer.CurrentTime = LuauClock.getTime() - StartTime
		DrawBoard()
		UpdateMiniBoard(CheckpointNumber, PlayerID)
	end

end


function SetupCheckpoint(Checkpoint: PhysicalComponent, CheckpointNumber: number)
	Checkpoint.onOverlapByPlayer.Listen(function(player)
		OnCheckpointOverlapped(CheckpointNumber, player)
	end)
end

local KickWarningTone = false
function RedrawRegisteredPlayers()
	RegisteredPlayersDataTable:beginDataTransaction()
	RegisteredPlayersDataTable:setCellText(`Press Register`, 1, 1)

	local i = 2
	if CurrentState == State.PLAYER_LIST_REGISTERING then
		RegisteredPlayersDataTable:setCellText(`Registering`, 1, 1)

		for PlayerID, PlayerName in pairs(PlayersOnPlatform) do
			RegisteredPlayersDataTable:setCellText(PlayerName, i, 1)
			i = i + 1
		end
	elseif CurrentState == State.PLAYER_LIST_REGISTERED then
		RegisteredPlayersDataTable:setCellText(`Registered`, 1, 1)

		for PlayerID, Player in pairs(RegisteredPlayers) do

			if PlayersOnPlatform[PlayerID] == nil then
				RegisteredPlayersDataTable:setCellTextColor(LinearColor.new(0.2,0.2,0.2, 1), i, 1)
			else 
				RegisteredPlayersDataTable:setCellTextColor(LinearColor.new(1,1,1, 1), i, 1)
			end

			RegisteredPlayersDataTable:setCellText(Player.PlayerName, i, 1)
			i = i + 1
		end
	elseif CurrentState == State.GAME_STARTED then
		RegisteredPlayersDataTable:setCellText(`Game Started`, 1, 1)
		for PlayerID, Player in pairs(RegisteredPlayers) do
			if PlayersOnPlatform[PlayerID] == nil then
				RegisteredPlayersDataTable:setCellTextColor(LinearColor.new(0.2,0.2,0.2, 1), i, 1)
			else 
				RegisteredPlayersDataTable:setCellTextColor(LinearColor.new(1,1,1, 1), i, 1)
			end

			RegisteredPlayersDataTable:setCellText(Player.PlayerName, i, 1)
			i = i + 1
		end
	elseif CurrentState == State.ROUND_COUNTDOWN then
		RegisteredPlayersDataTable:setCellText(`Round Countdown`, 1, 1)
		for PlayerID, PlayerName in pairs(PlayersInThisRound) do
			if PlayersNearPlatform[PlayerID] == nil then
				ShowGetOnThePlatformMessage(PlayerID)
				if not KickWarningTone then
					RegisteredPlayersDataTable:setCellTextColor(LinearColor.new(0.2,0.2,0.2, 1), i, 1)
				else 
					RegisteredPlayersDataTable:setCellTextColor(LinearColor.new(1,0,0, 1), i, 1)
				end
			else 
				HideClientSideMessage(PlayerID)
				RegisteredPlayersDataTable:setCellTextColor(LinearColor.new(0.5, 1, 0.5, 1), i, 1)
			end

			RegisteredPlayersDataTable:setCellText(PlayerName, i, 1)
			i = i + 1
		end
		HandleClientSideDisplays()
	elseif CurrentState == State.RACE_RUNNING then
		RegisteredPlayersDataTable:setCellText(`Race Running`, 1, 1)
		for PlayerID, Player in pairs(ScoreboardEntries) do
			if Player.Disqualified then
				RegisteredPlayersDataTable:setCellTextColor(LinearColor.new(1, 0, 0, 1), i, 1)
			else 
				RegisteredPlayersDataTable:setCellTextColor(LinearColor.new(1, 1, 1, 1), i, 1)
			end

			RegisteredPlayersDataTable:setCellText(Player.PlayerName, i, 1)
			i = i + 1
		end
	elseif CurrentState == State.END_OF_ROUND then
		RegisteredPlayersDataTable:setCellText(`Players for Next Round`, 1, 1)

		for PlayerID, PlayerName in pairs(ExpectedPlayersNextRound) do
			if PlayersOnPlatform[PlayerID] == nil then
				RegisteredPlayersDataTable:setCellTextColor(LinearColor.new(0.2,0.2,0.2, 1), i, 1)
			else 
				RegisteredPlayersDataTable:setCellTextColor(LinearColor.new(1,1,1, 1), i, 1)
			end

			RegisteredPlayersDataTable:setCellText(PlayerName, i, 1)
			i = i + 1
		end
	end



	

	-- Clear the rest of the rows
	while i <= 24 do
		RegisteredPlayersDataTable:setCellText("", i, 1)
		i = i + 1
	end

	RegisteredPlayersDataTable:endDataTransaction()

	RedrawWarningList()
end

local LastFrameWarningList: {[number]: string} = {}
function RedrawWarningList()
	WarningListDataTable:beginDataTransaction()
	local i = 2
	WarningListDataTable:setCellText(`Leave Platform`, 1, 1)

	

	-- if 
	-- 	CurrentState == State.ROUND_COUNTDOWN or 
	-- 	CurrentState == State.RACE_RUNNING or
	-- 	CurrentState == State.END_OF_ROUND
	-- then

		for PlayerID, PlayerName in pairs(LastFrameWarningList) do
			HideClientSideMessage(PlayerID)
		end
		LastFrameWarningList = {}

		for PlayerID, PlayerName in pairs(PlayersOnPlatform) do
			if PlayersInThisRound[PlayerID] == nil then
				ShowGetOffThePlatformMessage(PlayerID)
				WarningListDataTable:setCellTextColor(LinearColor.new(1, 0, 0, 1), i, 1)
				WarningListDataTable:setCellText(PlayerName, i, 1)
				i = i + 1
				LastFrameWarningList[PlayerID] = PlayerName
			else 
				HideClientSideMessage(PlayerID)
			end
		end
		HandleClientSideDisplays()
	-- end



	while i <= 24 do
		WarningListDataTable:setCellText("", i, 1)
		i = i + 1
	end

	WarningListDataTable:endDataTransaction()
end



-- When a player exits the start volume
function OnPlayerExitStartVolume(playerID: number)
	if PlayersOnPlatform[playerID] ~= nil then
		PlayersOnPlatform[playerID] = nil
		PlayersOnPlatform_Count = PlayersOnPlatform_Count - 1
	end



	
	-- if PlayersInThisRound[playerID] == nil then
	-- 	return
	-- end

	-- PlayersInThisRound[playerID] = nil
	-- PlayersInThisRound_Count = PlayersInThisRound_Count - 1
	
	RedrawRegisteredPlayers()
end

-- When a player enters the main start platform
function StartVolumeOverlap(PlayerID: number)
	if PlayersOnPlatform[PlayerID] == nil then
		PlayersOnPlatform[PlayerID] = GetPlayerName(PlayerID)
		PlayersOnPlatform_Count = PlayersOnPlatform_Count + 1
	end

	if CurrentState == State.ROUND_COUNTDOWN then
		if PlayersNearPlatform[PlayerID] == nil then
			PlayersNearPlatform[PlayerID] = GetPlayerName(PlayerID)
			PlayersNearPlatform_Count = PlayersNearPlatform_Count + 1
		end
	end


	-- if PlayerPlatformListLocked then
	-- 	return
	-- end

	-- local PlayerName = GetPlayerName(PlayerID)
	-- if PlayersInThisRound[PlayerID] == nil then
	-- 	PlayersInThisRound[PlayerID] = PlayerName
	-- 	PlayersInThisRound_Count = PlayersInThisRound_Count + 1
	-- end
	RedrawRegisteredPlayers()
end

-- Called when a race is about to begin, locks the player list
-- Anyone whos expected to play but is not on the platform is DQ'd
function LockPlayers()
end


function EndFullGamemode()
	StartTime = 0
	PlayersInThisRound_Count = 0
	PlayersCurrentlyRacing = 0
end

function OnRaceStart()
	
	StartZomeBoundsBlocker1:setTriggerCollision()
	StartZomeBoundsBlocker2:setTriggerCollision()
	StartZomeBoundsBlocker3:setTriggerCollision()
	StartLineVisual:hideLua()
	StartLineBlocker:setTriggerCollision()

	CurrentState = State.RACE_RUNNING
	UpdateStatusText()
	ScoreboardEntries = {}
	PlayersCurrentlyRacing = 0
	-- Go through all the registered players and start the race
	for PlayerID, PlayerName in pairs(PlayersInThisRound) do
		local ScoreEntry = {
			PlayerID = PlayerID,
			PlayerName = PlayerName,
			CurrentCheckpoint = 0,
			Finished = false,
			KnockedOut = false,
			CurrentTime = 0,
			PreviousTime = 0,
			Disqualified = false,
		}

		if PlayersNearPlatform[PlayerID] == nil then
			ScoreEntry.Disqualified = true
		else 
			PlayersCurrentlyRacing = PlayersCurrentlyRacing + 1
		end

		ScoreboardEntries[PlayerID] = ScoreEntry
	end

	StartTime = LuauClock.getTime()
	IsRacing = true
	DrawBoard()
	UpdateStatusText()
	if PlayersCurrentlyRacing == 0 then
		OnRaceFinished()
	end
	RedrawRegisteredPlayers()
end

function OnRaceFinished() 
	if not IsRacing then
		return
	end

	CurrentState = State.END_OF_ROUND
	UpdateStatusText()
	DisableButton(StopRoundButton)

	GameTimer:pauseTimer()
	IsRacing = false

	EnableButton(StartRoundButton)
	EnableButton(StopGameButton)


	if KnockoutModeEnabled then
		local PlayersToKnockout = KnockoutFunction(PlayersInThisRound_Count)

		-- Check for any QD'd players
		for PlayerID, ScoreEntry in pairs(ScoreboardEntries) do
			if ScoreEntry.Disqualified then
				PlayersToKnockout = PlayersToKnockout - 1
			end
		end

		if PlayersToKnockout > 0 then
			local TotalPlayers = #ScoreboardCache
			for i = 1, PlayersToKnockout do
				local PlayerID = ScoreboardCache[TotalPlayers - i + 1].PlayerID
				ScoreboardEntries[PlayerID].KnockedOut = true
			end
		else 
		end

		ExpectedPlayersNextRound = {}
		ExpectedPlayersNextRound_Count = 0

		for PlayerID, ScoreboardEntry in pairs(ScoreboardEntries) do
			if (not ScoreboardEntry.KnockedOut) and (not ScoreboardEntry.Disqualified) and (ScoreboardEntry.Finished) then
				ExpectedPlayersNextRound[PlayerID] = ScoreboardEntry.PlayerName
				ExpectedPlayersNextRound_Count = ExpectedPlayersNextRound_Count + 1
			end
		end

		RedrawRegisteredPlayers()
	end
	DrawBoard()
end


function DisableButton(Button: PhysicalComponent)
	Button:disableCollisionLua()
	Button:hideLua()
end

function EnableButton(Button: PhysicalComponent)
	Button:setTriggerCollision()
	Button:showLua()
end


function UpdateMiniBoard(CP: number, PlayerID: number)
	local Miniboard = MiniBoards[CP]

	if Miniboard == nil then
		return
	end

	local CurrentPlace = PlayerToPlace[PlayerID]

	if CurrentPlace == nil then
		return
	end

	Miniboard:beginDataTransaction()
	local RowGaps = {}
	local RowHeightOverride = {0,0,0,0,0}
	if CurrentPlace > 3 then
		RowGaps = {
			LayoutGap.new(1,30),
			LayoutGap.new(2,10)
		}
	else 
		
	end

	if CurrentPlace == 1 then
		RowHeightOverride = {40,100,40,40,40}
	elseif CurrentPlace == 2 then
		RowHeightOverride = {40,40,100,40,40}
	else
		RowHeightOverride = {40,40,40,100,40}
	end


	Miniboard:setLayoutStyle(LayoutSettings.new({
		columnFill = {1, 5, 3, 10},
		columnGaps = {LayoutGap.new(2,20)},
		rowGaps = RowGaps,
		rowHeightOverride = RowHeightOverride,
		numColumns = 4,
		numRows = 5,
	}))
	

	local StartingPlace = math.clamp(CurrentPlace - 2, 1, 22)

	local i = 2
	local MyTime = ScoreboardCache[CurrentPlace].Split
	local MyPreviousTime = ScoreboardEntries[PlayerID].PreviousTime


	local function RenderPosition(Position: number, i: number) 
		local ScoreCache = ScoreboardCache[Position]
		if ScoreCache == nil then
			Miniboard:setCellText("", i, 1)
			Miniboard:setCellText("", i, 2)
			Miniboard:setCellText("", i, 3)
			Miniboard:setCellText("", i, 4)
		else
			local TotalTime = ScoreCache.TotalTime
			local SplitTime = ScoreCache.Split
			local PlayerName = ScoreCache.PlayerName

			local TimeDifference = SplitTime - MyTime

			Miniboard:setCellText(`{Position}`, i, 1)
			Miniboard:setCellText(`{PlayerName}`, i, 2)

		

			if Position == CurrentPlace then
				Miniboard:setCellBackgroundColor(LinearColor.new(0.1, 0.1, 0.1, 1), i, 1)
				Miniboard:setCellBackgroundColor(LinearColor.new(0.1, 0.1, 0.1, 1), i, 2)
				Miniboard:setCellBackgroundColor(LinearColor.new(0.1, 0.1, 0.1, 1), i, 3)
				Miniboard:setCellText(`{MakeTimestampSecond(ScoreCache.TotalTime)}s`, i, 3)
				Miniboard:setCellTextColor(LinearColor.new(0.635, 0.486, 1, 1), i, 3)
			else 

				if Position > CurrentPlace then
					-- Do Lead time caculations
					local LeadTime = TotalTime - MyPreviousTime

					if LeadTime < 0 then
						Miniboard:setCellTextColor(LinearColor.new(0.635, 1, 0.486, 1), i, 3)
						Miniboard:setCellText(`+{MakeTimestampSecond(0)}s`, i, 3)
					else 
						Miniboard:setCellTextColor(generateRed(LeadTime, 10), i, 3)
						Miniboard:setCellText(`+{MakeTimestampSecond(LeadTime)}s`, i, 3)
					end
				else 				
					if TimeDifference > 0 then
						Miniboard:setCellText(`{MakeTimestampSecond(TimeDifference)}s`, i, 3)
						Miniboard:setCellTextColor(generateRed(TimeDifference, 10), i, 3)
					else 
						Miniboard:setCellText(`{MakeTimestampSecond(TimeDifference)}s`, i, 3)
						Miniboard:setCellTextColor(LinearColor.new(0.635, 1, 0.486, 1), i, 3)
					end

				end

				Miniboard:setCellBackgroundColor(LinearColor.new(0, 0, 0, 1), i, 1)
				Miniboard:setCellBackgroundColor(LinearColor.new(0, 0, 0, 1), i, 2)
				Miniboard:setCellBackgroundColor(LinearColor.new(0, 0, 0, 1), i, 3)
			end
		end
	end

	if CurrentPlace > 3 then
		RenderPosition(1, 2)
		RenderPosition(CurrentPlace - 1, 3)
		RenderPosition(CurrentPlace, 4)
		RenderPosition(CurrentPlace + 1, 5)
	else 
		RenderPosition(1, 2)
		RenderPosition(2, 3)
		RenderPosition(3, 4)
		RenderPosition(4, 5)
	end


	Miniboard:endDataTransaction();
end

function pairsByKeys (t, f)
	local a = {}
	for n in pairs(t) do table.insert(a, n) end
	table.sort(a, f)
	local i = 0      -- iterator variable
	local iter = function ()   -- iterator function
	  i = i + 1
	  if a[i] == nil then return nil
	  else return a[i], t[a[i]]
	  end
	end
	return iter
end

function RegisterAsGameManager_Pressed(PlayerID: number)
	if GameManagers[PlayerID] == nil then
		GameManagers[PlayerID] = GetPlayerName(PlayerID)
		GameManagers_Count = GameManagers_Count + 1
		HasGameManager = true

		if CurrentState == State.NOT_RUNNING then
			
		end
	end
	UpdateStatusText()
end
function DeregisterAsGameManager_Pressed(PlayerID: number) 
	if GameManagers[PlayerID] ~= nil then
		GameManagers[PlayerID] = nil
		GameManagers_Count = GameManagers_Count - 1

		if GameManagers_Count == 0 then
			HasGameManager = false
		
			if CurrentState == State.NOT_RUNNING then
				
			end
		end
		UpdateStatusText()
	end
end

function DrawBoard()
	LiveSplitsBoard:beginDataTransaction()
	local CheckpointBucket: {[number]: {number}} = {}
	ScoreboardCache = {}

	local DisqualifiedPlayers = {}
	table.insert(CheckpointBucket,  {})
	table.insert(CheckpointBucket,  {})
	table.insert(CheckpointBucket,  {})
	table.insert(CheckpointBucket,  {})
	table.insert(CheckpointBucket, {})
	table.insert(CheckpointBucket, {})
	table.insert(CheckpointBucket, {})
	table.insert(CheckpointBucket, {})
	table.insert(CheckpointBucket, {})
	table.insert(CheckpointBucket, {})
	table.insert(CheckpointBucket, {})
	table.insert(CheckpointBucket, {})
	table.insert(CheckpointBucket, {})


	log(CheckpointBucket)
	local MaxCheckpoint = 10
	for PlayerID, ScoreEntry in pairs(ScoreboardEntries) do
		if ScoreEntry.Disqualified or ScoreEntry.KnockedOut then
			table.insert(DisqualifiedPlayers, PlayerID)
			continue
		end

		log(`MaxCheckpoint: {MaxCheckpoint} ScoreEntry.CurrentCheckpoint: {ScoreEntry.CurrentCheckpoint}`)
		table.insert(CheckpointBucket[MaxCheckpoint - ScoreEntry.CurrentCheckpoint], PlayerID)
	end

	local MaxPlayers = 22
	local i = 1


	local FinalList = {}

	for CheckpointID, Bucket in pairs(CheckpointBucket) do
		table.sort(Bucket, function(a, b)
			local ScoreEntryA = ScoreboardEntries[a]
			local ScoreEntryB = ScoreboardEntries[b]
			if ScoreEntryA == nil or ScoreEntryB == nil then
				return false
			end
			return ScoreEntryA.CurrentTime < ScoreEntryB.CurrentTime
		end)

		for _, PlayerID in pairs(Bucket) do
			table.insert(FinalList, PlayerID)
		end
	end

	for _, PlayerID in pairs(DisqualifiedPlayers) do
		table.insert(FinalList, PlayerID)
	end


	local BestTime = 0

	if #FinalList > 0 then
		BestTime = ScoreboardEntries[FinalList[1]].CurrentTime
	end


	local PreviousTime = 0
	local PreviousSplit = 0
	local PreviousSplitCPNumber = 100
	local SplitModifier = 0

	for _, PlayerID in pairs(FinalList) do
		local ScoreEntry = ScoreboardEntries[PlayerID]
		if ScoreEntry == nil then
			continue
		end

		LiveSplitsBoard:setCellText(`{i}`, i+1, 1)
		LiveSplitsBoard:setCellText(`{ScoreEntry.PlayerName} {ScoreEntry.CurrentCheckpoint}`, i+1, 2)
		LiveSplitsBoard:setCellTextColor(LinearColor.new(1, 1, 1, 1), i+1, 2)
		
		-- Split time

		-- Checkpoint time
		local CheckpointTime = 0
		local BackgroundColor = LinearColor.new(0, 0, 0, 1)

		if ScoreEntry.CurrentCheckpoint > 0 then

			local SplitTime = 0
			if ScoreEntry.CurrentCheckpoint < PreviousSplitCPNumber then
				SplitModifier = PreviousSplit
				SplitTime = PreviousSplit
			else 
				SplitTime = ( ScoreEntry.CurrentTime - PreviousTime ) + PreviousSplit
			end
			
			if ScoreEntry.Finished then
				BackgroundColor = LinearColor.new(0.03, 0.03, 0.03, 1)

				local PositionalColors = {
					LinearColor.new(74 / 255 , 56 / 255 , 0 / 255, 1),
					LinearColor.new(50 / 255 , 50 / 255 , 50 / 255, 1),
					LinearColor.new(28 / 255 , 20 / 255 , 0 / 255, 1),
				}

				if i <= 3 then
					BackgroundColor = PositionalColors[i]
				end
			end

			if SplitTime ~= 0 then
				LiveSplitsBoard:setCellTextColor(generateRed(SplitTime, 10),  i+1, 3)
				LiveSplitsBoard:setCellText(`+ {MakeTimestampSecond(SplitTime)}s`, i+1, 3)
			else 
				LiveSplitsBoard:setCellTextColor(LinearColor.new(0.635, 1, 0.486, 1),  i+1, 3)
				LiveSplitsBoard:setCellText(`{MakeTimestampSecond(SplitTime)}s`, i+1, 3)
			end

			PreviousSplitCPNumber = ScoreEntry.CurrentCheckpoint
			PreviousSplit = SplitTime
			PreviousTime = ScoreEntry.CurrentTime


			ScoreboardCache[i] = {
				Split = SplitTime,
				TotalTime = ScoreEntry.CurrentTime,
				PlayerName = ScoreEntry.PlayerName,
				PlayerID = PlayerID,
			}

			PlayerToPlace[PlayerID] = i

		else 
			LiveSplitsBoard:setCellText(`--:--:--.--- s`, i+1, 3)
		end

		if not IsRacing then
			if (not ScoreEntry.Finished) or ScoreEntry.KnockedOut or ScoreEntry.Disqualified then
				BackgroundColor = LinearColor.new(0.1, 0, 0, 1)
			end
		else 
			if ScoreEntry.Disqualified then
				BackgroundColor = LinearColor.new(0.1, 0, 0, 1)
			end
		end

		LiveSplitsBoard:setCellBackgroundColor(BackgroundColor, i+1, 1)
		LiveSplitsBoard:setCellBackgroundColor(BackgroundColor, i+1, 2)
		LiveSplitsBoard:setCellBackgroundColor(BackgroundColor, i+1, 3)
		LiveSplitsBoard:setCellBackgroundColor(BackgroundColor, i+1, 4)
		-- local SplitTime = ScoreEntry.CurrentTime - BestTime
		-- LiveSplitsBoard:setCellText(`{RoundToDecimal(SplitTime, 3)}s`, i+1, 3)
		
		-- Current time
		LiveSplitsBoard:setCellText(`{MakeTimestampString(ScoreEntry.CurrentTime)} s`, i+1, 4)

		i = i + 1
	end
	

	while i <= MaxPlayers + 1 do
		LiveSplitsBoard:setCellText("", i+1, 1)
		LiveSplitsBoard:setCellText("", i+1, 2)
		LiveSplitsBoard:setCellText("", i+1, 3)
		LiveSplitsBoard:setCellText("", i+1, 4)

		LiveSplitsBoard:setCellBackgroundColor(LinearColor.new(0, 0, 0, 1),  i+1, 1)
		LiveSplitsBoard:setCellBackgroundColor(LinearColor.new(0, 0, 0, 1),  i+1, 2)
		LiveSplitsBoard:setCellBackgroundColor(LinearColor.new(0, 0, 0, 1),  i+1, 3)
		LiveSplitsBoard:setCellBackgroundColor(LinearColor.new(0, 0, 0, 1),  i+1, 4)
		i = i + 1
	end

	LiveSplitsBoard:endDataTransaction()
end

function StartGame_Pressed(playerID: number)
	if HasGameManager then
		if GameManagers[playerID] == nil then
			return
		end
	end

	PlayersInThisRound = {}
	PlayersInThisRound_Count = 0
	ExpectedPlayersNextRound = {}
	ExpectedPlayersNextRound_Count = 0

	for PlayerID, RegisteredPlayer in pairs(RegisteredPlayers) do
		ExpectedPlayersNextRound[PlayerID] = RegisteredPlayer.PlayerName
		ExpectedPlayersNextRound_Count = ExpectedPlayersNextRound_Count + 1
	end

	CurrentState = State.GAME_STARTED
	UpdateStatusText()



	DisableButton(RegisterListButton)
	DisableButton(StartGameButton)
	EnableButton(StopGameButton)
	EnableButton(StartRoundButton)

	RedrawRegisteredPlayers()
end

function StopGame_Pressed(playerID: number)
	if HasGameManager then
		if GameManagers[playerID] == nil then
			return
		end
	end

	PlayersInThisRound = {}
	PlayersInThisRound_Count = 0
	ExpectedPlayersNextRound = {}
	ExpectedPlayersNextRound_Count = 0
	CurrentState = State.NOT_RUNNING
	UpdateStatusText()
	EnableButton(RegisterListButton)

	DisableButton(StopGameButton)
	DisableButton(StartGameButton)
	DisableButton(StartRoundButton)
	DisableButton(StopRoundButton)
end

local EndWarningAnimation = false
function StartRound_Pressed(playerID: number)
	if HasGameManager then
		if GameManagers[playerID] == nil then
			return
		end
	end

	StartLineVisual:showLua()
	StartLineBlocker:setDefaultCollision()

	GameTimer:resetTimer()
	StartTime = 0
	ScoreboardEntries = {}
	DrawBoard()
	
	DisableButton(StopGameButton)
	DisableButton(StartRoundButton)
	EnableButton(StopRoundButton)



	PlayersInThisRound = {}
	PlayersInThisRound_Count = 0
	for PlayerID, PlayerName in pairs(ExpectedPlayersNextRound) do
		PlayersInThisRound[PlayerID] = PlayerName
		PlayersInThisRound_Count = PlayersInThisRound_Count + 1
	end

	CurrentState = State.ROUND_COUNTDOWN
	UpdateStatusText()
	-- populate the near platform list
	PlayersNearPlatform = {}
	PlayersNearPlatform_Count = 0

	for PlayerID, PlayerName in pairs(PlayersOnPlatform) do
		PlayersNearPlatform[PlayerID] = PlayerName
		PlayersNearPlatform_Count = PlayersNearPlatform_Count + 1
	end

	EndWarningAnimation = false

	-- Play the warning animation
	Promise.new(function(resolve, reject)
		for i = 1, 20 do
			if EndWarningAnimation then
				return
			end
			KickWarningTone = true
			RedrawRegisteredPlayers()
			LuauClock.timeout(.5):await()
			KickWarningTone = false
			RedrawRegisteredPlayers()
			LuauClock.timeout(.5):await()
		end
	end)

	LuauClock.timeout(1):andThen(function()
		StartCountdown()
	end)
end

function StopRound_Pressed(playerID: number)
	if HasGameManager then
		if GameManagers[playerID] == nil then
			return
		end
	end

	DisableButton(StopRoundButton)
	if IsRacing then
		OnRaceFinished()
		return
	end
end

function ResetButtonPressed(playerID: number)
	if HasGameManager then
		if GameManagers[playerID] == nil then
			return
		end
	end

	GameTimer:resetTimer()
	StartTime = 0
	ScoreboardEntries = {}
	DrawBoard()
	PlayersInThisRound_Count = 0
	PlayersCurrentlyRacing = 0
end


function RegisterList_Pressed(playerID: number)

	if HasGameManager then
		if GameManagers[playerID] == nil then
			return
		end
	end

	if CurrentState == State.NOT_RUNNING or CurrentState == State.PLAYER_LIST_REGISTERED then
		
		
		RegisteredPlayers = {}
		RegisteredPlayers_Count = 0
		CurrentState = State.PLAYER_LIST_REGISTERING
		UpdateStatusText()
		GameTimer:startCountdown(5000)
		DisableButton(RegisterListButton)
		RedrawRegisteredPlayers()
	end
end



function GameTimer_CountDownEnd() 
	if CurrentState == State.PLAYER_LIST_REGISTERING then
		CurrentState = State.PLAYER_LIST_REGISTERED
		UpdateStatusText()

		for PlayerID, PlayerName in pairs(PlayersOnPlatform) do
			RegisteredPlayers[PlayerID] = {
				PlayerID = PlayerID,
				PlayerName = PlayerName,
				IsEliminated = false,
			}
			RegisteredPlayers_Count = RegisteredPlayers_Count + 1
		end
		
		EnableButton(RegisterListButton)
		EnableButton(StartGameButton)
		RedrawRegisteredPlayers()
	end

	if CurrentState == State.ROUND_COUNTDOWN then
		OnRaceStart()
		EndWarningAnimation = true
	end
end


function FinishVolumeOverlap(playerID: number) 
	if not IsRacing then
		return
	end
	
	local ScoreEntry = ScoreboardEntries[playerID]
	if ScoreEntry == nil then
		return
	end

	if ScoreEntry.Disqualified or ScoreEntry.KnockedOut or ScoreEntry.Finished then
		return
	end

	if ScoreEntry.CurrentCheckpoint == NumberOfCheckpoints then
		ScoreEntry.CurrentCheckpoint = NumberOfCheckpoints + 1
		ScoreEntry.PreviousTime = ScoreEntry.CurrentTime
		ScoreEntry.CurrentTime = LuauClock.getTime() - StartTime
		ScoreEntry.Finished = true
		DrawBoard()

		PlayersCurrentlyRacing = PlayersCurrentlyRacing - 1
		if PlayersCurrentlyRacing == 0 then
			OnRaceFinished()
		end
	end
end
--#region Testing

--#endregion

function RaceFinishButtonPressed(playerID: number)
	OnRaceFinished()
end

local DoTesting = false

type FakePlayerImpl = {
    __index: FakePlayerImpl,
    new: (PlayerName: string, PlayerID: number) -> FakePlayer,
	EnterStartVolume: (self: FakePlayer) -> (),
	ExitStartVolume: (self: FakePlayer) -> (),
	DoRace: (self: FakePlayer, AverageTime: number, AverageSpread: number) -> (),
}

type FakePlayer = typeof(setmetatable({} :: 
	{ 
		name: string,
		PlayerID: number,
		CurrentCheckpoint: number,
		HasBeenKnockedOut: boolean,
	}, 
	{} :: FakePlayerImpl
))

-- Only these two annotations are necessary
local FakePlayer: FakePlayerImpl = {} :: FakePlayerImpl
FakePlayer.__index = FakePlayer

-- Using the knowledge of `FakePlayer`, we can take in information of the `new` type from `FakePlayerImpl`, so:
-- FakePlayer.new :: (name: string, balance: number) -> FakePlayer
function FakePlayer.new(name, PlayerID)
	log(`Creating fake player {name}`)
    local self = {
		name = name,
		PlayerID = PlayerID,
		CurrentCheckpoint = 0,
	}
	FakePlayerNameOverrides[PlayerID] = name
    return setmetatable(self, FakePlayer) :: FakePlayer
end

function FakePlayer:EnterStartVolume()
	log(`Entering start volume {self.PlayerID}`)
	StartVolumeOverlap(self.PlayerID)
end

function FakePlayer:ExitStartVolume()
	log(`Exiting start volume {self.PlayerID}`)
	OnPlayerExitStartVolume(self.PlayerID)
end

function randomBetween(min: number, max: number)
	local RandomNumber = math.random()
	return min + RandomNumber * (max - min)
end
function FakePlayer:DoRace(AverageTime: number, AverageSpread: number)
	log(`Doing race {self.PlayerID}`)
	Promise.try(function()
		for i = 1, NumberOfCheckpoints do
			local CheckpointTime = randomBetween(AverageTime - AverageSpread, AverageTime + AverageSpread)
			LuauClock.timeout(CheckpointTime):await()

			self.CurrentCheckpoint = i
			OnCheckpointOverlapped(i, self.PlayerID)
		end
		LuauClock.timeout(randomBetween(AverageTime - AverageSpread, AverageTime + AverageSpread)):await()
		FinishVolumeOverlap(self.PlayerID)
		return {}
	end)
end

function BeginPlay()

	
	UpdateStatusText()
	EnableButton(RegisterListButton)
	DisableButton(StartGameButton)
	DisableButton(StopGameButton)
	DisableButton(StartRoundButton)
	DisableButton(StopRoundButton)


	MiniBoards = {
		MiniBoard1,
		MiniBoard2,
		MiniBoard3,
		MiniBoard4,
		MiniBoard5,
		MiniBoard6,
		MiniBoard7,
		MiniBoard8,
		MiniBoard9,
		MiniBoard10,
	}

	GameTimer.onCountdownEnd.Listen(function()
		GameTimer_CountDownEnd()
	end)

	StartAreaVolume.onOverlapByPlayerServer.Listen(StartVolumeOverlap)
	ExitAreaVolume1.onOverlapByPlayerServer.Listen(OnPlayerExitStartVolume)
	ExitAreaVolume2.onOverlapByPlayerServer.Listen(OnPlayerExitStartVolume)
	ExitAreaVolume3.onOverlapByPlayerServer.Listen(OnPlayerExitStartVolume)
	ExitAreaVolume4.onOverlapByPlayerServer.Listen(OnPlayerExitStartVolume)
	ExitAreaVolume5.onOverlapByPlayerServer.Listen(OnPlayerExitStartVolume)

	RegisterListButton.onOverlapByPlayerServer.Listen(RegisterList_Pressed)
	StartGameButton.onOverlapByPlayerServer.Listen(StartGame_Pressed)
	StopGameButton.onOverlapByPlayerServer.Listen(StopGame_Pressed)
	StartRoundButton.onOverlapByPlayerServer.Listen(StartRound_Pressed)
	StopRoundButton.onOverlapByPlayerServer.Listen(StopRound_Pressed)

	RegisterAsGameManager.onOverlapByPlayerServer.Listen(RegisterAsGameManager_Pressed)
	DeregisterAsGameManager.onOverlapByPlayerServer.Listen(DeregisterAsGameManager_Pressed)
	-- ResetButton.onOverlapByPlayerServer.Listen(ResetButtonPressed)
	DrawBoard()

	SetupCheckpoint(Checkpoint1, 1)
	SetupCheckpoint(Checkpoint2, 2)
	SetupCheckpoint(Checkpoint3, 3)
	SetupCheckpoint(Checkpoint4, 4)
	SetupCheckpoint(Checkpoint5, 5)
	SetupCheckpoint(Checkpoint6, 6)
	SetupCheckpoint(Checkpoint7, 7)

	FinishVolume.onOverlapByPlayerServer.Listen(FinishVolumeOverlap)

	if DoTesting then
		Promise.try(function() 
			RunTest()

			return {}
		end)
	end
end


local TestingSettings = {
	NumberOfPlayers = 20,
	AverageTime = .5,
	AverageSpread = .1,
	MaxTimePerRound = 15,
	RandomPlayersDropOut = true,
	NumberOfDropOuts = 1,

	CountdownTime = 1000,
	KnockoutModeEnabled = true,

	NumberOfRounds = 4,
}

function RunTest()
	math.randomseed(5)	
	LuauClock.timeout(1):await()
	KnockoutModeEnabled = TestingSettings.KnockoutModeEnabled
	HasGameManager = false
	-- CountdownTime = TestingSettings.CountdownTime
	local FakePlayers: {FakePlayer} = {}
	local ActiveFakePlayers = {}
	for i = 1, TestingSettings.NumberOfPlayers do
		local FakePlayer = FakePlayer.new(`FakePlayer {i + 100}`, i + 100)
		table.insert(FakePlayers, FakePlayer)
		table.insert(ActiveFakePlayers, FakePlayer)
	end

	LuauClock.timeout(1):await()
	for _, FakePlayer in pairs(ActiveFakePlayers) do
		FakePlayer:EnterStartVolume()
	end

	MainRaceCountdownTimer = 2000
	MainCountdownRaceZoneLockoutTime = 1000
	LuauClock.timeout(0.5):await()
	RegisterList_Pressed(1)
	LuauClock.timeout(7):await()

	for _, FakePlayer in pairs(ActiveFakePlayers) do
		FakePlayer:ExitStartVolume()
	end
	LuauClock.timeout(1):await()
	StartGame_Pressed(1)
	LuauClock.timeout(0.5):await()
	for i = 1, TestingSettings.NumberOfRounds do
		LuauClock.timeout(1):await()
		for _, FakePlayer in pairs(ActiveFakePlayers) do
			FakePlayer:EnterStartVolume()
		end
		LuauClock.timeout(0.5):await()
		StartRound_Pressed(1)
		LuauClock.timeout((CountdownTime / 1000) + 2):await()
		-- LuauClock.timeout(15):await()
		for _, FakePlayer in pairs(ActiveFakePlayers) do
			FakePlayer:DoRace(TestingSettings.AverageTime, TestingSettings.AverageSpread)
		end
		LuauClock.timeout(1):await()
		for _, FakePlayer in pairs(ActiveFakePlayers) do
			FakePlayer:ExitStartVolume()
		end
		LuauClock.timeout(TestingSettings.MaxTimePerRound):await()
		if IsRacing then
			OnRaceFinished()
			LuauClock.timeout(1):await()
		end
	
		for _, FakePlayer in pairs(ActiveFakePlayers) do

			if ScoreboardEntries[FakePlayer.PlayerID] ~= nil then
				if ScoreboardEntries[FakePlayer.PlayerID].KnockedOut or ScoreboardEntries[FakePlayer.PlayerID].Disqualified then
					FakePlayer.HasBeenKnockedOut = true
				end
			end
		end
	
		local ActiveCopy = table.clone(ActiveFakePlayers)
		
		for _, FakePlayer in pairs(ActiveCopy) do
			if FakePlayer.HasBeenKnockedOut then
				table.remove(ActiveFakePlayers, table.find(ActiveFakePlayers, FakePlayer))
			end
		end
		
		if TestingSettings.RandomPlayersDropOut then
			for i = 1, TestingSettings.NumberOfDropOuts do
				local Index = math.random(1, #ActiveFakePlayers)
				local RandomPlayer = ActiveFakePlayers[Index]
				table.remove(ActiveFakePlayers, Index)
			end
		end

		StopRound_Pressed(1)
		-- return
	end
end