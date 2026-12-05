// NOTE: mc helper #26. NOT marked: every lua_* call is a TODO(ida) until the LuauLib ThirdParty module is wired in
// NOTE:   (Luau 0.637/0.638, Boss-approved, staged separately). Real: ctor defaults, dtor shape, Initialize/Deinitialize
// NOTE:   control flow and every UE-side call, GetStatId, LuauAlloc, LuauInterrupt counters. Layout asserted (0x40..0x628).
// NOTE: lua_* map (bodies checked in scratchpad mc26\lua1.c): 0x146e3cf60 luaL_openlibs, 0x146e3cfd0 luaL_sandbox,
// NOTE:   0x146e3d0b0 luaL_sandboxthread, 0x146e3d3c0 lua_close, 0x146e3d3f0 lua_newstate, 0x146e3e390 lua_absindex,
// NOTE:   0x146e3e410 lua_callbacks, 0x146e3e420 lua_checkstack, 0x146e3e4c0 lua_cleartable, 0x146e3e640 lua_createtable,
// NOTE:   0x146e3ea30 lua_getfield, 0x146e3ec60 lua_gettable, 0x146e3ed00 lua_gettop, 0x146e3ed10 lua_insert,
// NOTE:   0x146e3f060 lua_newuserdatadtor, 0x146e3f2b0 lua_pcall, 0x146e3f3b0 lua_pushcclosurek,
// NOTE:   0x146e3f500 lua_pushlightuserdatatagged, 0x146e3f5e0 lua_pushstring, 0x146e3f680 lua_pushvalue, 0x146e3f9f0 lua_rawgeti,
// NOTE:   0x146e3fc10 lua_rawset, 0x146e3feb0 lua_ref, 0x146e3ffc0 lua_remove, 0x146e40240 lua_setfield,
// NOTE:   0x146e40310 lua_setmetatable, 0x146e40570 lua_settop, 0x146e409e0 lua_topointer, 0x146e40cd0 lua_type,
// NOTE:   0x146e40d50 lua_unref, 0x146e411b0 luau_load, 0x146e1d470 luau_compile.
// NOTE: shipping also makes calls whose results are discarded (lua_gettop, lua_type, lua_topointer). They are kept in the TODOs.
#include "ULuauVM.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "HAL/UnrealMemory.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "UObject/UObjectIterator.h"
#include "ULuauPlugin.h"
#include "ULuauScriptRunner.h"
#include "UTypeContainer.h"
#include "UUnrealLuaBridge.h"

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(STRUCT_OFFSET(ULuauVM, InterruptCountHistory) == 0x040, "ULuauVM::InterruptCountHistory +0x40");
static_assert(STRUCT_OFFSET(ULuauVM, InterruptCountHistoryIndex) == 0x440, "ULuauVM::InterruptCountHistoryIndex +0x440");
static_assert(STRUCT_OFFSET(ULuauVM, bCountedOnLuaBridge) == 0x444, "ULuauVM::bCountedOnLuaBridge +0x444");
static_assert(STRUCT_OFFSET(ULuauVM, ScriptRunners) == 0x448, "ULuauVM::ScriptRunners +0x448");
static_assert(STRUCT_OFFSET(ULuauVM, L) == 0x458, "ULuauVM::L +0x458");
static_assert(STRUCT_OFFSET(ULuauVM, DebugDrawState) == 0x460, "ULuauVM::DebugDrawState +0x460");
static_assert(STRUCT_OFFSET(ULuauVM, bUnknown620) == 0x620, "ULuauVM::bUnknown620 +0x620");
static_assert(STRUCT_OFFSET(ULuauVM, bStepGCOnTick) == 0x621, "ULuauVM::bStepGCOnTick +0x621");
static_assert(sizeof(ULuauVM) == 0x628, "ULuauVM shipping size is 0x628");
#endif

// Luau runtime globals declared in LuauRuntime.h (0x14957c4b0, 0x149c07d3c, 0x149c07da0). Their original TU is unknown;
// they live here so the module needs no new .cpp file.
TSet<lua_State*> GClosedLuaStates;
int32 GLuaRefCount = 0;
TArray<FLuauScriptCallFrame> GLuauScriptCallStack;
static_assert(sizeof(FLuauScriptCallFrame) == 0x18, "FLuauScriptCallFrame shipping element size is 0x18");

// 0x149c07db0 / 0x149c07db4: operation counter of LuauInterrupt and its "Lua disabled" latch.
static int32 GLuauInterruptCount = 0;
static bool GLuauDisabledByInterrupt = false;

// 0x14460f1d0: GEngine->GetEngineSubsystem<UUnrealLuaBridge>(). Every caller passes GetWorld() (0x143f835a0) first; the
// argument is unused and dropped from the callee, but the GetWorld() calls remain in shipping.
static UUnrealLuaBridge* GetLuaBridge(UWorld* /*World*/)
{
	return GEngine->GetEngineSubsystem<UUnrealLuaBridge>();
}

// ctor 0x1445d7ae0
ULuauVM::ULuauVM()
{
	// shipping order: +0x444 = false, vftables, ScriptRunners = {}, L, +0x460 init, +0x620/+0x621 = true.
	// TODO(ida 0x1445d7ae0): L = lua_newstate(&ULuauVM::LuauAlloc, nullptr) (0x146e3d3f0). Until then L stays at the
	//   zeroed UObject allocation (nullptr).
	// TODO(ida 0x1445e59c0): construct DebugDrawState (type not reconstructed; zeroes containers, sets two sparse
	//   arrays' MaxBits = 128 / FirstFree = -1, the float constants 0x14801beb0..0x14801bf70, two TArrays of 5 x 16 B,
	//   +0x1A4 = -1).
}

// slot 0, 0x1445f74d0 (compiler-generated in shipping: member dtors in reverse order)
ULuauVM::~ULuauVM()
{
	// TODO(ida 0x1445ebb40): destroy DebugDrawState (type not reconstructed).
	// ScriptRunners is freed by its own dtor (FMemory::Free of +0x448 in shipping).
}

// 0x1445ffe40
void* ULuauVM::LuauAlloc(void* /*UserData*/, void* Ptr, size_t /*OldSize*/, size_t NewSize)
{
	if (NewSize != 0)
	{
		return FMemory::Realloc(Ptr, NewSize, 0); // 0x141023ef0
	}
	FMemory::Free(Ptr);
	return nullptr;
}

// 0x1446122f0
void ULuauVM::LuauInterrupt(lua_State* State, int /*GC*/)
{
	if (++GLuauInterruptCount > 1000000000)
	{
		if (GLuauDisabledByInterrupt)
		{
			// TODO(ida 0x1446122f0): luaL_error(State, "Lua is disabled due to infinite loop detection. You must restart the application.") (0x144627690, does not return)
		}
		GLuauDisabledByInterrupt = true;
		// TODO(ida 0x1446122f0): luaL_error(State, "Possible infinite loop detected (You exceeded 1 billion operations in a single frame. Calm down). Disabling Lua permanently. This is unrecoverable and you must restart the application") (0x144627690, does not return)
	}
}

// slot 88, 0x144610ea0
void ULuauVM::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);

	// shipping: ((WorldType - 1) & 0xFD) == 0, one GetWorld() call
	const EWorldType::Type WorldType = GetWorld()->WorldType;
	if (WorldType == EWorldType::Game || WorldType == EWorldType::PIE)
	{
		++GetLuaBridge(GetWorld())->Unknown60; // UUnrealLuaBridge +0x60: number of Game/PIE ULuauVMs
		bCountedOnLuaBridge = true;
	}

	if (GetLuaBridge(GetWorld())->TypeContainer == nullptr)
	{
		return;
	}

	lua_State* State = L;
	// TODO(ida 0x144610ea0): luaL_openlibs(State) (0x146e3cf60).
	// TODO(ida 0x14123cad0): GetLuaBridge(GetWorld())->TypeContainer [+0x118, native TMap<lua_State*, UWorld*>, not
	//   declared on UTypeContainer].Emplace(L, GetWorld()) (the key is read through &this->L).
	GClosedLuaStates.Remove(State);

	// TODO(ida 0x144610ea0): lua_Callbacks* Callbacks = lua_callbacks(State) (0x146e3e410);
	//   Callbacks->interrupt = &ULuauVM::LuauInterrupt (0x1446122f0); Callbacks->panic = empty function 0x140f9a450.
	InterruptCountHistoryIndex = 0;

	// TObjectIterator<UClass> (GetObjectsOfClass(UClass::StaticClass(), .., true, RF_ClassDefaultObject, ..) 0x141379cd0,
	// null entries skipped).
	for (TObjectIterator<UClass> It; It; ++It)
	{
		UClass* Class = *It;
		if (Class->ImplementsInterface(ULuauPlugin::StaticClass()))
		{
			UFunction* BindFunction = Class->FindFunctionByName(FName("BindLuauClasses"), EIncludeSuperFlag::ExcludeSuper);
			if (BindFunction != nullptr && (BindFunction->FunctionFlags & FUNC_Static) != 0)
			{
				if (BindFunction->NumParms == 1)
				{
					struct { ULuauVM* luauVM; } Params{ this };
					Class->ProcessEvent(BindFunction, &Params);
				}
				else if (BindFunction->NumParms == 2)
				{
					struct { ULuauVM* luauVM; UWorld* World; } Params{ this, GetWorld() };
					Class->ProcessEvent(BindFunction, &Params);
				}
			}
		}
	}

	if (GetLuaBridge(GetWorld()) != nullptr)
	{
		GetLuaBridge(GetWorld());
		UUnrealLuaBridge* Bridge = GetLuaBridge(GetWorld());
		// TODO(ida 0x144611960): Bridge->[member 0x144611960](State), not declared on UUnrealLuaBridge yet:
		//   Bridge->Unknown70 (+0x70) = State; lua_getfield(State, LUA_GLOBALSINDEX, "Enum"); lua_createtable(State, 0, 0);
		//   lua_setfield(State, LUA_GLOBALSINDEX, "Enum"); then for every pair of Bridge->TypeContainer->Types (+0x78,
		//   TMap<FName, LuaType*>) calls Type->vtable[4](Type, State, Name.ToString()).
		(void)Bridge;
		GetLuaBridge(GetWorld());
	}

	BindEngineTypes();
	BindWorldDebugDraw();

	static const FString PromisePath = FPaths::Combine(FPaths::ProjectContentDir(), FString("Scripts/Lib/Promise.luau"));

	FString PromiseSource;
	FFileHelper::LoadFileToString(PromiseSource, *PromisePath);
	const auto PromiseAnsi = StringCast<ANSICHAR>(*PromiseSource);
	size_t BytecodeSize = 0;
	// TODO(ida 0x1446113b7): char* Bytecode = luau_compile(PromiseAnsi.Get(), PromiseAnsi.Length(), nullptr, &BytecodeSize)
	//   (0x146e1d470). Shipping never frees Bytecode.
	(void)PromiseAnsi;
	(void)BytecodeSize;

	// TODO(ida 0x1446113c2): register the global "spawn" (LuaBridge-style lambda function). In order:
	//   lua_gettop(State) [discarded]; lua_newuserdatadtor(State, 1, empty dtor 0x140f9a450) [the captureless lambda];
	//   lua_pushcclosurek(State, 0x1445cab70, nullptr, 1, nullptr); ++GLuaRefCount; Ref = lua_ref(State, -1); lua_settop(State, -2);
	//   lua_rawgeti(State, LUA_REGISTRYINDEX, Ref); release that temporary FLuaRef {L = State, Ref} (0x1445eba50);
	//   lua_setfield(State, LUA_GLOBALSINDEX, "spawn").
	//   0x1445cab70 (spawn): Fn = lua_touserdata(State, lua_upvalueindex(1)) (0x146e40b80); 0x1445f0c90(Fn, State); return 0.
	// TODO(ida 0x144611460): FLuaTable GlobalsTable = <new table helper 0x144620610>(State) [kept alive to the end of
	//   Initialize, destroyed by 0x1445eba50]: Top = lua_gettop; lua_createtable(0, 0); counted lua_ref; if lua_type ==
	//   LUA_TTABLE the result takes a counted ref to it; the temporary ref is released; lua_settop(Top).
	// TODO(ida 0x14461147d): register the global "debuglog" exactly like "spawn" with C function 0x1445cac50
	//   (debuglog: takes the upvalue, builds a LuaBridge-style ref to arg 1, converts it to a std::string (0x1446298e0),
	//   UE_LOG(LogLuau, Display, TEXT("[Global]: %s"), *FString(Str)) (LuauVM.cpp:188, category global 0x149c07ca8), lua_unref).
	// TODO(ida 0x1446114f7): beginNamespace("Logging") on _G: lua_getfield(State, LUA_GLOBALSINDEX, "_G");
	//   lua_createtable(State, 0, 0); lua_pushvalue(State, -1); lua_type(State, -3) [discarded]; Abs = lua_absindex(State, -3);
	//   lua_pushstring(State, "Logging"); lua_insert(State, -2); lua_rawset(State, Abs); lua_createtable(State, 0, 0);
	//   lua_pushvalue(State, -1); lua_setmetatable(State, -3); lua_type(State, -1) [discarded].
	// TODO(ida 0x1446115aa): addFunction "warn": P = lua_newuserdatadtor(State, 15, empty dtor); *Align8(P) = this;
	//   lua_pushcclosurek(State, 0x1445dfd90, "", 1, nullptr); lua_type(State, -3); Abs = lua_absindex(State, -3);
	//   lua_pushstring(State, "warn"); lua_insert(State, -2); lua_rawset(State, Abs); lua_type(State, -1).
	//   0x1445dfd90 (warn): optional type check of the upvalue, then 0x1445db020(State, this).
	// TODO(ida 0x144611640): addFunction "error": as "warn" with C function 0x1445e09a0 (-> 0x1445db3b0(State, this)).
	// TODO(ida 0x1446116ba): endNamespace: lua_settop(State, -3); lua_gettop(State) [discarded]; lua_settop(State, -2).
	// TODO(ida 0x1446116f2): luau_load(State, "Promise.luau", Bytecode, BytecodeSize, 0); lua_type(State, -1) [discarded];
	//   lua_pcall(State, 0, 1, 0) [result ignored]; lua_setfield(State, LUA_GLOBALSINDEX, "Promise");
	//   luaL_sandbox(State); luaL_sandboxthread(State).
}

// slot 89, 0x144608290
void ULuauVM::Deinitialize()
{
	if (bCountedOnLuaBridge)
	{
		--GetLuaBridge(GetWorld())->Unknown60;
	}

	for (ULuauScriptRunner* Runner : ScriptRunners)
	{
		Runner->UnloadScripts(); // 0x144623390
	}

	// TODO(ida 0x1446082ea): lua_close(L) (0x146e3d3c0).
	GClosedLuaStates.Add(L);

	Super::Deinitialize();
}

// FTickableGameObject slot 0, 0x144620c90
void ULuauVM::Tick(float DeltaTime)
{
	// `this` is the FTickableGameObject subobject (+0x30) in shipping.
	++InterruptCountHistoryIndex;
	if (InterruptCountHistoryIndex >= 256)
	{
		InterruptCountHistoryIndex = 0;
	}
	InterruptCountHistory[InterruptCountHistoryIndex] = GLuauInterruptCount;
	GLuauInterruptCount = 0;

	Super::Tick(DeltaTime); // 0x140f9a450 (empty)

	if (!GLuauDisabledByInterrupt)
	{
		// TODO(ida 0x144620cf3): <0x144620890>(GetWorld()): the ULuauClock timer/timeout consumer (fires the CreateTimer
		//   callbacks of the global TMap 0x14957c590 and resumes Timeout waiters, see ULuauClock.cpp). Not declared yet.
		if (bStepGCOnTick)
		{
			// TODO(ida 0x144620d13): lua_gc(L, LUA_GCSTEP, 1000) (0x146e3e7f0, what = 6).
		}
	}
}

// FTickableGameObject slot 4, 0x140fb5b60
TStatId ULuauVM::GetStatId() const
{
	RETURN_QUICK_DECLARE_CYCLE_STAT(ULuauVM, STATGROUP_Tickables);
}

// 0x1445f7ae0
void ULuauVM::BindEngineTypes()
{
	// TODO(ida 0x1445f7ae0): 0x7df5-byte LuaBridge-style registration of the engine types on L. Not decompiled in detail yet.
}

// 0x1445ffba0
void ULuauVM::BindWorldDebugDraw()
{
	// TODO(ida 0x1445ffba0): on L: lua_getfield(L, LUA_GLOBALSINDEX, "_G"); beginNamespace "World" (0x1445e65a0, guard {L, 1});
	//   then 3 x addFunction (lua_newuserdatadtor(15) holding `this`, lua_pushcclosurek(.., "", 1, nullptr), absindex/
	//   pushstring/insert/rawset): "drawLine" 0x1445de2d0, "drawPoint" 0x1445df170, "clear" 0x1445dfd30; then the
	//   namespace guards pop (lua_settop(-2), and lua_settop(~n) when lua_gettop shows extra values).
}
