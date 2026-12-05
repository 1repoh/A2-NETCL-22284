// @reconstructed
// NOTE: Not reconstructed. These bodies operate on NetVars' native value graph, which isn't in the project:
// NOTE:   UNetVar +0x48 uint32 node handle (low byte = pool select, >>16 = index), +0x50 owning UNetVarSystem*, +0x70 bool bound-to-system,
// NOTE:   +0x78 detached value ptr with its is-set flag at +0x80; UNetVarSystem node pools at +0x198 / +0x1B0 (pool chosen by the handle's low byte).
// NOTE:   Value nodes: +0x18 type id (indexes clone table qword_14957CD10 and destroy table qword_14957D570), +0x1A flag, +0x38 payload.
// NOTE:   GetValue reads the detached value if set, else the system node if bound, else returns the default. Clone = Make*(sub_1412CF6A0(this)) + copy of the value node.
// NOTE: Modeling this needs the FNetVarValue/node types first (see TODO(ida) addresses), so the bodies are TODOs, not guesses.
#include "UNumberNetVar.h"

// native thunk 0x14467e690
UNumberNetVar* UNumberNetVar::Clone()
{
	// TODO(ida 0x14463cef0): see NOTE
	return nullptr;
}

// native thunk 0x14467e810
float UNumberNetVar::GetValue()
{
	// TODO(ida): see NOTE; impl inlined in the exec thunk above
	return float();
}

// native thunk 0x14467ef00
UNumberNetVar* UNumberNetVar::MakeNumber(FName VariableName, float Value)
{
	// TODO(ida 0x144643120): see NOTE
	return nullptr;
}

// native thunk 0x14467f610
void UNumberNetVar::SetValue(float Value)
{
	// TODO(ida): see NOTE; impl inlined in the exec thunk above
}

// native thunk 0x14467f9c0
void UNumberNetVar::Subscribe(FUpdateEvent Event)
{
	// TODO(ida 0x1446413b0): see NOTE
}

