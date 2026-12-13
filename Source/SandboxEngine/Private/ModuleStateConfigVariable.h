// Shared body of the module-state config getters. Shipping compiles it twice from one template: ModuleStateExternalLuaAPI.cpp
// (UModuleState::Get{Bool,Number,String}ConfigVariable 0x1446B9D60 / 0x1446B98A0 / 0x1446B9AB0, log line 18) and ModuleStateLuaAPI.cpp
// (0x1446BA400 / 0x1446B9F40 / 0x1446BA150, log line 181). VariableName is taken by value (the callers copy it, the callee frees it).
#pragma once

#include "CoreMinimal.h"
#include "UModuleState.h"
#include "NetVarRef.h"
#include "NetVarStore.h"
#include "NetworkedVariable.h"

namespace ModuleStateConfig
{
	// The per-type default globals the template returns (bool 0x149C08550, float 0x149C08568, FString 0x149C08580) are copies of the NetVars
	// defaults made by the dynamic initializers 0x140e9f980 / 0x140e9f880 / 0x140e9f910 (GNetVarDefaultBool / Number / String).
	template<typename T> struct TConfigTraits;
	template<> struct TConfigTraits<bool>
	{
		using FNode = FNetworkedBool;
		static uint8 TypeId() { return GNetVarTypeId_Bool; }      // 0x14957CD60
		static bool Default() { return GNetVarDefaultBool; }
		static bool Read(const FNetVarRef& Ref) { return NetVarGetBool(Ref); }      // 0x144640580
	};
	template<> struct TConfigTraits<float>
	{
		using FNode = FNetworkedNumber;
		static uint8 TypeId() { return GNetVarTypeId_Number; }    // 0x14957CD61
		static float Default() { return GNetVarDefaultNumber; }
		static float Read(const FNetVarRef& Ref) { return NetVarGetNumber(Ref); }   // 0x1446B2280
	};
	template<> struct TConfigTraits<FString>
	{
		using FNode = FNetworkedString;
		static uint8 TypeId() { return GNetVarTypeId_String; }    // 0x14957CD62
		static FString Default() { return GNetVarDefaultString; }
		static FString Read(const FNetVarRef& Ref) { return NetVarGetString(Ref); } // 0x1446B2360
	};

	// Leaf = ConfigRef (+0xE8).FindLeaf(FName(VariableName)) (0x14463FE20).
	//  - missing: a new leaf named VariableName holding the default (bool: Malloc 0x40 + 0x14464C150 type 2, vtable 0x148021308; float:
	//    Malloc 0x48; FString: Malloc 0x50; allocation tracked) is linked under ConfigRef, and the default is returned. Shipping links it
	//    through the typed add 0x14463BF00 / 0x14463BBC0 / 0x14463BD40 (store pending-insert path); FNetVarRef::AddChild 0x14463ba30 is used
	//    here, as in FNetVarRef::FindOrAddLeaf.
	//  - wrong node type: Error "Tried to access the variable %s when its the wrong type", default returned.
	//  - otherwise the node's value through the typed getter.
	template<typename T>
	T GetConfigVariable(UModuleState* ModuleState, const FString& VariableName)
	{
		using FTraits = TConfigTraits<T>;
		TOptional<FNetVarRef> Ref = ModuleState->ConfigRef.FindLeaf(FName(VariableName), false);
		if (!Ref.IsSet())
		{
			FNetVarRef::AddChild(ModuleState->ConfigRef, NetVarMakeDefaultLeaf<typename FTraits::FNode>(FName(VariableName)));
			return FTraits::Default();
		}
		const FNetVarRef& Leaf = Ref.GetValue();
		const TArray<FNetVarRecord*>& Records = Leaf.Id.Local.PoolSelect != 0 ? Leaf.Id.StoreData->Records1 : Leaf.Id.StoreData->Records0;
		if (Records.GetData()[Leaf.Id.Local.Index]->Node->Type == FTraits::TypeId())
		{
			return FTraits::Read(Leaf);
		}
		UE_LOG(LogTemp, Error, TEXT("Tried to access the variable %s when its the wrong type"), *VariableName);
		return FTraits::Default();
	}
}
