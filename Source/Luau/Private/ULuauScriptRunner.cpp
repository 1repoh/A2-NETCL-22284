// @reconstructed
// NOTE: ctor 0x1445d79f0, BeginPlay 0x1445ffe70, TickComponent (Super only), OnComponentDestroyed 0x144614250,
// NOTE:   UnloadScripts 0x144623390, CallScriptEvent 0x1445d5470, LoadScript 0x144611bb0, LoadScriptChunk 0x144611e20,
// NOTE:   ReloadScript 0x1446108d0 (+ RunMain, its "main" call), AddSearchDirectory 0x1445ff8e0, InvalidateScript 0x144619a30,
// NOTE:   the per-environment debug / print / log / warn / issue globals (registered by 0x144616270) that execute the +0xB0 script
// NOTE:   message hook. Layout asserted (0xA8..0x1B0); the +0xF0 / +0x150 members are never read by these paths.
// NOTE: ScriptInfo is the real type name (RTTI).
#include "ULuauScriptRunner.h"
#include "Engine/World.h"
#include "GameFramework/Actor.h"
#include "LuauBinding.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "ULuauPlugin.h"
#include "ULuauVM.h"
THIRD_PARTY_INCLUDES_START
#include "lua.h"
THIRD_PARTY_INCLUDES_END

DEFINE_LOG_CATEGORY_STATIC(LogLuauScriptRunner, Log, All);

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(sizeof(FLuauBridgeRef) == 0x10, "FLuauBridgeRef shipping size is 0x10");
static_assert(sizeof(ScriptInfo) == 0x20, "ScriptInfo shipping size is 0x20");
static_assert(STRUCT_OFFSET(ScriptInfo, Env) == 0x10, "ScriptInfo::Env +0x10");
static_assert(STRUCT_OFFSET(ULuauScriptRunner, bUnknown0A8) == 0x0A8, "ULuauScriptRunner::bUnknown0A8 +0xA8");
static_assert(STRUCT_OFFSET(ULuauScriptRunner, OnScriptMessage) == 0x0B0, "ULuauScriptRunner::OnScriptMessage +0xB0");
static_assert(STRUCT_OFFSET(ULuauScriptRunner, bUnknown0C0) == 0x0C0, "ULuauScriptRunner::bUnknown0C0 +0xC0");
static_assert(STRUCT_OFFSET(ULuauScriptRunner, UnknownRef0C8) == 0x0C8, "ULuauScriptRunner::UnknownRef0C8 +0xC8");
static_assert(STRUCT_OFFSET(ULuauScriptRunner, FolderLocation) == 0x0E0, "ULuauScriptRunner::FolderLocation +0xE0");
static_assert(STRUCT_OFFSET(ULuauScriptRunner, UnknownCallable0F0) == 0x0F0, "ULuauScriptRunner::UnknownCallable0F0 +0xF0");
static_assert(STRUCT_OFFSET(ULuauScriptRunner, bUnknownCallable0F0IsSet) == 0x130, "ULuauScriptRunner::bUnknownCallable0F0IsSet +0x130");
static_assert(STRUCT_OFFSET(ULuauScriptRunner, Scripts) == 0x140, "ULuauScriptRunner::Scripts +0x140");
static_assert(STRUCT_OFFSET(ULuauScriptRunner, UnknownSet150) == 0x150, "ULuauScriptRunner::UnknownSet150 +0x150");
static_assert(STRUCT_OFFSET(ULuauScriptRunner, SearchDirectories) == 0x1A0, "ULuauScriptRunner::SearchDirectories +0x1A0");
static_assert(sizeof(ULuauScriptRunner) == 0x1B0, "ULuauScriptRunner shipping size is 0x1B0");
#endif

FLuauBridgeRef& FLuauBridgeRef::operator=(FLuauBridgeRef&& Other)
{
	if (this != &Other)
	{
		if (Ref != -1 && L != nullptr && !GClosedLuaStates.Contains(L))
		{
			lua_unref(L, Ref);
		}
		L = Other.L;
		Ref = Other.Ref;
		Other.Ref = -1;
	}
	return *this;
}

// shipping element dtor (inlined in 0x144623390 / 0x1445eb340)
FLuauBridgeRef::~FLuauBridgeRef()
{
	if (Ref != -1 && L != nullptr && !GClosedLuaStates.Contains(L))
	{
		lua_unref(L, Ref); // 0x146e40d50
	}
}

// 0x1445e62c0
FLuauBridgeRef FLuauBridgeRef::Duplicate() const
{
	FLuauBridgeRef Copy;
	Copy.L = L;
	if (L != nullptr)
	{
		lua_rawgeti(L, LUA_REGISTRYINDEX, Ref); // pushes nil for -1
		Copy.Ref = lua_ref(L, -1);
		lua_pop(L, 1);
	}
	return Copy;
}

// ctor 0x1445d79f0
ULuauScriptRunner::ULuauScriptRunner()
	: FolderLocation("")
{
	// in-class defaults: +0xA8 false, +0xB0 unbound, +0xC0 true, +0xD8 unset, +0x130 unset, containers empty. The +0x150 set's
	// default state (TBitArray MaxBits 128, FirstFreeIndex -1) is only bookkeeping of an empty set; the bytes stay zero here.
	FMemory::Memzero(UnknownSet150, sizeof(UnknownSet150));
	FMemory::Memzero(UnknownCallable0F0, sizeof(UnknownCallable0F0));
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.TickGroup = TG_PostPhysics;
}

// slot 0, 0x1445f7480 -> member dtors 0x1445ec280 (compiler-generated in shipping)
ULuauScriptRunner::~ULuauScriptRunner()
{
	// The +0x150 set and the +0xF0 callable are never populated by this reconstruction; the typed members destroy themselves.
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
		lua_State* L = Script.Env.L;
		if (L != nullptr && Script.Env.Ref != -1 && !GClosedLuaStates.Contains(L) && lua_checkstack(L, 1))
		{
			// clear the environment so closures the script left behind (timers, listeners) see an empty world
			lua_rawgeti(L, LUA_REGISTRYINDEX, Script.Env.Ref);
			lua_cleartable(L, -1); // 0x146e3e4c0
			lua_pop(L, 1);
		}
		FLuauBridgeRef Released = MoveTemp(Script.Env); // unrefs when destroyed
	}
	Scripts.Empty();
}

// 0x1446108d0
void ULuauScriptRunner::RunMain(ScriptInfo& Script)
{
	lua_State* L = Script.Env.L;
	if (L == nullptr || Script.Env.Ref == -1)
	{
		return;
	}
	lua_rawgeti(L, LUA_REGISTRYINDEX, Script.Env.Ref);
	lua_getfield(L, -1, "main");
	lua_remove(L, -2);
	if (!lua_isfunction(L, -1))
	{
		lua_pop(L, 1);
		return;
	}
	const FLuaRef Main = FLuaRef::FromStack(L, -1);
	lua_pop(L, 1);
	LuauBinding::CallRef(Main, FString::Printf(TEXT("Native Main (%s)"), *Script.Name));
}

// 0x144611e20
bool ULuauScriptRunner::LoadScriptChunk(const FString& ChunkName, const FString& Source, ScriptInfo& Script, const TFunction<void(ScriptInfo&)>& PreLoad)
{
	lua_State* L = Script.Env.L;

	// PreScriptLoad: the owner's ILuauPlugin components, then the owner itself, then the caller's hook
	TArray<UActorComponent*> Plugins;
	AActor* Owner = GetOwner();
	if (Owner != nullptr)
	{
		Owner->GetComponents(Plugins);
	}
	for (UActorComponent* Component : Plugins)
	{
		if (ILuauPlugin* Plugin = Cast<ILuauPlugin>(Component))
		{
			Plugin->PreScriptLoad(Script);
		}
	}
	if (ILuauPlugin* OwnerPlugin = Cast<ILuauPlugin>(Owner))
	{
		OwnerPlugin->PreScriptLoad(Script);
	}
	if (PreLoad)
	{
		PreLoad(Script);
	}

	lua_rawgeti(L, LUA_REGISTRYINDEX, Script.Env.Ref);
	FString Error;
	const bool bLoaded = LuauBinding::LoadChunk(L, ChunkName, Source, -1, Error); // luau_load 0x146e411b0 with the env
	lua_remove(L, bLoaded ? -2 : -1);
	if (!bLoaded)
	{
		UE_LOG(LogLuauScriptRunner, Error, TEXT("Failed to load %s: %s"), *ChunkName, *Error); // 0x144673ba0
		return false;
	}
	if (!LuauBinding::PCall(L, 0, 0, FString::Printf(TEXT("Running %s"), *ChunkName))) // lua_pcall 0x146e3f2b0
	{
		return false;
	}

	for (UActorComponent* Component : Plugins)
	{
		if (ILuauPlugin* Plugin = Cast<ILuauPlugin>(Component))
		{
			Plugin->PostScriptLoad(Script);
		}
	}
	if (ILuauPlugin* OwnerPlugin = Cast<ILuauPlugin>(Owner))
	{
		OwnerPlugin->PostScriptLoad(Script);
	}
	return true;
}

namespace
{
	// Upvalue 1 of the per-environment message globals (shipping: a 31-tag userdata with dtor 0x14462ade0 holding {FString Name,
	// ULuauScriptRunner* Runner}, built by 0x144616270 from the script name and the runner).
	struct FScriptMessageUpvalue
	{
		FString Name;
		ULuauScriptRunner* Runner = nullptr;
	};

	// debug 0x1445de490 (severity 0, Display), print 0x1445df1c0 / log 0x1445dfde0 (1, Display), warn 0x1445e09f0 (2, Warning),
	// issue 0x1445e17d0 (3, Error): reference the first argument (nil when absent), execute the runner's message hook (0x1445d7610)
	// with (Severity, script name, reference), then log "[<script>]: <tostring(value)>" (LuauVM category, 0x1446298e0 tostring).
	template <uint8 Severity, ELogVerbosity::Type Verbosity>
	int ScriptMessage(lua_State* L)
	{
		const FScriptMessageUpvalue* Upvalue = static_cast<const FScriptMessageUpvalue*>(lua_touserdata(L, lua_upvalueindex(1)));
		const FString Name = Upvalue != nullptr ? Upvalue->Name : FString();
		ULuauScriptRunner* Runner = Upvalue != nullptr ? Upvalue->Runner : nullptr;
		FLuauBridgeRef Value;
		Value.L = L;
		if (lua_checkstack(L, 1))
		{
			lua_pushvalue(L, 1);
			Value.Ref = lua_ref(L, -1);
			lua_pop(L, 1);
		}
		if (Runner != nullptr) // shipping reads the upvalue's runner unchecked
		{
			Runner->OnScriptMessage.ExecuteIfBound(Severity, Name, Value); // +0xB0
		}
		lua_rawgeti(L, LUA_REGISTRYINDEX, Value.Ref);
		const FString Text = LuauBinding::ToDisplayString(L, -1);
		lua_pop(L, 1);
		if constexpr (Verbosity == ELogVerbosity::Error)
		{
			UE_LOG(LogLuau, Error, TEXT("[%s]: %s"), *Name, *Text); // LuauVM.cpp:199
		}
		else if constexpr (Verbosity == ELogVerbosity::Warning)
		{
			UE_LOG(LogLuau, Warning, TEXT("[%s]: %s"), *Name, *Text); // LuauVM.cpp:193
		}
		else
		{
			UE_LOG(LogLuau, Display, TEXT("[%s]: %s"), *Name, *Text); // LuauVM.cpp:175 / :181 / :187
		}
		return 0;
	}

	// 0x144616270 (per script environment, called with the runner, the script name and the ScriptInfo): Env[Name] = closure over
	// a {ScriptName, Runner} userdata, for each message global.
	void RegisterScriptMessageGlobals(lua_State* L, int EnvIndex, const FString& ScriptName, ULuauScriptRunner* Runner)
	{
		const int Env = lua_absindex(L, EnvIndex);
		struct FGlobal
		{
			const char* Name;
			lua_CFunction Function;
		};
		static const FGlobal Globals[] = {
			{"debug", &ScriptMessage<0, ELogVerbosity::Display>},
			{"print", &ScriptMessage<1, ELogVerbosity::Display>},
			{"log", &ScriptMessage<1, ELogVerbosity::Display>},
			{"warn", &ScriptMessage<2, ELogVerbosity::Warning>},
			{"issue", &ScriptMessage<3, ELogVerbosity::Error>},
		};
		for (const FGlobal& Global : Globals)
		{
			void* Memory = lua_newuserdatadtor(L, sizeof(FScriptMessageUpvalue), [](void* Data) // 0x14462ade0
			{
				static_cast<FScriptMessageUpvalue*>(Data)->~FScriptMessageUpvalue();
			});
			FScriptMessageUpvalue* Upvalue = new (Memory) FScriptMessageUpvalue();
			Upvalue->Name = ScriptName;
			Upvalue->Runner = Runner;
			lua_pushcclosurek(L, Global.Function, Global.Name, 1, nullptr);
			lua_setfield(L, Env, Global.Name);
		}
	}

	// registry table of loaded modules, keyed by full path (shipping caches the module result per path, 0x1445f5180)
	const char* const ModuleCacheKey = "A2_RequireModules";

	// 0x1445e1bb0 "require": upvalue 1 = the script runner. Loads <FolderLocation>/<Name>.luau once, in its own environment over the
	// globals, and returns what the chunk returns (its environment when it returns nothing).
	int RequireModule(lua_State* L)
	{
		ULuauScriptRunner* Runner = static_cast<ULuauScriptRunner*>(lua_tolightuserdata(L, lua_upvalueindex(1)));
		const FString Name = UTF8_TO_TCHAR(luaL_checkstring(L, 1));
		if (Runner == nullptr || !IsValid(Runner))
		{
			luaL_error(L, "require: no script runner");
		}
		FString Path = FPaths::Combine(Runner->FolderLocation, Name);
		if (!Path.EndsWith(TEXT(".luau")) && !Path.EndsWith(TEXT(".lua")))
		{
			Path += TEXT(".luau");
		}
		FPaths::NormalizeFilename(Path);
		const FTCHARToUTF8 PathKey(*Path);

		lua_getfield(L, LUA_REGISTRYINDEX, ModuleCacheKey);
		if (!lua_istable(L, -1))
		{
			lua_pop(L, 1);
			lua_createtable(L, 0, 4);
			lua_pushvalue(L, -1);
			lua_setfield(L, LUA_REGISTRYINDEX, ModuleCacheKey);
		}
		const int Cache = lua_gettop(L);
		lua_getfield(L, Cache, PathKey.Get());
		if (!lua_isnil(L, -1))
		{
			return 1;
		}
		lua_pop(L, 1);

		FString Source;
		if (!FFileHelper::LoadFileToString(Source, *Path))
		{
			luaL_error(L, "require: module '%s' not found", TCHAR_TO_UTF8(*Name));
		}
		TArray<FString> ExternalNames;
		const FString Rewritten = LuauBinding::RewriteExternalDefinitions(Source, ExternalNames);
		LuauBinding::NewEnvironment(L); // the module's environment
		const int Env = lua_gettop(L);
		lua_pushlightuserdata(L, Runner);
		lua_pushcclosure(L, &RequireModule, "require", 1);
		lua_setfield(L, Env, "require");
		FString Error;
		if (!LuauBinding::LoadChunk(L, FPaths::GetCleanFilename(Path), Rewritten, Env, Error))
		{
			luaL_error(L, "require: %s", TCHAR_TO_UTF8(*Error));
		}
		lua_call(L, 0, 1);
		if (lua_isnil(L, -1))
		{
			lua_pop(L, 1);
			lua_pushvalue(L, Env);
		}
		lua_pushvalue(L, -1);
		lua_setfield(L, Cache, PathKey.Get());
		return 1;
	}
}

ScriptInfo* ULuauScriptRunner::LoadScriptSource(const FString& Name, const FString& Source, TFunction<void(ScriptInfo&)> PreLoad)
{
	ULuauVM* VM = GetWorld() != nullptr ? GetWorld()->GetSubsystem<ULuauVM>() : nullptr;
	lua_State* L = VM != nullptr ? VM->GetLuaState() : nullptr;
	if (L == nullptr || !lua_checkstack(L, 2))
	{
		return nullptr;
	}

	UE_LOG(LogLuauScriptRunner, Log, TEXT("Loading %s"), *Name);
	ScriptInfo Script;
	Script.Name = Name;
	LuauBinding::NewEnvironment(L); // new table with __index = globals
	Script.Env.L = L;
	Script.Env.Ref = lua_ref(L, -1);
	lua_pop(L, 1);
	// "require" (0x1445e1bb0, registered by the VM setup 0x144616270) resolves modules next to this runner's scripts
	lua_rawgeti(L, LUA_REGISTRYINDEX, Script.Env.Ref);
	lua_pushlightuserdata(L, this);
	lua_pushcclosure(L, &RequireModule, "require", 1);
	lua_setfield(L, -2, "require");
	RegisterScriptMessageGlobals(L, -1, Name, this); // 0x144616270: debug / print / log / warn / issue
	lua_pop(L, 1);

	if (!LoadScriptChunk(Name, Source, Script, PreLoad))
	{
		return nullptr;
	}
	Scripts.Add(MoveTemp(Script));
	return &Scripts.Last();
}

// 0x144611bb0
ScriptInfo* ULuauScriptRunner::LoadScript(const FString& Name, TFunction<void(ScriptInfo&)> PreLoad)
{
	FString Path = FPaths::IsRelative(FolderLocation) ? FPaths::Combine(FPaths::ProjectContentDir(), FolderLocation, Name)
		: FPaths::Combine(FolderLocation, Name);
	if (!FPaths::FileExists(Path) && FPaths::FileExists(Path + TEXT(".luau")))
	{
		Path += TEXT(".luau");
	}
	FString Source;
	if (!FFileHelper::LoadFileToString(Source, *Path))
	{
		UE_LOG(LogLuauScriptRunner, Warning, TEXT("Script %s not found (%s)"), *Name, *Path);
		return nullptr;
	}
	return LoadScriptSource(Name, Source, MoveTemp(PreLoad));
}

// 0x1446108d0
void ULuauScriptRunner::ReloadScript(ScriptInfo& Script, TFunction<void(ScriptInfo&)> PreLoad)
{
	// 0x14460f2b0 with no source: the first search directory holding the file, else (this reconstruction's LoadScript path)
	// <FolderLocation>/<Name>.
	FString Source;
	bool bFound = false;
	for (const FString& Directory : SearchDirectories)
	{
		const FString Path = FPaths::Combine(Directory, Script.Name);
		if (FPaths::FileExists(Path) && FFileHelper::LoadFileToString(Source, *Path))
		{
			bFound = true;
			break;
		}
	}
	if (!bFound)
	{
		FString Path = FPaths::IsRelative(FolderLocation) ? FPaths::Combine(FPaths::ProjectContentDir(), FolderLocation, Script.Name)
			: FPaths::Combine(FolderLocation, Script.Name);
		if (!FPaths::FileExists(Path) && FPaths::FileExists(Path + TEXT(".luau")))
		{
			Path += TEXT(".luau");
		}
		bFound = FFileHelper::LoadFileToString(Source, *Path);
	}
	if (!bFound || Script.Env.L == nullptr || Script.Env.Ref == -1)
	{
		return; // shipping returns once the source is missing (the PreLoad functor is destroyed)
	}
	LoadScriptChunk(Script.Name, Source, Script, PreLoad); // 0x144611e20 (result unused)
	RunMain(Script); // env.main under pcall, "Native Main"
}

// 0x1445ff8e0
void ULuauScriptRunner::AddSearchDirectory(const FString& Directory)
{
	for (const FString& Existing : SearchDirectories)
	{
		if (Existing.Equals(Directory, ESearchCase::IgnoreCase))
		{
			return;
		}
	}
	if (FPaths::DirectoryExists(Directory))
	{
		SearchDirectories.Add(Directory);
	}
}

// 0x144619a30
void ULuauScriptRunner::InvalidateScript(const FString& Name)
{
	// shipping: (+0x150 compiled-script cache).Remove(Name). Every load here compiles the file again (see the header).
}

// 0x1445d5470
void ULuauScriptRunner::CallScriptEvent(const char* EventName, const FKey& Key)
{
	for (ScriptInfo& Script : Scripts)
	{
		const FLuauScriptCallFrame Frame{ this, Script.Name };
		GLuauScriptCallStack.Add(Frame);

		lua_State* L = Script.Env.L;
		if (L != nullptr && Script.Env.Ref != -1 && lua_checkstack(L, 3))
		{
			lua_rawgeti(L, LUA_REGISTRYINDEX, Script.Env.Ref);
			lua_getfield(L, -1, EventName);
			lua_remove(L, -2);
			if (lua_isfunction(L, -1))
			{
				const FLuaRef Function = FLuaRef::FromStack(L, -1);
				lua_pop(L, 1);
				LuauBinding::CallRefWith(Function, FString::Printf(TEXT("Native Event '%s'"), UTF8_TO_TCHAR(EventName)), [&Key](lua_State* S)
				{
					LuauBinding::PushStruct(S, FKey::StaticStruct(), &Key);
					return 1;
				});
			}
			else
			{
				lua_pop(L, 1);
			}
		}

		if (GLuauScriptCallStack.Num() != 0)
		{
			const FLuauScriptCallFrame& Top = GLuauScriptCallStack.Last();
			if (Top.Runner == Frame.Runner && Top.FunctionName == Frame.FunctionName)
			{
				GLuauScriptCallStack.RemoveAt(GLuauScriptCallStack.Num() - 1); // shrinks (0x140fee300)
			}
		}
	}
}
