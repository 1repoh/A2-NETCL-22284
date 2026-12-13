-- External Definitions, Please do not touch
-- =================================
function Invoke_TriggerEvent(): () end;
-- =================================

function Delegate_InvokeOnServer(): () 
    Invoke_TriggerEvent()
end

function BeginPlay(): () 
    -- Invoke_TriggerEvent()
end