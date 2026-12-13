-- External Definitions, Please do not touch
-- =================================
function Invoke_OnDebugPressEvent(): () end

function Invoke_OnButtonPress(): () end
-- =================================

function Debug_PressButton()
    Invoke_OnDebugPressEvent()
    Invoke_OnButtonPress()
end

function Delegate_OnPress()
    Invoke_OnButtonPress()
end
