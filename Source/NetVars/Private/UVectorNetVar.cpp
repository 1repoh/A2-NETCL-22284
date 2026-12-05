// @reconstructed
// NOTE: Not reconstructed. These bodies operate on NetVars' native value graph, which isn't in the project:
// NOTE:   UNetVar +0x48 uint32 node handle (low byte = pool select, >>16 = index), +0x50 owning UNetVarSystem*, +0x70 bool bound-to-system,
// NOTE:   +0x78 detached value ptr with its is-set flag at +0x80; UNetVarSystem node pools at +0x198 / +0x1B0 (pool chosen by the handle's low byte).
// NOTE:   Value nodes: +0x18 type id (indexes clone table qword_14957CD10 and destroy table qword_14957D570), +0x1A flag, +0x38 payload.
// NOTE:   GetValue reads the detached value if set, else the system node if bound, else returns the default. Clone = Make*(sub_1412CF6A0(this)) + copy of the value node.
// NOTE: Modeling this needs the FNetVarValue/node types first (see TODO(ida) addresses), so the bodies are TODOs, not guesses.
#include "UVectorNetVar.h"

// native thunk 0x14467e6f0
UVectorNetVar* UVectorNetVar::Clone()
{
	// TODO(ida 0x14463d1d0): see NOTE
	return nullptr;
}

// native thunk 0x14467e9b0
FVector UVectorNetVar::GetValue()
{
	// TODO(ida): see NOTE; impl inlined in the exec thunk above
	return FVector();
}

// native thunk 0x14467f2b0
UVectorNetVar* UVectorNetVar::MakeVector(FName VariableName, const FVector& Value)
{
	// TODO(ida 0x144643240): see NOTE
	return nullptr;
}

// native thunk 0x14467f830
void UVectorNetVar::SetValue(const FVector& Value)
{
	// TODO(ida 0x14467f830): (mc helper #56) the thunk body is: if the detached value is set (byte +0x80), its node (+0x78) gets Value at +0x38;
	// if the ref is set (TOptional<FNetVarRef> at +0x28, is-set +0x70), NetVarSetVector(Ref, Value) (0x1446445a0, NetVarStore.h; its observer call
	// 0x144644659 is wired there). Blocked on declaring those UNetVar members (UNetVar.h, non-reflected, not done here).
}

// native thunk 0x14467fb80
void UVectorNetVar::Subscribe(FUpdateEvent Event)
{
	// TODO(ida 0x1446418d0): see NOTE
}

