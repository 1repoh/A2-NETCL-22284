// @reconstructed
// NOTE: Exec thunk 0x14533e400 calls RequestServerTravel_Validate (vtable +0x4A8) then _Implementation (vtable +0x4B0);
// NOTE:   on failure it reports "RequestServerTravel_Validate" (RPC validation failure). No virtuals decomp exists for this class,
// NOTE:   so the _Validate / _Implementation bodies are still unknown. Left: TODO(ida) on both.
#include "UServerSwitcherComponent.h"

// native thunk 0x14533e400 (vtable slot 150)
void UServerSwitcherComponent::RequestServerTravel_Implementation(const FString& map)
{
	// TODO(ida vtable slot 150 of UServerSwitcherComponent): body not decompiled yet.
}

// vtable slot 149
bool UServerSwitcherComponent::RequestServerTravel_Validate(const FString& map)
{
	// TODO(ida vtable slot 149 of UServerSwitcherComponent): body not decompiled yet.
	return true;
}
