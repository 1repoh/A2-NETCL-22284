-- External Definitions, Please do not touch
-- =================================
function Invoke_GameStartTimer(): () end
function Invoke_ResetTimer(): () end
function Invoke_PauseTimer(): () end
function Invoke_LuaStartCountdown(number): () end
function Invoke_LuaSetGameBegun(boolean): () end
function Invoke_LuaStartCountup(): () end
function Invoke_LuaStopCountup(): () end

function Invoke_LuaSkipCountdown(): () end
function Delegate_LuaSkipCountdown(): () end

function Delegate_GameStartTimer(): () end
function Delegate_ResetTimer(): () end
function Delegate_PauseTimer(): () end
function Delegate_LuaStartCountdown(number): () end
function Delegate_LuaSetGameBegun(boolean): () end
function Delegate_LuaSetRoundTime(number): () end
function Delegate_LuaStartCountup(): () end
function Delegate_LuaStopCountup(): () end

function Invoke_TimerEnd(): () end
function Delegate_TimerEnd(): () end

function Invoke_CountdownEnd(): () end
function Delegate_CountdownEnd(): () end

function Delegate_SetMaxTime(milliSeconds: number): () end
function Invoke_SetMaxTime(milliSeconds: number): () end

function Delegate_IncrementScore(team: number, score: number, discPos: Vec3): () end
function Invoke_IncrementScore(team: number, score: number, discPos: Vec3): () end

function Invoke_ResetScore(): () end
function Delegate_ResetScore(): () end
-- =================================
