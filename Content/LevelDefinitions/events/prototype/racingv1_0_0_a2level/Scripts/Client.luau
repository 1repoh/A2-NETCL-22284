-- You can define external references to objects using
-- local Name: ComponentType
local EventReplicator: EventComponent = nil
local GetOffBlocker: PhysicalComponent = nil
local GetOnBlocker: PhysicalComponent = nil
function BeginPlay()
	EventReplicator.on_MulticastEventData.Listen(
		function(LuaData)
			log("EventReplicator.on_MulticastEventData.Listen")
			log(LuaData)
			log(`{LuaData.PlayerIndex} == {VRPawn.getLocalPlayerIndex()}`)
			log(`GetOff: {LuaData.ShowGetOff} GetOn: {LuaData.ShowGetOn}`)

			if LuaData.PlayerIndex == VRPawn.getLocalPlayerIndex() then
				if LuaData.ShowGetOff then
					GetOnBlocker:showLuaClientside()
					GetOffBlocker:hideLuaClientside()
					-- Do something
				elseif LuaData.ShowGetOn then
					GetOffBlocker:showLuaClientside()
					GetOnBlocker:hideLuaClientside()
					-- Do something
				else 
					GetOffBlocker:showLuaClientside()
					GetOnBlocker:showLuaClientside()
				end
			end
		end
	)
end

function Loop()
	-- log("Loop")
	-- local MyPlayerIndex = `{VRPawn.getLocalPlayerIndex()}`
	-- local PlayerIDsToGetOff = Gamemode.getStringConfigVariable("PlayersToGetOff")
	-- local PlayerIDsToGetOn = Gamemode.getStringConfigVariable("PlayersToGetOn")
	-- log(PlayerIDsToGetOff)
	-- log(PlayerIDsToGetOn)
	-- if PlayerIDsToGetOff == nil then
	-- 	return
	-- end

	-- local PlayersToGetOff = PlayerIDsToGetOff.split(",")
	-- for i = 1, #PlayersToGetOff do
	-- 	-- log(PlayersToGetOff[i])
	-- 	if PlayersToGetOff[i] == MyPlayerIndex then
	-- 		GetOffBlocker:showLuaClientside()
	-- 		GetOnBlocker:hideLuaClientside()
	-- 		return
	-- 	end
	-- end

	-- local PlayersToGetOn = PlayerIDsToGetOn.split(",")
	-- for i = 1, #PlayersToGetOn do
	-- 	-- log(PlayersToGetOff[i])
	-- 	if PlayersToGetOn[i] == MyPlayerIndex then
	-- 		GetOffBlocker:hideLuaClientside()
	-- 		GetOnBlocker:showLuaClientside()
	-- 		return
	-- 	end
	-- end

	-- GetOffBlocker:showLuaClientside()
	-- GetOnBlocker:showLuaClientside()
end
