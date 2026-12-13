-- External Definitions, Please do not touch
-- =================================
function Invoke_SetGoalColor(color: Color): () end;
function Invoke_Enable(): () end;
function Invoke_Disable(): () end;
function Invoke_OnDiscHitTrigger(playerID: number): () end;

props = {
	team = 0
}
-- ================================= .3=77

local isEnabled = false
function Delegate_OnOverlapByDisc(disc: DiscEntity)
    if not isEnabled then return end
    Invoke_OnDiscHitTrigger(disc.networkedLastPlayerToHoldThis)
end


function Delegate_EnableToggle()
    log("Delegate_EnableToggle")
    Invoke_Enable()
end


function Delegate_DisableToggle()
    log("Delegate_DisableToggle")
    Invoke_Disable()
end

function Delegate_OnEnable()
    isEnabled = true
    Invoke_Enable()
end


function Delegate_OnDisable()
    isEnabled = false
    Invoke_Disable()
end