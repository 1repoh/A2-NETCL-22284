
-- External Definitions, Please do not touch
-- =================================
function Invoke_SpawnBall(boolean): () end
function Invoke_SmoothResetBall(): () end
function Invoke_KillBall(number): () end

props = {
    ballSpawnOnStart = true
}


-- =================================
isBallSpawned = false

function BeginPlay()
    log(props)
    if props.ballSpawnOnStart then
        Invoke_SpawnBall(false)
    end
end

function Delegate_ResetBallToSpawn(): ()
    Invoke_SpawnBall(false)
end

function Delegate_SmoothResetBallToSpawn(): ()
    Invoke_SmoothResetBall()
end

function Delegate_SpawnManyBall(canSpawnMany: boolean): ()
    Invoke_SpawnBall(canSpawnMany)
end

function Delegate_KillManyBall(index: number): ()
    Invoke_KillBall(index)
end

function Delegate_ToggleBall(): ()
    if not isBallSpawned then
        Invoke_SpawnBall()
        isBallSpawned = true

    else
        Invoke_KillBall()
        isBallSpawned = false
    end
end