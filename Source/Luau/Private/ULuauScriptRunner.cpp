// NOTE: mc helper #26. NOT marked: lua_* calls are TODO(ida) until LuauLib is wired in; three member types are opaque
// NOTE:   (+0xB0, +0xF0 callable, +0x150 set). Real: ctor, BeginPlay, TickComponent, OnComponentDestroyed, the container
// NOTE:   side of UnloadScripts and the script-call-stack frame of CallScriptEvent. Layout asserted (0xA8..0x1B0).
// NOTE: findings: ULuauScriptComponent (SandboxEngine) does NOT override slot 141 (overrides.json: 0/118/119/121); its
// NOTE:   declared OnComponentDestroyed is this class's 0x144614250 and should be removed there (cross-owner, Theo).
// NOTE: ScriptInfo is the real type name (RTTI); ULuauPlugin.h's FUnknownLuauScriptContext is the same type.
#include "ULuauScriptRunner.h"
#include "Engine/World.h"
#include "ULuauVM.h"

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(sizeof(FLuauBridgeRef) == 0x10, "FLuauBridgeRef shipping size is 0x10");
static_assert(sizeof(ScriptInfo) == 0x20, "ScriptInfo shipping size is 0x20");
static_assert(STRUCT_OFFSET(ScriptInfo, Env) == 0x10, "ScriptInfo::Env +0x10");
static_assert(STRUCT_OFFSET(ULuauScriptRunner, bUnknown0A8) == 0x0A8, "ULuauScriptRunner::bUnknown0A8 +0xA8");
static_assert(STRUCT_OFFSET(ULuauScriptRunner, Unknown0B0) == 0x0B0, "ULuauScriptRunner::Unknown0B0 +0xB0");
static_assert(STRUCT_OFFSET(ULuauScriptRunner, Unknown0B8) == 0x0B8, "ULuauScriptRunner::Unknown0B8 +0xB8");
static_assert(STRUCT_OFFSET(ULuauScriptRunner, bUnknown0C0) == 0x0C0, "ULuauScriptRunner::bUnknown0C0 +0xC0");
static_assert(STRUCT_OFFSET(ULuauScriptRunner, UnknownRef0C8) == 0x0C8, "ULuauScriptRunner::UnknownRef0C8 +0xC8");
static_assert(STRUCT_OFFSET(ULuauScriptRunner, FolderLocation) == 0x0E0, "ULuauScriptRunner::FolderLocation +0xE0");
static_assert(STRUCT_OFFSET(ULuauScriptRunner, UnknownCallable0F0) == 0x0F0, "ULuauScriptRunner::UnknownCallable0F0 +0xF0");
static_assert(STRUCT_OFFSET(ULuauScriptRunner, bUnknownCallable0F0IsSet) == 0x130, "ULuauScriptRunner::bUnknownCallable0F0IsSet +0x130");
static_assert(STRUCT_OFFSET(ULuauScriptRunner, Scripts) == 0x140, "ULuauScriptRunner::Scripts +0x140");
static_assert(STRUCT_OFFSET(ULuauScriptRunner, UnknownSet150) == 0x150, "ULuauScriptRunner::UnknownSet150 +0x150");
static_assert(STRUCT_OFFSET(ULuauScriptRunner, UnknownStrings1A0) == 0x1A0, "ULuauScriptRunner::UnknownStrings1A0 +0x1A0");
static_assert(sizeof(ULuauScriptRunner) == 0x1B0, "ULuauScriptRunner shipping size is 0x1B0");
#endif

FLuauBridgeRef::~FLuauBridgeRef()
{
	if (Ref != -1)
	{
		// TODO(ida 0x144623390): lua_unref(L, Ref) (0x146e40d50).
	}
}

// ctor 0x1445d79f0
ULuauScriptRunner::ULuauScriptRunner()
	: FolderLocation("")
{
	// in-class defaults: +0xA8 false, +0xB0/+0xB8 0, +0xC0 true, +0xD8 unset, +0x130 unset, containers empty.
	// TODO(ida 0x1445d79f0): UnknownSet150 default state (sparse-array TBitArray MaxBits = 128 @+0x17C, FirstFreeIndex =
	//   -1 @+0x180; the rest zero). Opaque until its element type is known; the zeroed allocation covers everything else.
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.TickGroup = TG_PostPhysics;
}

// slot 0, 0x1445f7480 -> member dtors 0x1445ec280 (compiler-generated in shipping)
ULuauScriptRunner::~ULuauScriptRunner()
{
	// TODO(ida 0x1445ec280): destroy the opaque members in reverse order: UnknownSet150 (0x141827df0 + frees of +0x150/
	//   +0x170/+0x190), UnknownCallable0F0 when set (vtable[2] on the inline +0x110 or heap +0x100 callable), and the
	//   +0xB0 container (vtable[0] on *(+0xB0) when +0xB8 != 0, ResizeAllocation(0, 16)). The typed members
	//   (UnknownStrings1A0, Scripts, FolderLocation, UnknownRef0C8) are destroyed by their own dtors.
}

// slot 118, 0x1445ffe70
void ULuauScriptRunner::BeginPlay()
{
	Super::BeginPlay();
	GetWorld()->GetSubsystem<ULuauVM>()->ScriptRunners.Add(this); // 0x1445d78c0, no null check
}

// slot 121, thunk 0x142f44ce0
void ULuauScriptRunner::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
}

// slot 141, 0x144614250
void ULuauScriptRunner::OnComponentDestroyed(bool bDestroyingHierarchy)
{
	UnloadScripts();
	if (GetWorld() != nullptr)
	{
		if (ULuauVM* LuauVM = GetWorld()->GetSubsystem<ULuauVM>())
		{
			LuauVM->ScriptRunners.Remove(this); // stable RemoveAll compaction in shipping
		}
	}
	Super::OnComponentDestroyed(bDestroyingHierarchy);
}

// 0x144623390
void ULuauScriptRunner::UnloadScripts()
{
	for (ScriptInfo& Script : Scripts)
	{
		// TODO(ida 0x144623390): Luau, per script (L = Script.Env.L, Ref = Script.Env.Ref):
		//   lua_topointer(L, LUA_REGISTRYINDEX) x2 [discarded]; if (lua_checkstack(L, 1)) lua_rawgeti(L, LUA_REGISTRYINDEX, Ref);
		//   Top = lua_gettop(L); lua_topointer x2; if (lua_checkstack(L, 1)) lua_rawgeti(L, LUA_REGISTRYINDEX, Ref);
		//   lua_settop(L, Top); lua_cleartable(L, -1) (0x146e3e4c0); lua_topointer x2;
		//   if (Ref != -1) lua_unref(L, Ref); Script.Env.Ref = lua_ref(L, -1); lua_settop(L, -2);
		//   then Script.Env is moved into a temporary (Script.Env.Ref = -1) that unrefs it when destroyed.
		(void)Script;
	}
	Scripts.Empty();
	// TODO(ida 0x144623390): UnknownSet150.Empty() (if HashSize > 1: TBitArray Empty, HashSize = 1, Rehash 0x140fec280;
	//   else TSparseArray Empty 0x140ff62d0 + TBitArray Empty 0x141827df0). Opaque until its element type is known.
}

// 0x1445d5470
void ULuauScriptRunner::CallScriptEvent(const char* EventName, const FKey& Key)
{
	for (ScriptInfo& Script : Scripts)
	{
		const FLuauScriptCallFrame Frame{ this, Script.Name };
		GLuauScriptCallStack.Add(Frame);

		// TODO(ida 0x1445d5470): Luau. In order (L = Script.Env.L):
		//   1. Env = FLuaRef to the script environment: lua_gettop(L) [discarded]; lua_topointer(L, LUA_REGISTRYINDEX) x2;
		//      if lua_checkstack(L, 1): lua_rawgeti(L, LUA_REGISTRYINDEX, Script.Env.Ref); RawRef = lua_ref(L, -1);
		//      lua_settop(L, -2); Top = lua_gettop(L); (push RawRef the same way); ++GLuaRefCount; EnvRef = lua_ref(L, -1);
		//      lua_settop(L, Top); if (RawRef != -1) lua_unref(L, RawRef).
		//   2. Function = Env[EventName]: const FString Name(EventName); Top = lua_gettop(L); lua_rawgeti(L, LUA_REGISTRYINDEX,
		//      EnvRef); lua_pushstring(L, StringCast<ANSICHAR>(*Name).Get()); if (lua_gettable(L, -2) != LUA_TNIL)
		//      { lua_remove(L, -2); ++GLuaRefCount; Function = FLuaRef{L, lua_ref(L, -1)}; } else Function = {}; lua_settop(L, Top);
		//      then release Env (FLuaRef dtor 0x1445eba50).
		//   3. if (Function.L && (lua_rawgeti(Function.L, LUA_REGISTRYINDEX, Function.Ref), lua_type(-1) == LUA_TFUNCTION,
		//      lua_settop(-2))): ErrorContext = FString("Native Event '") + FString(EventName) + FString("'");
		//      Context = {&Function.L, this, &Script, &Function, &Key}; lua_gettop [discarded];
		//      lua_pushlightuserdatatagged(L, &Context, 0); lua_pushcclosurek(L, 0x1445caeb0, StringCast<ANSICHAR>(*ErrorContext).Get(), 1, nullptr);
		//      lua_pcall(L, 0, 0, 0); lua_gettop [discarded]. 0x1445caeb0 = lua_tolightuserdata(upvalue 1) (0x146e40790) ->
		//      0x1445f21c0(Context): pushes Function and Key, calls it.
		//   4. lua_gettop(Script.Env.L) [discarded].
		(void)Key;

		if (GLuauScriptCallStack.Num() != 0)
		{
			const FLuauScriptCallFrame& Top = GLuauScriptCallStack.Last();
			if (Top.Runner == Frame.Runner && Top.FunctionName == Frame.FunctionName)
			{
				GLuauScriptCallStack.RemoveAt(GLuauScriptCallStack.Num() - 1); // shrinks (0x140fee300)
			}
		}

		// TODO(ida 0x1445d5470): release Function (FLuaRef dtor: closed-state check, lua_unref, --GLuaRefCount).
	}
}
