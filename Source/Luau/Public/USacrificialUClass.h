// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "LuauTypes.h"
#include "UObject/NoExportTypes.h"
#include "USacrificialUClass.generated.h"

class ULuauScriptRunner;
class UTypeContainer;
class USacrificialUClass;
class FMulticastDelegateProperty;

// The native binding record of one (object, multicast delegate property) pair (shipping: 0x58 B, allocated by the per-object
// delegate binder 0x144618fe0 and owned by the object userdata's property map; here owned by the binding layer, see
// LuauBinding.cpp DelegateListen). Not reflected.
struct LUAU_API FLuauDelegateBinding
{
	FString Name;                                   // +0x00 the delegate's name ("Delegate Callback '<Name>'")
	// +0x10 shipping: TArray of the signature's 0x20-byte parameter type entries (marshalled by UTypeContainer 0x144604860).
	// NOTE: the reconstruction marshals from the UFunction signature instead (LuauBinding::PushProperty), so it keeps that here.
	UFunction* SignatureFunction = nullptr;         // +0x10
	uint64 Unknown18 = 0;                           // +0x18
	TArray<FLuaRef> Callbacks;                      // +0x20 the Lua functions listening (listen/Listen)
	USacrificialUClass* Object = nullptr;           // +0x30 the delegate target
	FScriptDelegate Delegate;                       // +0x38 bound to Object's "Event"
	TWeakObjectPtr<UObject> Owner;                  // +0x48 shipping: raw UObject* (the delegate's owner)
	FMulticastDelegateProperty* Property = nullptr; // +0x50
};

// shipping size 0x50
UCLASS(Blueprintable, BlueprintType)
class LUAU_API USacrificialUClass : public UObject
{
	GENERATED_BODY()

public:
	// +0x28 (not reflected; written by the delegate binder 0x144618fe0 right after NewObject)
	FLuauDelegateBinding* Binding = nullptr;

	// slot 77, 0x144616ba0: forwards a delegate broadcast to every Lua function in Binding->Callbacks.
	virtual void ProcessEvent(UFunction* Function, void* Parms) override;

	UPROPERTY()
	TObjectPtr<UTypeContainer> TypeContainer; // 0x0030
	UPROPERTY(Instanced)
	TObjectPtr<ULuauScriptRunner> OwningScriptRunner; // 0x0038

	UFUNCTION()
	void Event(); // thunk 0x1432d5510
};
