// NOTE: mc helper #21. NOT marked yet: 1 of 3 UFUNCTIONs real (GetTime); CreateTimer and Timeout keep a TODO (Luau runtime layer).
// NOTE: ctor/vtable: no own code (vtables.json: shared ictor 0x1411b2cf0 = UObject ctor 0x14136f340 + vftable 0x14739fc20;
//       the only "override" is slot 0, the ICF-folded compiler-generated dtor 0x1411b9cd0). So no ctor/dtor/virtuals declared.
// NOTE: layout: shipping size 0x28 == sizeof(UObject), no members (asserted below).
// NOTE: CreateTimer's Callable is BY VALUE in shipping (reflection prop_flags 0x10000000000080 = CPF_Parm only, no
//       ConstParm/ReferenceParm; the exec thunk 0x144624d50 copy-constructs it and the impl moves out of it). The
//       generated declaration says const&, and declarations are not changed here: see the TODO in CreateTimer.
// NOTE: identified: FLuaRef copy ctor (inlined in thunk 0x144624d50): lua_rawgeti(L, LUA_REGISTRYINDEX, Ref) 0x146e3f9f0,
//       ++live-ref counter 0x149c07d3c, lua_ref(L, -1) 0x146e3feb0, lua_settop/pop 0x146e40570; release = lua_unref 0x146e40d50
//       guarded by the set of live lua_States 0x14957c4b0. FLuaCallable runtime layout: TypeContainer +0x00, lua_State* +0x08,
//       +0x10 (zeroed), int32 registry Ref +0x18.
#include "ULuauClock.h"
#include "Engine/World.h"

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(sizeof(ULuauClock) == 0x28, "ULuauClock shipping size is 0x28");
#endif

// native thunk 0x144624d50, impl 0x144608010
int32 ULuauClock::CreateTimer(UWorld* World, float BetweenTime, const FLuaCallable& Callable)
{
	// TODO(ida 0x144608010): needs the Luau runtime layer (FLuaRef move semantics, owned by LuauTypes.h, whose project
	//   FLuaRef only has TypeContainer) and the by-value Callable (see NOTE). Shipping, in order:
	//   1. TArray<Timer>& Timers = <global TMap<UWorld*, TArray<Timer>> @0x14957c590>.FindOrAdd(World)  (inlined FindOrAdd,
	//      add path 0x1445d73b0). The map is read by the Luau VM tick code (0x14462093d, ULuauVM scope) and torn down by
	//      the atexit 0x1472b0a51.
	//   2. Timers.Emplace(...) of a 48-byte element {int32 +0x00 = 1000, float +0x04 = BetweenTime, float +0x08 = BetweenTime,
	//      FLuaCallable +0x10 = MoveTemp(Callable)} (grow 0x1410659f0; the moved-from Callable gets L = null, Ref = -1).
	//   3. return 0  (the impl always returns 0).
	return 0;
}

// native thunk 0x144624f90 (body inlined in the thunk): no null check, reads UWorld+0x6C0 (TimeSeconds, double) directly
// and narrows it to float (0x144624f90 tail: cvtsd2ss).
float ULuauClock::GetTime(UWorld* World)
{
	return (float)World->TimeSeconds;
}

// native thunk 0x1446254c0, impl 0x144620ff0
float ULuauClock::Timeout(UWorld* World, float seconds)
{
	// TODO(ida 0x144620ff0): Luau coroutine yield; needs the Luau runtime layer. Shipping, in order:
	//   1. Waiter = MakeShared<?>() (0x1445d7eb0: 0x28-byte shared block, vtable 0x1476a2998; the object at +0x10 holds
	//      {shared ptr from 0x1445d7e20 (+0x10 obj, +0x18 controller), bool bYielded +0x20 = false}).
	//   2. <global TMap<UWorld*, TArray<{float Seconds, Obj*, controller}>> @0x14957c540>.FindOrAdd(World)
	//      (add path 0x1445d71f0).Add({seconds, &Waiter object, Waiter controller (+1 ref)}) (grow 0x140fb5110).
	//   3. Waiter->bYielded (+0x20) = true.
	//   4. Replace the global pending-yield holder @0x149c07d40 with a new 16-byte {Waiter's inner object ptr, its
	//      controller (+1 ref)} (FMemory::Malloc 16; the previous holder is released and freed 0x140fc7aa0).
	//   5. return 0.f.  The VM tick code (0x144620a49.., ULuauVM scope) resumes the coroutine when the time is up.
	return 0.f;
}
