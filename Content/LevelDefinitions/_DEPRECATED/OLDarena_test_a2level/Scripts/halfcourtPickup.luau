-- External Definitions, Please do not touch
-- =================================
function Invoke_SetGoalColor(color: LinearColor): () end;
function Invoke_ResetGoalColor(resetBlocks: boolean): () end;
function Invoke_Enable(): () end;
function Invoke_Disable(): () end;

function Invoke_EnableTrigger(): () end;
function Invoke_DisableTrigger(): () end;

props = {
    arena = 0
}

-- =================================
function Delegate_OnDiscHitTrigger(playerID: number) 
    if props.arena == 1 then
        if not NetVarManager.Get():getBool("config/halfcourtMode1") then return end
    elseif props.arena == 2 then
        if not NetVarManager.Get():getBool("config/halfcourtMode2") then return end
    end
    log("Setting colors playerIndex: " .. playerID)

    if playerID == -1 then 
        Invoke_SetGoalColor(LinearColor(2, 2, 2, 1))
    else
       local player = VRPawn.GetPlayerByID(playerID)
       local renderer = player:getRenderer()

       local res = renderer:getHeadColor() * 2;
       Invoke_SetGoalColor(res)
    end
end

function Delegate_OnScored() 
    if props.arena == 1 then
        if not NetVarManager.Get():getBool("config/halfcourtMode1") then return end
    elseif props.arena == 2 then
        if not NetVarManager.Get():getBool("config/halfcourtMode2") then return end
    end
    Invoke_SetGoalColor(LinearColor(2, 2 ,2 , 1))
end

function Delegate_EnableToggle()
    log("Delegate_EnableToggle")
    Invoke_Enable()
end




function Delegate_EnableGamemode()
    if props.arena == 1 then
        NetVarManager.Get():setBool("config/halfcourtMode1", true)
    elseif props.arena == 2 then
        NetVarManager.Get():setBool("config/halfcourtMode2", true)
    end
    Invoke_EnableTrigger()
    Invoke_SetGoalColor(LinearColor(2, 2 ,2 , 1))
end

function Delegate_DisableGamemode()
    Invoke_ResetGoalColor(false)
    Invoke_DisableTrigger()
    if props.arena == 1 then
        NetVarManager.Get():setBool("config/halfcourtMode1", false)
    elseif props.arena == 2 then
        NetVarManager.Get():setBool("config/halfcourtMode2", false)
    end
end
