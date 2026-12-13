-- External Definitions, Please do not touch
-- =========================================================================
local StartButton: BasicButtonComponent = nil
local EndButton: BasicButtonComponent = nil
local BallSpawner: BallSpawnerComponent = nil

TestingActive = false
SpeedToShootBall = 750

-- Called when this script starts up
function BeginPlay()
	StartButton.onButtonPressEvent.Listen(OnStartTestingButtonPress)
	EndButton.onButtonPressEvent.Listen(OnEndButtonPress)
end

function OnStartTestingButtonPress(): ()
	TestingActive = true
	ContinueTesting()
end

function ContinueTesting(): ()
	Promise.new(function () 
		if (TestingActive) then
			if (SpeedToShootBall > 3000) then
				SpeedToShootBall = 750
			end
			BallSpawner:spawnBall(false, Vector.new(0,0,0))
    		local Ball = BallSpawner:getSpawnedBall()
			Ball:freeze(true)
			LuauClock.timeout(2):await()
			Ball:unFreeze(true)
    		Ball:setVelocity(BallSpawner:getForwardVectorLuau() * SpeedToShootBall)
			SpeedToShootBall = SpeedToShootBall + 500
       	 	LuauClock.timeout(5):await()
			ContinueTesting()
		end
    end )
end

function OnEndButtonPress(): ()
	TestingActive = false
end