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

declare class Vector
	 x: float
	 y: float
	 z: float
	function __mul (self, rhr: float): Vector
	function __add (self, rhr: Vector): Vector
	function __sub (self, rhr: Vector): Vector
	function __div (self, rhr: float): Vector
	function __unm (self, rhr: Vector): Vector
	function __len (self, rhr: Vector): Vector
end

declare Vector: {
	new: (x: float, y: float, z: float) -> Vector,
}

export type String = string

export type Text = string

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

declare class BallSpawnerComponent
	disc: DiscEntity
	ListenForBallGrounded: bool
	DiscWasSpawned: {
		Listen: (callback: () -> ()) -> number,
	}
	OnBallGrounded: {
		Listen: (callback: () -> ()) -> number,
	}
	function SpawnBall (self, canSpawnMany: bool): nil
	function SmoothResetBall (self): nil
	function KillBall (self, index: int32): nil
	function GetSpawnedBall (self): DiscEntity
	function DiscWasHit (self): nil
end

declare class DiscEntity
	slotID: String
	function UnFreeze (self, reenableSimulation: bool): nil
	function SetVelocity (self, vel: Vector): nil
	function SetAngularVelocity (self, vel: Vector): nil
	function GetDiscVelocity (self): Vector
	function GetDiscPasses (self): int32
	function GetDiscBounces (self): int32
	function Freeze (self, hideOutline: bool): nil
	function AddSpin (self, speed: int32): nil
	function AddSmoothOffset (self, offset: Vector): nil
end

declare class GameStateManagerComponent
	GetArenaWalls: {
		Listen: (callback: () -> ()) -> number,
	}
	GetScoreboards: {
		Listen: (callback: () -> ()) -> number,
	}
	function UpdateGameState (self, newState: uint8): nil
end

declare class GameTimeComponent
	countdownRunning: bool
	swapScoreSides: bool
	currentCountdownTime: double
	currentCountupTime: double
	totalTimeInGameTimeRounded: double
	totalTimeInCountdown: double
	totalTimeInCountup: double
	currentGameTime: double
	gameBegun: bool
	countupRunning: bool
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
	function TimerEnd (self): nil
	function StopTimer (self): nil
	function SetRoundTime (self, ms: double): nil
	function SetGameTimeRunning (self, running: bool): nil
	function SetCountdownRunning (self, running: bool): nil
	function ResetTimer (self): nil
	function PauseTimer (self): nil
	function LuaStopCountup (self): nil
	function LuaStartCountup (self): nil
	function LuaStartCountdown (self, countdownMs: float): nil
	function LuaSkipCountdown (self): nil
	function LuaSetRoundTime (self, ms: float): nil
	function LuaSetGameBegun (self, begun: bool): nil
	function GetMsInGameClock (self): float
	function GetGameTime (self): Text
	function GetGameSeconds (self): Text
	function GetGameMinutes (self): Text
	function GetCountdownSeconds (self): Text
	function GetCountdownMinutes (self): Text
	function GameStartTimer (self): nil
end

declare class GoalComponent
	team: int32
	shape: int32
	goalTeamIndex: int32
	inGoal: bool
	goalEnabled: bool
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
	function ShowLua (self): nil
	function SetTriggerCollision (self): nil
	function SetDefaultCollision (self): nil
	function HideLua (self): nil
	function DisableCollisionLua (self): nil
end

declare class ScoreComponent
	combineScores: bool
	teamCount: int32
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
	function SetTeamPoints (self, teamIndex: int32, points: int32): nil
	function ResetScore (self): nil
	function RedTest (self): nil
	function IncrementScoreRed (self): nil
	function IncrementScoreBlue (self): nil
	function IncrementScore (self, goalInfo: GoalInfo): nil
	function GetTeamPoints (self, teamIndex: int32): int32
	function DecrementScoreRed (self): nil
	function DecrementScoreBlue (self): nil
	function BlueTest (self): nil
end

declare class TimerComponent
	Finished: {
		Listen: (callback: () -> ()) -> number,
	}
	Finished2: {
		Listen: (callback: () -> ()) -> number,
	}
	function Start (self, length: float): nil
end

declare class ToggleableComponent
	isEnabled: bool
	BlueprintOnOpened: {
		Listen: (callback: () -> ()) -> number,
	}
	BlueprintOnClosed: {
		Listen: (callback: () -> ()) -> number,
	}
	function LuaEnable (self): nil
	function LuaDisable (self): nil
end

declare class VolleyBall_FloorPanelB_LE_C
	IsActive: bool
	PanelIndex: int32
	TileDestroyed: {
		Listen: (callback: () -> ()) -> number,
	}
	function ResetVolleyBallPanel (self): nil
	function TileDestroyed__DelegateSignature (self): nil
end

