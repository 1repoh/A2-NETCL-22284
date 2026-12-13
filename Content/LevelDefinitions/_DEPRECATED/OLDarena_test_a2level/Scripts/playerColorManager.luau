function Delegate_LocallyJoinRedTeam() 
    VRPawn.GetLocalPlayer():setHeadColor(LinearColor(1,0,0,1))
end
function Delegate_LocallyJoinBlueTeam() 
    VRPawn.GetLocalPlayer():setHeadColor(LinearColor(0,0,1,1))
end
function Delegate_LocallyJoinYellowTeam() 
    VRPawn.GetLocalPlayer():setHeadColor(LinearColor(1,1,0,1))
end
function Delegate_LocallyJoinGreenTeam() 
    VRPawn.GetLocalPlayer():setHeadColor(LinearColor(0,1,0,1))
end