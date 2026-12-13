// @reconstructed
// Detached value first (+0x78), then the bound node (+0x28, set +0x70), else the default. See UNetVar.h.
#include "UBoolNetVar.h"
#include "NetVarStore.h"
#include "NetVarSubscriptionRegistry.h"
#include "U_Interface_NetVarSystem.h"
#include "UNetVarSystem.h"
#include "UObject/Package.h"

UBoolNetVar* UBoolNetVar::Clone()
{
	FNetworkedVariable* Node = GetValueNode();
	return MakeBool(Node != nullptr ? Node->Name : NAME_None, GetValue()); // 0x14463cd80 family: Make + copy of the value node
}

bool UBoolNetVar::GetValue()
{
	FNetworkedVariable* Node = GetValueNode();
	return Node != nullptr && Node->Type == GNetVarTypeId_Bool ? static_cast<FNetworkedBool*>(Node)->Value : false;
}

UBoolNetVar* UBoolNetVar::MakeBool(FName VariableName, bool Value)
{
	UBoolNetVar* Var = NewObject<UBoolNetVar>(GetTransientPackage());
	FNetworkedBool* Node = new FNetworkedBool(VariableName, Value);
	NetVarTrackBoolAllocation(Node);
	Var->LocalNode.Emplace(FNetVarNodePtr(Node));
	return Var;
}

void UBoolNetVar::SetValue(bool Value)
{
	if (LocalNode.IsSet() && LocalNode.GetValue().IsValid() && LocalNode.GetValue()->Type == GNetVarTypeId_Bool)
	{
		static_cast<FNetworkedBool*>(LocalNode.GetValue().Get())->Value = Value;
	}
	if (Ref.IsSet() && Ref.GetValue().Id.StoreData != nullptr)
	{
		NetVarSetBool(Ref.GetValue(), Value);
	}
}

void UBoolNetVar::Subscribe(FUpdateEvent Event)
{
	if (!Ref.IsSet() || Ref.GetValue().Holder == nullptr || Ref.GetValue().Holder->SubscriptionManager == nullptr)
	{
		return;
	}
	Ref.GetValue().Holder->SubscriptionManager->SubscribeValue<FNetworkedBool, bool>(Ref.GetValue(), this, GNetVarTypeId_Bool,
		[Event](const bool& Value) { Event.ExecuteIfBound(Value); });
}
