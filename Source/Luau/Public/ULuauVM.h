// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "LuauTypes.h"
#include "LuauRuntime.h"
#include "Subsystems/WorldSubsystem.h"
#include "ULuauVM.generated.h"

class ULuauScriptRunner;

// shipping size 0x628
UCLASS(Blueprintable, BlueprintType)
class LUAU_API ULuauVM : public UTickableWorldSubsystem
{
	GENERATED_BODY()

public:
	// shipping ctor 0x1445d7ae0 (inlined in the ictor; calls the UTickableWorldSubsystem ctor without forwarding an
	// initializer = default ctor). vftable 0x148013F38, FTickableGameObject vftable 0x148014230 at +0x30.
	ULuauVM();
	// slot 0, shipping 0x1445f74d0 (destroys the +0x460 member via 0x1445ebb40, then the ScriptRunners array)
	virtual ~ULuauVM() override;

	// slot 88, shipping 0x144610ea0 (Super 0x1414129a0)
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	// slot 89, shipping 0x144608290 (Super 0x143f7bc00, tail jump)
	virtual void Deinitialize() override;

	// FTickableGameObject slot 0, shipping 0x144620c90 (parent: empty 0x140f9a450)
	virtual void Tick(float DeltaTime) override;
	// FTickableGameObject slot 4, shipping 0x140fb5b60 (`mov rax, rdx; ret`: returns an empty TStatId)
	virtual TStatId GetStatId() const override;

	lua_State* GetLuaState() const { return L; }

private:
	// 0x1445ffe40: the lua_Alloc passed to lua_newstate by the ctor (ud = nullptr).
	static void* LuauAlloc(void* UserData, void* Ptr, size_t OldSize, size_t NewSize);
	// 0x1446122f0: lua_callbacks(L)->interrupt, installed by Initialize.
	static void LuauInterrupt(lua_State* State, int GC);

	// 0x1445f7ae0 (0x7df5 bytes, called once by Initialize with `this`): registers the engine types with Luau.
	// Name inferred.
	void BindEngineTypes();
	// 0x1445ffba0 (called once by Initialize with `this`): builds the Luau "World" namespace with drawLine/drawPoint/clear.
	// Name inferred.
	void BindWorldDebugDraw();

public:
	// ---- non-reflected members (shipping offsets; asserted in ULuauVM.cpp) ----

	// +0x040: per-frame history of the LuauInterrupt operation count. Tick stores the count of the finished frame here
	// (ring buffer of 256) and resets the counter. Names inferred.
	int32 InterruptCountHistory[256];
	// +0x440: ring index into InterruptCountHistory (Tick: ++, wraps to 0 at 256; Initialize sets 0).
	int32 InterruptCountHistoryIndex;
	// +0x444: Initialize sets it when the world is Game or PIE and then counts this VM on the UUnrealLuaBridge engine
	// subsystem (+0x60). Deinitialize uncounts it when set. Ctor: false.
	bool bCountedOnLuaBridge = false;
	// +0x448: every ULuauScriptRunner adds itself in BeginPlay and removes itself in OnComponentDestroyed. Deinitialize
	// unloads the scripts of each one. Raw pointers, not reflected.
	TArray<ULuauScriptRunner*> ScriptRunners;
	// +0x458: the VM's Luau state. Ctor: lua_newstate(LuauAlloc 0x1445ffe40, nullptr). Read by the binding layer.
	lua_State* L;
	// +0x460..+0x61F: debug-draw state used by the World.drawLine/drawPoint/clear bindings (ctor 0x1445e59c0,
	// dtor 0x1445ebb40). It holds 2 sparse sets, 6 FVector4-sized constants, 2 TArray<16 B> x5, a bool, an int32 = -1,
	// a bool and a TArray. Type not reconstructed yet.
	uint8 DebugDrawState[0x1C0];
	// +0x620: the ctor sets it (WORD 0x0101 with +0x621). No reader found in Tick/Initialize. TODO(ida 0x1445d7ae0): role.
	bool bUnknown620 = true;
	// +0x621: Tick runs lua_gc(L, LUA_GCSTEP, 1000) when set. Ctor: true. Name inferred.
	bool bStepGCOnTick = true;
};
