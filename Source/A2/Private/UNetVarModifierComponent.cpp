// @wip NOT COMPLETE: body needs the Luau VM bindings (lua_getfield/_G table walk 0x145397230, Luau library cluster)
// NOTE: First pass. BindLuauClasses (0x145397230) only does Luau stack work (pushes _G, registers the "NetVarModifier" class
// NOTE: table via 0x145387910, then pops), so it stays a TODO until the Luau binding helpers are declared.
#include "UNetVarModifierComponent.h"

// native thunk 0x1453304e0
// impl 0x145397230
void UNetVarModifierComponent::BindLuauClasses(ULuauVM* luauVM)
{
	// TODO(ida 0x145397230): luauVM state (+0x458): lua_getfield(L, LUA_GLOBALSINDEX, "_G") (0x144627770);
	// register class "NetVarModifier" (0x145387910); pop the extra stack slots (0x1446277b0 / 0x144627a50).
}
