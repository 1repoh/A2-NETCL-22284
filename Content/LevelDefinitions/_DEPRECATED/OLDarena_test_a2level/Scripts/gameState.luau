-- External Definitions, Please do not touch
-- =================================
function Invoke_ResetScore(): () end;
tally = 0
-- =================================

function Delegate_CheckScore()
	if tally > 3 then 
		Invoke_ResetScore()
	end
end