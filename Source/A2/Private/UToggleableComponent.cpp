// @reconstructed
// NOTE: Done: control flow of LuaEnable (0x1453a8dc0), LuaDisable (0x1453a8c90), BindLuauClasses (0x145397900).
// NOTE: Left (Luau binding layer not reconstructed; same TODO pattern as UGameTimeComponent/UGoalComponent):
// NOTE:   the ULuauBehavior +0x288 net-field write (0x14463fe20 field lookup + 0x1446443b0 bool set) and the Luau VM calls.
// NOTE:   ULuauBehavior game-virtual overrides (not declared by ULuauBehavior yet):
// NOTE:   slot 195 0x1453aedb0: reads Luau field "isEnabled" (+0x288); if it differs from isEnabled, stores it and broadcasts
// NOTE:     BlueprintOnEnabled (true) / BlueprintOnDisabled (false);
// NOTE:   slot 199 0x145391110: Super thunk; slots 202 0x1453a4110 / 203 0x1453a88e0: "Properties" schema builders (shared bodies)
// NOTE:     that also reference "onCooldown" / "buttonText".
#include "UToggleableComponent.h"

// native thunk 0x14534dac0, impl 0x145397900
void UToggleableComponent::BindLuauClasses(ULuauVM* luauVM)
{
	// TODO(ida 0x145397900): on the VM's lua_State (luauVM +0x458): lua_getfield(L, LUA_GLOBALSINDEX, "_G") (0x144627770),
	//   create/get the class table "Toggleable" under it (0x145388c20), then pop both temporary stack slots
	//   (0x144627a50 / 0x1446277b0 = lua_settop / lua_remove pattern). Needs the Luau binding layer.
}

// native thunk 0x145351600, impl 0x1453a8c90
void UToggleableComponent::LuaDisable()
{
	// TODO(ida 0x14463fe20 + 0x1446443b0): Luau net field "isEnabled" (ULuauBehavior +0x288) = false
}

// native thunk 0x145351620, impl 0x1453a8dc0
void UToggleableComponent::LuaEnable()
{
	// TODO(ida 0x14463fe20 + 0x1446443b0): Luau net field "isEnabled" (ULuauBehavior +0x288) = true
}
