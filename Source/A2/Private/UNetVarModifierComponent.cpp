// @reconstructed
#include "UNetVarModifierComponent.h"
#include "A2LuauClasses.h"

// native thunk 0x1453304e0
// impl 0x145397230
void UNetVarModifierComponent::BindLuauClasses(ULuauVM* luauVM)
{
	// 0x145397230: the class table _G.NetVarModifier (LuaBridge beginClass; its members come from reflection here)
	if (lua_State* L = A2LuauClasses::StateOf(luauVM))
	{
		LuauBinding::EnsureGlobalClassTable(L, "NetVarModifier");
	}
}

// ctor 0x14538bd50 (shipping; ULuauBehavior() 0x1446c0250 first)
UNetVarModifierComponent::UNetVarModifierComponent()
{
	ComponentName = FString("netVarModifier"); // +0x360
}
