
-- External Definitions, Please do not touch
-- =================================
function Invoke_LoadLevel(level): () end
function Invoke_LoadBubble(bubble): () end
function Invoke_LoadWalls(variant): () end
function Invoke_LoadTunnels(variant): () end


-- =================================

function BeginPlay()
end

function Delegate_OnLevelSwapToLayout1()
    Invoke_LoadLevel("_Geo_Layout_1")
end

function Delegate_OnLevelSwapToLayout2()
    Invoke_LoadLevel("_Geo_Layout_2")
end

function Delegate_OnLevelSwapToLayout3()
    Invoke_LoadLevel("_Geo_Layout_3")
end

function Delegate_OnLevelSwapToLayout3GrabHandles()
    Invoke_LoadLevel("_Geo_Layout_3_GrabHandles")
end

function Delegate_OnLevelSwapToLayout4()
    Invoke_LoadLevel("_Geo_Layout_4")
end

function Delegate_OnLevelSwapToLayout5()
    Invoke_LoadLevel("_Geo_Layout_5")
end

function Delegate_OnLoadWalls()
    --Invoke_LoadWalls(true)
end

function Delegate_OnUnloadWalls()
    --Invoke_LoadWalls(false)
end

function Delegate_OnLoadWalls1()
    Invoke_LoadWalls("_Walls1")
end

function Delegate_OnLoadWalls2()
    Invoke_LoadWalls("_Walls2")
end

function Delegate_OnLoadTunnelsA()
    Invoke_LoadTunnels("_Tunnels1")
end

function Delegate_OnLoadTunnelsB()
    Invoke_LoadTunnels("_Tunnels2")
end