// @reconstructed
// NOTE: GetSubNumber / GetSubObject share the folded thunk 0x14467e720, which consumes Name and returns null in shipping.
#include "UObjectNetVar.h"

// native thunk 0x14467e590: the variable's detached node is moved into this object's node (FNetworkedObject add child 0x14463c400:
// Children.Add, ChildIndices.Add(Name, Index)).
void UObjectNetVar::AddVariable(UNetVar* Variable)
{
	FNetworkedVariable* Node = GetValueNode();
	if (Variable == nullptr || Node == nullptr || Node->Type != GNetVarTypeId_Object || !Variable->LocalNode.IsSet() || !Variable->LocalNode.GetValue().IsValid())
	{
		return;
	}
	FNetworkedObject* Object = static_cast<FNetworkedObject*>(Node);
	FNetVarNodePtr Child = MoveTemp(Variable->LocalNode.GetValue());
	Variable->LocalNode.Reset();
	const FName ChildName = Child->Name;
	const int32 Index = Object->Children.Add(MoveTemp(Child));
	Object->ChildIndices.Add(ChildName, Index);
}

UNumberNetVar* UObjectNetVar::GetSubNumber(FName Name)
{
	return nullptr;
}

UObjectNetVar* UObjectNetVar::GetSubObject(FName Name)
{
	return nullptr;
}
