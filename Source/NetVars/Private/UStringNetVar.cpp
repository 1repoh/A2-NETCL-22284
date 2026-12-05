// @reconstructed
// NOTE: Not reconstructed. These bodies operate on NetVars' native value graph, which isn't in the project:
// NOTE:   UNetVar +0x48 uint32 node handle (low byte = pool select, >>16 = index), +0x50 owning UNetVarSystem*, +0x70 bool bound-to-system,
// NOTE:   +0x78 detached value ptr with its is-set flag at +0x80; UNetVarSystem node pools at +0x198 / +0x1B0 (pool chosen by the handle's low byte).
// NOTE:   Value nodes: +0x18 type id (indexes clone table qword_14957CD10 and destroy table qword_14957D570), +0x1A flag, +0x38 payload.
// NOTE:   GetValue reads the detached value if set, else the system node if bound, else returns the default. Clone = Make*(sub_1412CF6A0(this)) + copy of the value node.
// NOTE: Modeling this needs the FNetVarValue/node types first (see TODO(ida) addresses), so the bodies are TODOs, not guesses.
#include "UStringNetVar.h"

// native thunk 0x14467e6c0
UStringNetVar* UStringNetVar::Clone()
{
	// TODO(ida 0x14463d060): see NOTE
	return nullptr;
}

// native thunk 0x14467e880
FString UStringNetVar::GetValue()
{
	// TODO(ida): see NOTE; impl inlined in the exec thunk above
	return FString();
}

// native thunk 0x14467f090
UStringNetVar* UStringNetVar::MakeString(FName VariableName, const FString& Value)
{
	// TODO(ida 0x1446431b0): see NOTE
	return nullptr;
}

// native thunk 0x14467f6c0
void UStringNetVar::SetValue(const FString& Value)
{
	// TODO(ida): see NOTE; impl inlined in the exec thunk above
}

// native thunk 0x14467faa0
void UStringNetVar::Subscribe(FUpdateEvent Event)
{
	// TODO(ida 0x144641540): see NOTE
}

