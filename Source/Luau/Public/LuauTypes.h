// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "LuauRuntime.h"
#include "LuauTypes.generated.h"

class UTypeContainer;

// size 0x1
USTRUCT(BlueprintType)
struct LUAU_API FLuaBridgeableStruct
{
	GENERATED_BODY()

};

// size 0x20
// Runtime (mc helper #26): a counted Luau registry reference. StructOps vftable 0x148011198 (params 0x14957c3d0):
// Construct 0x1445c7530, Destruct 0x1445eba50, Copy 0x1445c7610 (= operator=). Every counted lua_ref is
// ++GLuaRefCount and every counted lua_unref is --GLuaRefCount. Releases are skipped while L is in GClosedLuaStates.
// RTTI also shows `TArray<TTuple<FLuaRef, FLuaRef>> FLuaRef::GetEntries() const` (not reconstructed yet).
USTRUCT(BlueprintType)
struct LUAU_API FLuaRef
{
	GENERATED_BODY()

	UPROPERTY()
	TObjectPtr<UTypeContainer> TypeContainer; // 0x0000

	lua_State* L = nullptr; // +0x08
	uint64 Unknown10 = 0;   // +0x10 NOTE: zeroed by every ctor (0x1445c7530); neither the copy 0x1445c7610 nor the destruct 0x1445eba50 touches it and no reader was identified, so its role is unknown
	int32 Ref = -1;         // +0x18 (registry reference, -1 = none)

	// 0x1445c7530
	FLuaRef();
	// inlined (e.g. ULuauClock::CreateTimer thunk 0x144624e2b)
	FLuaRef(const FLuaRef& Other);
	// inlined (ULuauClock::CreateTimer 0x144608010): steals L/Ref
	FLuaRef(FLuaRef&& Other);
	// inlined in StructOps Copy 0x1445c7610
	FLuaRef& operator=(const FLuaRef& Other);
	// 0x1445eba50
	~FLuaRef();

	// 0x14460a1d0 (8 callers): drop the registry reference
	void Release();

	// Helpers used by the binding layer (shipping inlines lua_rawgeti(LUA_REGISTRYINDEX, Ref) / lua_pushvalue + lua_ref at each site).
	// Pushes the referenced value onto Target (any thread of the same VM; default L), or nil when unset.
	void Push(lua_State* Target = nullptr) const;
	bool IsValid() const;
	static FLuaRef FromStack(lua_State* State, int Index, UTypeContainer* Container = nullptr);
};

// size 0x20
// StructOps vftable 0x148011488: Construct/Destruct shared with FLuaRef, own Copy instantiation 0x1445c7860. No own members.
USTRUCT(BlueprintType)
struct LUAU_API FLuaCallable : public FLuaRef
{
	GENERATED_BODY()

};

// size 0x20
USTRUCT(BlueprintType)
struct LUAU_API FLuaTable : public FLuaRef
{
	GENERATED_BODY()

};

// A pending ULuauClock::Timeout (shipping: 0x28-byte shared waiter in the global TMap 0x14957c540). Resolve is the
// Promise resolver captured when the binding layer turns the Timeout call into a Promise.
struct LUAU_API FLuauTimeoutWaiter
{
	float Seconds = 0.f;
	FLuaRef Resolve;
};

// shipping 0x149c07d40: the waiter of the Timeout call in progress (set by ULuauClock::Timeout, consumed by the binding layer).
extern LUAU_API TSharedPtr<FLuauTimeoutWaiter> GLuauPendingTimeout;
