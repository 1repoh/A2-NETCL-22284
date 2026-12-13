-- External Definitions, Please do not touch
-- =================================
function Invoke_SpawnPasser(): () end

function Invoke_KillPasser(): () end

function Invoke_OnPassThrown(): () end

function Invoke_StartBasicTimer(number): () end

props = {
    spawnOnStart = false
}


-- =================================
isPasserSpawned = false
isDiscCaught = false
practiceCaughtDisc = DiscEntity.nilValue
practicePassingPlayer = VRPawn.nilValue
currentPlayerPosition = Vec3.nilValue
currentPlayerVelocity = Vec3.nilValue
playerIndex = -1

function BeginPlay()
    if props.spawnOnStart then
        Invoke_SpawnPasser()
    end
end

function Delegate_TogglePasser(): ()
    if not isPasserSpawned then
        Invoke_SpawnPasser()
        isPasserSpawned = true

    else
        Invoke_KillPasser()
        isPasserSpawned = false
    end
end

function Delegate_OnCatch(caughtDisc: DiscEntity, passingPlayer: VRPawn): ()
    if not isDiscCaught then
        playerIndex = caughtDisc.networkedLastPlayerToHoldThis
        practiceCaughtDisc = caughtDisc
        practiceCaughtDisc:freeze(false)
        isDiscCaught = true
        Invoke_StartBasicTimer(1)
    end
end

function Delegate_BasicTimerFinished()
    if isDiscCaught then
        if playerIndex == -1 then
            practicePassingPlayer = VRPawn.GetLocalPlayer()
            currentPlayerPosition = VRPawn.GetLocalPosition()
            currentPlayerVelocity = VRPawn.GetLocalVelocity()
        else
            practicePassingPlayer = VRPawn.GetPlayerByID(playerIndex)
            currentPlayerPosition = VRPawn.GetPositionByID(playerIndex)
            currentPlayerVelocity = VRPawn.GetVelocityByID(playerIndex)
        end
        local currentDiscPosition = practiceCaughtDisc.discPosition
        local distanceToPlayer = currentPlayerPosition - currentDiscPosition
        local directionToPlayer = distanceToPlayer:length()
        local speedModifierByDirection = directionToPlayer * 1
        local randomizedSpeed = math.random(600, 1000) + speedModifierByDirection
        local timeOfFlight = directionToPlayer / randomizedSpeed;
        local predictedPlayerVelocity = currentPlayerVelocity * timeOfFlight
        local predictedPlayerPosition = currentPlayerPosition + predictedPlayerVelocity
        local predictedThrowDirection = predictedPlayerPosition - currentDiscPosition
        predictedThrowDirection:normalize(1)
        practiceCaughtDisc:unFreeze(true)
        local throwVelocity = predictedThrowDirection * randomizedSpeed
        practiceCaughtDisc:setVelocity(throwVelocity)
        isDiscCaught = false
        Invoke_StartBasicTimer(2)
    else
        Invoke_OnPassThrown()
    end
end