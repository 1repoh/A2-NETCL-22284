// The Luau property bag of a behavior: its serverData node (ULuauBehavior +0x2D0). Shipping inlines a by-name leaf lookup (0x14463fe20 for
// number / string / bool, 0x1446b1ee0 for vectors) followed by the typed setter (0x144643f30 number, 0x144644120 string, 0x1446443b0 bool,
// the vector setter 0x14467d010). A missing field is skipped, as the lookups are optional there.
#pragma once

#include "CoreMinimal.h"
#include "NetVarRef.h"
#include "NetVarStore.h"
#include "NetworkedVariable.h"
#include "ULuauBehavior.h"

namespace A2PropertyBag
{
	inline TOptional<FNetVarRef> Field(const ULuauBehavior* Behavior, FName Name)
	{
		if (Behavior == nullptr || Behavior->ServerDataRef.Holder == nullptr)
		{
			return TOptional<FNetVarRef>();
		}
		return Behavior->ServerDataRef.FindLeaf(Name, false);
	}

	inline FNetworkedVariable* Node(const FNetVarRef& Ref)
	{
		return (Ref.Id.Local.PoolSelect == 0 ? Ref.Id.StoreData->Records0 : Ref.Id.StoreData->Records1).GetData()[Ref.Id.Local.Index]->Node;
	}

	inline void SetNumber(const ULuauBehavior* Behavior, FName Name, float Value)
	{
		if (TOptional<FNetVarRef> Ref = Field(Behavior, Name)) { NetVarSetNumber(Ref.GetValue(), Value); }
	}
	inline void SetBool(const ULuauBehavior* Behavior, FName Name, bool Value)
	{
		if (TOptional<FNetVarRef> Ref = Field(Behavior, Name)) { NetVarSetBool(Ref.GetValue(), Value); }
	}
	inline void SetString(const ULuauBehavior* Behavior, FName Name, const FString& Value)
	{
		if (TOptional<FNetVarRef> Ref = Field(Behavior, Name)) { NetVarSetString(Ref.GetValue(), Value); }
	}
	inline void SetVector(const ULuauBehavior* Behavior, FName Name, const FVector& Value)
	{
		if (TOptional<FNetVarRef> Ref = Field(Behavior, Name)) { NetVarSetVector(Ref.GetValue(), Value); }
	}

	inline float GetNumber(const ULuauBehavior* Behavior, FName Name, float Default = 0.f)
	{
		TOptional<FNetVarRef> Ref = Field(Behavior, Name);
		FNetworkedVariable* Value = Ref.IsSet() ? Node(Ref.GetValue()) : nullptr;
		return Value != nullptr && Value->Type == GNetVarTypeId_Number ? static_cast<FNetworkedNumber*>(Value)->Value : Default;
	}
	inline bool GetBool(const ULuauBehavior* Behavior, FName Name, bool Default = false)
	{
		TOptional<FNetVarRef> Ref = Field(Behavior, Name);
		FNetworkedVariable* Value = Ref.IsSet() ? Node(Ref.GetValue()) : nullptr;
		return Value != nullptr && Value->Type == GNetVarTypeId_Bool ? static_cast<FNetworkedBool*>(Value)->Value : Default;
	}
	inline FString GetString(const ULuauBehavior* Behavior, FName Name)
	{
		TOptional<FNetVarRef> Ref = Field(Behavior, Name);
		FNetworkedVariable* Value = Ref.IsSet() ? Node(Ref.GetValue()) : nullptr;
		return Value != nullptr && Value->Type == GNetVarTypeId_String ? static_cast<FNetworkedString*>(Value)->Value : FString();
	}
	inline FVector GetVector(const ULuauBehavior* Behavior, FName Name)
	{
		TOptional<FNetVarRef> Ref = Field(Behavior, Name);
		FNetworkedVariable* Value = Ref.IsSet() ? Node(Ref.GetValue()) : nullptr;
		return Value != nullptr && Value->Type == GNetVarTypeId_Vector3 ? static_cast<FNetworkedVector3*>(Value)->Value : FVector::ZeroVector;
	}
}
