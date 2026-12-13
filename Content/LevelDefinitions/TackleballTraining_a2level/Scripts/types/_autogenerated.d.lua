declare function log(message: any): ()
type Delegate<T...> = {
	listen: (fn: (T...) -> ()) -> ()
}
export type float = number



export type double = number

export type int = number

export type uint8 = number

export type uint16 = number

export type uint32 = number

export type int8 = number

export type int16 = number

export type int32 = number

export type UInt8Value = number

export type bool = boolean

-- A simple Vector type which holds 3 Numbers, X+ is Forward, Y+ is Right, Z+ is Up
declare class Vector
	-- The X Component of the Vector, Positive is Forward
	X: number
	-- The Y Component of the Vector, Positive is Right
	Y: number
	-- The Z Component of the Vector, Positive is Up
	Z: number
	function __tostring (self): string
	function __mul (self, rhs: number): Vector
	function __add (self, rhs: Vector): Vector
	function __sub (self, rhs: Vector): Vector
	function __div (self, rhs: number): Vector
	function __unm (self): nil
	function __len (self): nil
end

declare Vector: {
	-- Up vector (0,0,1)
	Up: Vector,
	-- down vector (0,0,-1)
	Down: Vector,
	-- Left vector (0,-1,0)
	Left: Vector,
	-- Right vector (0,1,0)
	Right: Vector,
	-- Forward vector (1,0,0)
	Forward: Vector,
	-- Backward vector (-1,0,0)
	Back: Vector,
	-- Construct a new Vector using 3 numbers
	New: (X: number, Y: number, Z: number) -> Vector,
	-- Construct a new Vector using 3 numbers
	new: (X: number, Y: number, Z: number) -> Vector,
}

-- A simple Quaternion type which holds 4 Numbers
declare class New_Quat
	-- The X Component of the Quaternion
	X: number
	-- The Y Component of the Quaternion
	Y: number
	-- The Z Component of the Quaternion
	Z: number
	-- The W Component of the Quaternion
	W: number
	function __tostring (self): string
	function __mul (self, Rhs: New_Quat): New_Quat
	function __eq (self, Rhs: New_Quat): boolean
end

declare New_Quat: {
	-- The X Component of the Quaternion
	Identity: New_Quat,
	-- Create a new Quaternion
	New: (X: number, Y: number, Z: number, W: number) -> New_Quat,
	-- Convert a vector of float Euler angles (in degrees) into a Quaternion.
	FromEuler: (X: number, Y: number, Z: number, W: number) -> New_Quat,
	-- Return the Quaternion orientation corresponding to the direction in which the vector points.
	FromDirection: (FromDirection: Vector) -> New_Quat,
	Slerp: () -> nil,
}

export type String = string

export type Text = string

-- Goal Info
declare class GoalInfo
	scoringTeam: int32
	velocity: Vector
	distance: float
	goalPosition: Vector
	playerScored: String
	goalPoints: int32
	bounces: int32
	passes: int32
	playerScoredTeam: int32
	timestamp: double
end

declare GoalInfo: {
	-- Constructor
	New: (scoringTeam: int32, velocity: Vector, distance: float, goalPosition: Vector, playerScored: String, goalPoints: int32, bounces: int32, passes: int32, playerScoredTeam: int32, timestamp: double) -> GoalInfo,
}

-- A2Object
declare class A2Object
	-- Get Game Position
	function GetGamePosition (self): Vector
end

-- Ball Spawner Component
declare class BallSpawnerComponent
	-- Magic Documentation for Disc property on BallSpawnerComponent
	Disc: DiscEntity
	ListenForBallGrounded: bool
	DiscWasSpawned: {
		Listen: (callback: () -> ()) -> number,
	}
	OnBallGrounded: {
		Listen: (callback: () -> ()) -> number,
	}
	-- Spawn a ball for a player that only they can interact with
	function SpawnSinglePersonalBall (self, PlayerIndex: int32): nil
	-- Spawn a ball for a player that only they can interact with
	function SpawnPersonalBall (self, PlayerIndex: int32, bShouldKillOtherPersonalBalls: bool, bCanSpawnMany: bool): DiscEntity
	-- Spawn Ball
	function SpawnBall (self, CanSpawnMany: bool): nil
	-- Smooth Reset Ball
	function SmoothResetBall (self): nil
	-- Reset Ball To
	function ResetBallTo (self, Position: Vector): nil
	-- Kill Personal Ball Using Disc
	function KillPersonalBallUsingDisc (self, DiscToDestroy: DiscEntity): nil
	-- Kill Personal Ball
	function KillPersonalBall (self, PlayerIndex: int32): nil
	-- Kill Ball
	function KillBall (self, Index: int32): nil
	-- Get Spawned Ball
	function GetSpawnedBall (self): DiscEntity
	-- Disc Was Hit
	function DiscWasHit (self): nil
	-- Begin Listening for Ball Grounded
	function BeginListeningForBallGrounded (self): nil
end

-- Disc Entity
declare class DiscEntity
	-- Un Freeze
	function UnFreeze (self, reenableSimulation: bool): nil
	-- Set Velocity
	function SetVelocity (self, vel: Vector): nil
	-- Set Owner Server
	function SetOwnerServer (self): nil
	-- Set Angular Velocity
	function SetAngularVelocity (self, vel: Vector): nil
	-- Get Disc Velocity
	function GetDiscVelocity (self): Vector
	-- Freeze
	function Freeze (self, hideOutline: bool): nil
	-- Add Spin
	function AddSpin (self, speed: int32): nil
	-- Add Smooth Offset
	function AddSmoothOffset (self, offset: Vector): nil
end

-- Event Component
declare class EventComponent
	ServerEvent: {
		Listen: (callback: (IntegerArg: int32) -> ()) -> number,
	}
	EventCompleted: {
		Listen: (callback: (Disc: DiscEntity) -> ()) -> number,
	}
	-- Trigger Event with Int
	function TriggerEventWithInt (self, IntegerArg: int32): nil
	-- Get Local Position
	function GetLocalPosition (self): Vector
	-- Event Complete with Disc Argument
	function EventCompleteWithDiscArgument (self, Disc: DiscEntity): nil
end

-- Game State Manager Component
declare class GameStateManagerComponent
	GetArenaWalls: {
		Listen: (callback: () -> ()) -> number,
	}
	GetScoreboards: {
		Listen: (callback: () -> ()) -> number,
	}
	-- Update Game State
	function UpdateGameState (self, newState: uint8): nil
end

-- Game Time Component
declare class GameTimeComponent
	onGetGameTime: {
		Listen: (callback: (gameSeconds: double, gameMinutes: double) -> ()) -> number,
	}
	OnGetSoundManager: {
		Listen: (callback: () -> ()) -> number,
	}
	onGetCountdownTime: {
		Listen: (callback: (gameSeconds: double, gameBegun: bool) -> ()) -> number,
	}
	OnTimerStopped: {
		Listen: (callback: () -> ()) -> number,
	}
	OnCountdownEnd: {
		Listen: (callback: () -> ()) -> number,
	}
	-- Timer End
	function TimerEnd (self): nil
	-- Stop Timer
	function StopTimer (self): nil
	-- Set Round Time
	function SetRoundTime (self, ms: double): nil
	-- Set Game Time Running
	function SetGameTimeRunning (self, running: bool): nil
	-- Set Countdown Running
	function SetCountdownRunning (self, running: bool): nil
	-- Reset Timer
	function ResetTimer (self): nil
	-- Pause Timer
	function PauseTimer (self): nil
	-- Lua Stop Countup
	function LuaStopCountup (self): nil
	-- Lua Start Countup
	function LuaStartCountup (self): nil
	-- Lua Start Countdown
	function LuaStartCountdown (self, countdownMs: float): nil
	-- Lua Skip Countdown
	function LuaSkipCountdown (self): nil
	-- Lua Set Round Time
	function LuaSetRoundTime (self, ms: float): nil
	-- Lua Set Game Begun
	function LuaSetGameBegun (self, begun: bool): nil
	-- Get Ms in Game Clock
	function GetMsInGameClock (self): float
	-- Get Game Time
	function GetGameTime (self): Text
	-- Get Game Seconds
	function GetGameSeconds (self): Text
	-- Get Game Minutes
	function GetGameMinutes (self): Text
	-- Get Countdown Seconds
	function GetCountdownSeconds (self): Text
	-- Get Countdown Minutes
	function GetCountdownMinutes (self): Text
	-- Game Start Timer
	function GameStartTimer (self): nil
end

-- Goal Component
declare class GoalComponent
	BlueprintOnEffectOn: {
		Listen: (callback: () -> ()) -> number,
	}
	BlueprintOnEffectOff: {
		Listen: (callback: () -> ()) -> number,
	}
	SetNeutralGoalieBlocks: {
		Listen: (callback: () -> ()) -> number,
	}
	PlaySound: {
		Listen: (callback: () -> ()) -> number,
	}
	SetGoalShape: {
		Listen: (callback: (goalShape: int32) -> ()) -> number,
	}
	OnGoalScored: {
		Listen: (callback: (goalInfo: GoalInfo) -> ()) -> number,
	}
end

-- Physical Component
declare class PhysicalComponent
	OnHitByDisc: {
		Listen: (callback: (Disc: DiscEntity) -> ()) -> number,
	}
	OnOverlapByDisc: {
		Listen: (callback: (Disc: DiscEntity) -> ()) -> number,
	}
	OnOverlapByPlayer: {
		Listen: (callback: (PlayerIndex: int32) -> ()) -> number,
	}
	OnOverlapByDiscSimple: {
		Listen: (callback: () -> ()) -> number,
	}
	OnOverlapEndByDiscSimple: {
		Listen: (callback: () -> ()) -> number,
	}
	OnTwoWayOverlapByDisc: {
		Listen: (callback: () -> ()) -> number,
	}
	OnOverlapByPlayerSimple: {
		Listen: (callback: () -> ()) -> number,
	}
	OnOverlapByPlayerClientside: {
		Listen: (callback: () -> ()) -> number,
	}
	OnOverlapEndByPlayerSimple: {
		Listen: (callback: () -> ()) -> number,
	}
	OnOverlapByPlayerServer: {
		Listen: (callback: (PlayerIndex: int32) -> ()) -> number,
	}
	-- Show Lua Clientside
	function ShowLuaClientside (self): nil
	-- Tooltips
	function ShowLua (self): nil
	-- Set Trigger Collision
	function SetTriggerCollision (self): nil
	-- Set Default Collision
	function SetDefaultCollision (self): nil
	-- Hide Lua Clientside
	function HideLuaClientside (self): nil
	-- Hide Lua
	function HideLua (self): nil
	-- Get Local Position
	function GetLocalPosition (self): Vector
	-- Disable Collision Lua
	function DisableCollisionLua (self): nil
end

-- Score Component
declare class ScoreComponent
	onScored: {
		Listen: (callback: (goalInfo: GoalInfo) -> ()) -> number,
	}
	updateFastestGoal: {
		Listen: (callback: (goalSpeed: Vector, playerScored: String, scoringTeam: int32) -> ()) -> number,
	}
	updateLongestGoal: {
		Listen: (callback: (goalDistance: float, playerScored: String, scoringTeam: int32) -> ()) -> number,
	}
	updateBouncesGoal: {
		Listen: (callback: (bounces: int32, playerScored: String, scoringTeam: int32) -> ()) -> number,
	}
	updatePassesGoal: {
		Listen: (callback: (passes: int32, playerScored: String, scoringTeam: int32) -> ()) -> number,
	}
	-- Set Team Points
	function SetTeamPoints (self, teamIndex: int32, points: int32): nil
	-- Reset Score
	function ResetScore (self): nil
	-- Red Test
	function RedTest (self): nil
	-- Increment Score Red
	function IncrementScoreRed (self): nil
	-- Increment Score Blue
	function IncrementScoreBlue (self): nil
	-- Blueprint functions
	function IncrementScore (self, goalInfo: GoalInfo): nil
	-- Blue print callable functions
	function GetTeamPoints (self, teamIndex: int32): int32
	-- Decrement Score Red
	function DecrementScoreRed (self): nil
	-- Decrement Score Blue
	function DecrementScoreBlue (self): nil
	-- Blue Test
	function BlueTest (self): nil
end

-- Spectator Camera
declare class SpectatorCamera
	-- Targets for Position, Rotation, and FOV
	cameraPosition: Vector
	fieldOfView: float
	followedCamera: SpectatorCamera
	-- Look At
	function LookAt (self, pos: Vector): nil
	-- Is Transitioning
	function IsTransitioning (self): bool
	-- Is Followed
	function IsFollowed (self): bool
	-- Get Transform
	--function GetTransform (self): CameraTransform
	-- Get Smoothed Transform
	--function GetSmoothedTransform (self): Transform
	-- Follow Camera
	function FollowCamera (self, camera: SpectatorCamera): nil
end

-- Team Change Component
declare class TeamChangeComponent
	TeamSize: int32
	TeamMaxSize: int32
	TeamSizeIncreased: {
		Listen: (callback: () -> ()) -> number,
	}
	TeamSizeDecreased: {
		Listen: (callback: () -> ()) -> number,
	}
end

-- Ticket Manager
declare class TicketManager
end

-- Ticket Manager Spawner Component
declare class TicketManagerSpawnerComponent
	-- Kill Ticket Manager
	function KillTicketManager (self): nil
	-- Get Spawned Ticket Manager
	function GetSpawnedTicketManager (self): TicketManager
end

-- Timer Component
declare class TimerComponent
	Finished: {
		Listen: (callback: () -> ()) -> number,
	}
	Finished2: {
		Listen: (callback: () -> ()) -> number,
	}
	-- Stop and Reset Timer
	function StopAndResetTimer (self): nil
	-- Start Count Up from Zero
	function StartCountUpFromZero (self): nil
	-- Start
	function Start (self, length: float): nil
end

-- Toggleable Component
declare class ToggleableComponent
	isEnabled: bool
	-- Lua Enable
	function LuaEnable (self): nil
	-- Lua Disable
	function LuaDisable (self): nil
end

-- BP Speaker LE
declare class SpeakerComponent
	-- Play Sound
	function PlaySound (self, Sound_Name: String): nil
end

-- BP Floor Panel B LE
declare class FloorPanelBComponent
	TileDestroyed: {
		Listen: (callback: () -> ()) -> number,
	}
	-- Reset Panel
	function ResetPanel (self): nil
end

