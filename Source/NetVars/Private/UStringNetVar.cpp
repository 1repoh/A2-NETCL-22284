// @reconstructed
// Detached value first (+0x78), then the bound node (+0x28, set +0x70), else the default. See UNetVar.h.
#include "UStringNetVar.h"
#include "NetVarStore.h"
#include "NetVarSubscriptionRegistry.h"
#include "U_Interface_NetVarSystem.h"
#include "UNetVarSystem.h"
#include "UObject/Package.h"

UStringNetVar* UStringNetVar::Clone()
{
	FNetworkedVariable* Node = GetValueNode();
	return MakeString(Node != nullptr ? Node->Name : NAME_None, GetValue()); // 0x14463cd80 family: Make + copy of the value node
}

FString UStringNetVar::GetValue()
{
	FNetworkedVariable* Node = GetValueNode();
	return Node != nullptr && Node->Type == GNetVarTypeId_String ? static_cast<FNetworkedString*>(Node)->Value : FString();
}

UStringNetVar* UStringNetVar::MakeString(FName VariableName, const FString& Value)
{
	UStringNetVar* Var = NewObject<UStringNetVar>(GetTransientPackage());
	FNetworkedString* Node = new FNetworkedString(VariableName, Value);
	NetVarTrackStringAllocation(Node);
	Var->LocalNode.Emplace(FNetVarNodePtr(Node));
	return Var;
}

void UStringNetVar::SetValue(const FString& Value)
{
	if (LocalNode.IsSet() && LocalNode.GetValue().IsValid() && LocalNode.GetValue()->Type == GNetVarTypeId_String)
	{
		static_cast<FNetworkedString*>(LocalNode.GetValue().Get())->Value = Value;
	}
	if (Ref.IsSet() && Ref.GetValue().Id.StoreData != nullptr)
	{
		NetVarSetString(Ref.GetValue(), Value);
	}
}

void UStringNetVar::Subscribe(FUpdateEvent Event)
{
	if (!Ref.IsSet() || Ref.GetValue().Holder == nullptr || Ref.GetValue().Holder->SubscriptionManager == nullptr)
	{
		return;
	}
	Ref.GetValue().Holder->SubscriptionManager->SubscribeValue<FNetworkedString, FString>(Ref.GetValue(), this, GNetVarTypeId_String,
		[Event](const FString& Value) { Event.ExecuteIfBound(Value); });
}
