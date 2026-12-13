-- External Definitions, Please do not touch
-- =================================
function Invoke_CheckScore(): () end
function Invoke_LuaSetRoundTime(milliSeconds: number): () end

function Invoke_GameStartTimer(): () end
function Invoke_ResetTimer(): () end
function Invoke_PauseTimer(): () end

function Invoke_IncTeam0Score(team: number): () end
function Invoke_IncTeam1Score(team: number): () end
function Invoke_SetTeam0Score(team: number): () end
function Invoke_SetTeam1Score(team: number): () end
-- =================================


function Delegate_SetMaxTime(milliSeconds: number) 
    log("Settting Max Time " .. milliSeconds)
    Invoke_LuaSetRoundTime(milliSeconds)
end