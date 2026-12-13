// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "LuauTypes.h"
#include "UObject/Interface.h"
#include "ULuauPlugin.generated.h"

// The script context the ILuauPlugin hooks receive: `struct ScriptInfo` (RTTI: ULuauInputPlugin::PreScriptLoad(ScriptInfo&)),
// declared in ULuauScriptRunner.h (FString Name +0x00, script environment {lua_State*, Ref} +0x10).
struct ScriptInfo;

// shipping size 0x28
UINTERFACE(BlueprintType)
class LUAU_API ULuauPlugin : public UInterface
{
	GENERATED_BODY()
};

// I-side: vptr only (sizeof 8: e.g. AArenaModerationPanel ILuauPlugin @+0x298, first property @+0x2A0).
// I-vtable (4 slots), recovered from all 34 implementers' secondary vtables (e.g. ATimerDisplay 0x148547868,
// UBasePlugin 0x148012208): slot 0 dtor, slot 1 _getUObject (UHT), slots 2-3 below.
// Both defaults are the shared empty body 0x140f9a450. Overrides of slot 2: UBasePlugin 0x144616870,
// ULuauInputPlugin 0x1446168e0, UA2GravityComponent 0x145376320, ULuauCameraPlugin 0x145473d00. No implementer
// overrides slot 3.
// Only caller: 0x144611e20 (Luau script load). It calls slot 2 on every ILuauPlugin component of the owner and then
// on the owner actor, before the chunk is loaded (0x146e411b0). After the chunk has run successfully, it calls
// slot 3 in the same order. Names are not recoverable (no strings, and ImGui/Luau RTTI is stripped).
class LUAU_API ILuauPlugin
{
	GENERATED_BODY()

public:
	// I-vtable slot 2 (+0x10), default 0x140f9a450 (empty). Called before the script chunk is loaded; the overrides
	// register Luau bindings into the script environment (e.g. ULuauInputPlugin builds an "Input" table).
	// Name from RTTI (ULuauInputPlugin::PreScriptLoad).
	virtual void PreScriptLoad(ScriptInfo& Context) {}

	// I-vtable slot 3 (+0x18), default 0x140f9a450 (empty). Called after the chunk has run successfully.
	// Name INFERRED (the counterpart of PreScriptLoad).
	virtual void PostScriptLoad(ScriptInfo& Context) {}
};
