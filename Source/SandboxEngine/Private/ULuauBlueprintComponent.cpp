// @reconstructed
// NOTE: no native UFUNCTIONs. Overrides: 190 0x1446f21a0, 193 0x1446e0250, 197 0x1446fa530, 199 0x1446cb800, 202 0x1446e4de0.
// NOTE: Not reconstructed: 194 0x1446d11b0 / 200 0x1446cd6b0 / 203 0x1446e57f0 (the base versions run); slot 202's fallback for a
// NOTE:   persistent missing from serverData.Blueprint (0x14473b600, the slot-203 defaults) uses the type default instead.
#include "ULuauBlueprintComponent.h"
#include "Engine/BlueprintGeneratedClass.h"
#include "Engine/ComponentDelegateBinding.h"
#include "GameFramework/Actor.h"
#include "NetVarRef.h"
#include "NetVarStore.h"
#include "NetVarSubscriptionRegistry.h"
#include "NetworkedVariable.h"
#include "UBoolNetVar.h"
#include "UNetVar.h"
#include "UNumberNetVar.h"
#include "UPersistantBoolNetVar.h"
#include "UPersistantNumberNetVar.h"
#include "UPersistantStringNetVar.h"
#include "UPersistantVectorNetVar.h"
#include "UStringNetVar.h"
#include "UTemporaryBoolNetVar.h"
#include "UTemporaryNumberNetVar.h"
#include "UTemporaryStringNetVar.h"
#include "UTemporaryVectorNetVar.h"
#include "UVectorNetVar.h"
#include "UObject/Package.h"

namespace
{
	// 0x1446e9cc0: a fresh value node for a "Temporary" property (type default, named after the property)
	FNetVarNodePtr MakeDefaultNode(const FProperty* Property)
	{
		const FString Name = Property->GetCPPType(nullptr, 0);
		const FName Key(*Property->GetName());
		if (Name.Contains(TEXT("Number")))
		{
			FNetworkedNumber* Node = new FNetworkedNumber(Key, 0.f);
			NetVarTrackNumberAllocation(Node);
			return FNetVarNodePtr(Node);
		}
		if (Name.Contains(TEXT("Bool")))
		{
			FNetworkedBool* Node = new FNetworkedBool(Key, false);
			NetVarTrackBoolAllocation(Node);
			return FNetVarNodePtr(Node);
		}
		if (Name.Contains(TEXT("String")))
		{
			FNetworkedString* Node = new FNetworkedString(Key, FString());
			NetVarTrackStringAllocation(Node);
			return FNetVarNodePtr(Node);
		}
		if (Name.Contains(TEXT("Vector")))
		{
			return FNetVarNodePtr(new FNetworkedVector3(Key, FVector::ZeroVector));
		}
		return FNetVarNodePtr();
	}

	FNetVarNodePtr CloneNode(const FNetworkedVariable* Node)
	{
		return Node != nullptr && Node->Type < GNetVarCloneFns.Num() && GNetVarCloneFns[Node->Type] != nullptr ? GNetVarCloneFns[Node->Type](Node) : FNetVarNodePtr();
	}

	FNetworkedVariable* ChildNode(FNetworkedObject* Object, FName Key)
	{
		const int32* Index = Object != nullptr ? Object->ChildIndices.Find(Key) : nullptr;
		return Index != nullptr && Object->Children.IsValidIndex(*Index) ? Object->Children[*Index].Get() : nullptr;
	}

	void SetObjectProperty(UObject* Container, FObjectProperty* Property, UObject* Value)
	{
		Property->SetObjectPropertyValue(Property->ContainerPtrToValuePtr<void>(Container), Value);
	}
}

void ULuauBlueprintComponent::LuauSlot190_InitComponentName()
{
	ComponentName = CustomComponentName;
}

TArray<FObjectProperty*> ULuauBlueprintComponent::FindNetVarProperties(const UClass* OwnerClass, const TCHAR* Kind)
{
	TArray<FObjectProperty*> Result;
	if (Cast<UBlueprintGeneratedClass>(OwnerClass) == nullptr) // the owner class must be a blueprint class
	{
		return Result;
	}
	for (TFieldIterator<FObjectProperty> It(OwnerClass); It; ++It)
	{
		// shipping tests the C++ type string (vtable +0x68 GetCPPType): "...NetVar*" containing Kind
		const FString Type = It->GetCPPType(nullptr, 0);
		if (Type.EndsWith(TEXT("NetVar*")) && Type.Contains(Kind) && It->PropertyClass != nullptr && It->PropertyClass->IsChildOf(UNetVar::StaticClass()))
		{
			Result.Add(*It);
		}
	}
	return Result;
}

UNetVar* ULuauBlueprintComponent::MakeNetVarForProperty(const FProperty* Property)
{
	const FString Name = Property->GetCPPType(nullptr, 0); // 0x1446eaa30 reads the C++ type string
	const bool bTemporary = Name.Contains(TEXT("Temporary"));
	UClass* Class = nullptr;
	if (Name.Contains(TEXT("Number")))      Class = bTemporary ? UTemporaryNumberNetVar::StaticClass() : UPersistantNumberNetVar::StaticClass();
	else if (Name.Contains(TEXT("Bool")))   Class = bTemporary ? UTemporaryBoolNetVar::StaticClass() : UPersistantBoolNetVar::StaticClass();
	else if (Name.Contains(TEXT("String"))) Class = bTemporary ? UTemporaryStringNetVar::StaticClass() : UPersistantStringNetVar::StaticClass();
	else if (Name.Contains(TEXT("Vector"))) Class = bTemporary ? UTemporaryVectorNetVar::StaticClass() : UPersistantVectorNetVar::StaticClass();
	return Class != nullptr ? NewObject<UNetVar>(GetTransientPackage(), Class) : nullptr;
}

void ULuauBlueprintComponent::LuauSlot193_BindPrefab()
{
	Super::LuauSlot193_BindPrefab(); // 0x1446dff80
	AActor* Owner = GetOwner(); // +0x98
	if (Owner == nullptr)
	{
		return;
	}
	TOptional<FNetVarRef> Blueprint;
	if (ServerDataRef.Holder != nullptr)
	{
		Blueprint = ServerDataRef.FindChild(FName(TEXT("Blueprint")), false);
	}
	for (FObjectProperty* Property : FindNetVarProperties(Owner->GetClass(), TEXT("Persistant")))
	{
		UNetVar* Var = MakeNetVarForProperty(Property); // 0x1446eaa30
		SetObjectProperty(Owner, Property, Var);
		if (Var != nullptr && Blueprint.IsSet())
		{
			if (TOptional<FNetVarRef> Child = Blueprint.GetValue().FindChild(FName(*Property->GetName()), false))
			{
				Var->BindRef(Child.GetValue());
			}
		}
	}
}

void ULuauBlueprintComponent::LuauSlot197_BindServerData()
{
	Super::LuauSlot197_BindServerData(); // the same subscription as 0x1446fa440
	FSetup.Broadcast(); // +0x4B8
}

void ULuauBlueprintComponent::LuauSlot199_BindGameData()
{
	Super::LuauSlot199_BindGameData(); // the same binding as 0x1446cb640
	AActor* Owner = GetOwner();
	if (Owner != nullptr && GameDataRef.Holder != nullptr)
	{
		if (TOptional<FNetVarRef> Blueprint = GameDataRef.FindChild(FName(TEXT("Blueprint")), false))
		{
			for (FObjectProperty* Property : FindNetVarProperties(Owner->GetClass(), TEXT("Temporary")))
			{
				TOptional<FNetVarRef> Child = Blueprint.GetValue().FindChild(FName(*Property->GetName()), false);
				if (!Child.IsSet())
				{
					continue;
				}
				UNetVar* Var = MakeNetVarForProperty(Property);
				if (Var == nullptr)
				{
					continue;
				}
				BoundNetVars.Add(Var); // +0x498
				SetObjectProperty(Owner, Property, Var);
				Var->BindRef(Child.GetValue());
			}
		}
	}
	FBeginGamemode.Broadcast(); // +0x488
}

void ULuauBlueprintComponent::LuauSlot202_ApplyDefaults(FNetworkedObject* Defaults, FNetworkedObject* Properties)
{
	const FName BlueprintKey(TEXT("Blueprint"));
	UBlueprintGeneratedClass* OwnerClass = Cast<UBlueprintGeneratedClass>(GetOuter()); // the template's outer
	if (OwnerClass == nullptr || Defaults == nullptr || Properties == nullptr || ChildNode(Properties, BlueprintKey) != nullptr)
	{
		return;
	}
	FNetworkedObject* ServerBlueprint = static_cast<FNetworkedObject*>(ChildNode(Defaults, BlueprintKey));
	if (ServerBlueprint == nullptr || ServerBlueprint->Type != GNetVarTypeId_Object)
	{
		FNetworkedObject* Created = new FNetworkedObject(BlueprintKey);
		NetVarTrackObjectAllocation(Created);
		const int32 Index = Defaults->Children.Add(FNetVarNodePtr(Created));
		Defaults->ChildIndices.Add(BlueprintKey, Index);
		ServerBlueprint = Created;
	}
	UObject* CDO = OwnerClass->GetDefaultObject();

	// detached NetVars on the class default object: persistents carry serverData.Blueprint values, temporaries their type default
	TArray<TPair<FObjectProperty*, UNetVar*>> Persistents;
	TArray<TPair<FObjectProperty*, UNetVar*>> Temporaries;
	for (FObjectProperty* Property : FindNetVarProperties(OwnerClass, TEXT("Persistant")))
	{
		UNetVar* Var = MakeNetVarForProperty(Property);
		if (Var == nullptr)
		{
			continue;
		}
		FNetVarNodePtr Value = CloneNode(ChildNode(ServerBlueprint, FName(*Property->GetName())));
		Var->LocalNode.Emplace(Value.IsValid() ? MoveTemp(Value) : MakeDefaultNode(Property));
		SetObjectProperty(CDO, Property, Var);
		Persistents.Add({ Property, Var });
	}
	for (FObjectProperty* Property : FindNetVarProperties(OwnerClass, TEXT("Temporary")))
	{
		UNetVar* Var = MakeNetVarForProperty(Property);
		if (Var == nullptr)
		{
			continue;
		}
		Var->LocalNode.Emplace(MakeDefaultNode(Property)); // 0x1446e9cc0
		SetObjectProperty(CDO, Property, Var);
		Temporaries.Add({ Property, Var });
	}

	// every blueprint function bound to FLoadInGameDataFromPersistents (the class's component delegate bindings) runs on the CDO
	for (UDynamicBlueprintBinding* Binding : OwnerClass->DynamicBindingObjects) // +0x210
	{
		const UComponentDelegateBinding* Delegates = Cast<UComponentDelegateBinding>(Binding);
		if (Delegates == nullptr)
		{
			continue;
		}
		for (const FBlueprintComponentDelegateBinding& Entry : Delegates->ComponentDelegateBindings)
		{
			if (Entry.DelegatePropertyName == FName(TEXT("FLoadInGameDataFromPersistents")))
			{
				if (UFunction* Function = CDO->GetClass()->FindFunctionByName(Entry.FunctionNameToBind))
				{
					CDO->ProcessEvent(Function, nullptr);
				}
			}
		}
	}

	FNetworkedObject* GameBlueprint = new FNetworkedObject(BlueprintKey);
	NetVarTrackObjectAllocation(GameBlueprint);
	for (const TPair<FObjectProperty*, UNetVar*>& Pair : Persistents)
	{
		SetObjectProperty(CDO, Pair.Key, nullptr);
		Pair.Value->LocalNode.Reset();
		Pair.Value->MarkAsGarbage();
	}
	for (const TPair<FObjectProperty*, UNetVar*>& Pair : Temporaries)
	{
		SetObjectProperty(CDO, Pair.Key, nullptr);
		if (Pair.Value->LocalNode.IsSet() && Pair.Value->LocalNode.GetValue().IsValid())
		{
			FNetVarNodePtr Node = MoveTemp(Pair.Value->LocalNode.GetValue());
			const FName Key = Node->Name;
			const int32 Index = GameBlueprint->Children.Add(MoveTemp(Node));
			GameBlueprint->ChildIndices.Add(Key, Index);
		}
		Pair.Value->LocalNode.Reset();
		Pair.Value->MarkAsGarbage();
	}
	const int32 Index = Properties->Children.Add(FNetVarNodePtr(GameBlueprint));
	Properties->ChildIndices.Add(BlueprintKey, Index);
}
