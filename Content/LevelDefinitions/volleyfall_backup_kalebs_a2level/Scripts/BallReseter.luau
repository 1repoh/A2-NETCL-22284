local Target: PhysicalComponent = nil;
local BallSpawner: BallSpawnerComponent = nil;
local Trigger: PhysicalComponent = nil;
local Speaker: SpeakerComponent = nil;

function BeginPlay()
    Trigger.OnOverlapByDiscSimple.Listen(function()
        local Position = Target:getLocalPosition()
        BallSpawner:resetBallTo(Position)      
        BallSpawner:getSpawnedBall():setVelocity(Vector.new(0, 0, 0))
        Speaker:playSound("goal-sound")
    end)
end





