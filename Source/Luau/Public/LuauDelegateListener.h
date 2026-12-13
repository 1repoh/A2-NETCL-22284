// @reconstructed
// Receives a dynamic (multicast) delegate broadcast and forwards its parameters to a Lua function. Backs the script-side
// `Delegate<T...>.listen(fn)` / `onX.Listen(fn)` API of the generated Luau definitions (shipping does this through its
// LuaType delegate conversion; the native listener object is this reconstruction's).
// NOTE: superseded: listen() now binds through USacrificialUClass (shipping 0x144618fe0 / 0x144616ba0, see LuauBinding.cpp
//       FindOrBindDelegate); this class is no longer instantiated and is only kept so the reflected class set stays unchanged.
#pragma once

#include "CoreMinimal.h"
#include "LuauTypes.h"
#include "UObject/Object.h"
#include "LuauDelegateListener.generated.h"

UCLASS(Transient)
class LUAU_API ULuauDelegateListener : public UObject
{
	GENERATED_BODY()

public:
	/** Bound as the delegate target; ProcessEvent forwards the broadcast parameters (laid out by SignatureFunction). */
	UFUNCTION()
	void Dispatch();

	virtual void ProcessEvent(UFunction* Function, void* Parms) override;

	UPROPERTY()
	TObjectPtr<UFunction> SignatureFunction;

	FLuaRef Callback;
};
