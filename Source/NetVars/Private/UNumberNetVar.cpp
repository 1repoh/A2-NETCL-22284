// @reconstructed
// Detached value first (+0x78), then the bound node (+0x28, set +0x70), else the default. See UNetVar.h.
#include "UNumberNetVar.h"
#include "NetVarStore.h"
#include "NetVarSubscriptionRegistry.h"
#include "U_Interface_NetVarSystem.h"
#include "UNetVarSystem.h"
#include "UObject/Package.h"

UNumberNetVar* UNumberNetVar::Clone()
{
	FNetworkedVariable* Node = GetValueNode();
	return MakeNumber(Node != nullptr ? Node->Name : NAME_None, GetValue()); // 0x14463cd80 family: Make + copy of the value node
}

float UNumberNetVar::GetValue()
{
	FNetworkedVariable* Node = GetValueNode();
	return Node != nullptr && Node->Type == GNetVarTypeId_Number ? static_cast<FNetworkedNumber*>(Node)->Value : 0.f;
}

UNumberNetVar* UNumberNetVar::MakeNumber(FName VariableName, float Value)
{
	UNumberNetVar* Var = NewObject<UNumberNetVar>(GetTransientPackage());
	FNetworkedNumber* Node = new FNetworkedNumber(VariableName, Value);
	NetVarTrackNumberAllocation(Node);
	Var->LocalNode.Emplace(FNetVarNodePtr(Node));
	return Var;
}

void UNumberNetVar::SetValue(float Value)
{
	if (LocalNode.IsSet() && LocalNode.GetValue().IsValid() && LocalNode.GetValue()->Type == GNetVarTypeId_Number)
	{
		static_cast<FNetworkedNumber*>(LocalNode.GetValue().Get())->Value = Value;
	}
	if (Ref.IsSet() && Ref.GetValue().Id.StoreData != nullptr)
	{
		NetVarSetNumber(Ref.GetValue(), Value);
	}
}

void UNumberNetVar::Subscribe(FUpdateEvent Event)
{
	if (!Ref.IsSet() || Ref.GetValue().Holder == nullptr || Ref.GetValue().Holder->SubscriptionManager == nullptr)
	{
		return;
	}
	Ref.GetValue().Holder->SubscriptionManager->SubscribeValue<FNetworkedNumber, float>(Ref.GetValue(), this, GNetVarTypeId_Number,
		[Event](const float& Value) { Event.ExecuteIfBound(Value); });
}
