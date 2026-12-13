// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "InputCoreTypes.h"
#include "LuauTypes.h"
#include "LuauRuntime.h"
#include "ULuauScriptRunner.generated.h"

// LuaBridge-style raw registry reference {L, Ref} (16 B), used for script environments. Not counted in GLuaRefCount and
// not guarded by GClosedLuaStates, unlike FLuaRef. Name inferred (shipping layout = luabridge::LuaRef {m_L, m_ref}).
struct LUAU_API FLuauBridgeRef
{
	lua_State* L = nullptr; // +0x00
	int32 Ref = -1;         // +0x08

	FLuauBridgeRef() = default;
	FLuauBridgeRef(const FLuauBridgeRef&) = delete;
	FLuauBridgeRef& operator=(const FLuauBridgeRef&) = delete;
	FLuauBridgeRef(FLuauBridgeRef&& Other) : L(Other.L), Ref(Other.Ref) { Other.Ref = -1; }
	FLuauBridgeRef& operator=(FLuauBridgeRef&& Other);
	// shipping element dtor (inlined in 0x144623390 / 0x1445eb340): if (Ref != -1) lua_unref(L, Ref)
	~FLuauBridgeRef();
	// 0x1445e62c0: a new registry reference to the same value (push the value, lua_ref, pop). Copy construction is deleted, so the
	// shipping copy is spelled out.
	FLuauBridgeRef Duplicate() const;
};

// The per-runner script message hook (ULuauScriptRunner +0xB0, destroyed by 0x1445ec280): executed (0x1445d7610) by the script
// environment's debug / print / log / warn / issue globals (0x1445de490 / 0x1445df1c0 / 0x1445dfde0 / 0x1445e09f0 / 0x1445e17d0) with
// the message severity (0 debug, 1 print/log, 2 warn, 3 issue), the script name and a registry reference to the first argument.
// Bound by UCameraLoader::BeginPlay (0x14545b860) and by a second owner (lambda 0x144705180) to feed their FLuauScriptLog.
DECLARE_DELEGATE_ThreeParams(FLuauScriptMessageDelegate, uint8 /*Severity*/, FString /*Source*/, const FLuauBridgeRef& /*Value*/);

// 32-byte entry of ULuauScriptRunner::Scripts. Real name from RTTI: `struct ScriptInfo`
// (ULuauInputPlugin::PreScriptLoad(ScriptInfo&), TOptional<ScriptInfo> ULuauScriptComponent::LoadScript(const FName&,
// const FString&)). ULuauPlugin.h still calls this type FUnknownLuauScriptContext.
struct LUAU_API ScriptInfo
{
	FString Name;       // +0x00 (logged as "Loading %s")
	FLuauBridgeRef Env; // +0x10 (script environment table)
};

// shipping size 0x1B0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class LUAU_API ULuauScriptRunner : public UActorComponent
{
	GENERATED_BODY()

public:
	// shipping ctor 0x1445d79f0 (inlined in the ictor; FObjectInitializer::Get() form = default ctor).
	// vftable 0x148013A20, IInterface_AssetUserData vftable 0x148013EC8 at +0x28 (only the dtor adjustor differs).
	ULuauScriptRunner();
	// slot 0, shipping 0x1445f7480 (member dtors 0x1445ec280)
	virtual ~ULuauScriptRunner() override;

	// slot 118, shipping 0x1445ffe70 (Super 0x143709dd0)
	virtual void BeginPlay() override;
	// slot 121, shipping thunk 0x142f44ce0 = jmp Super 0x14372c3c0 (Super-only, ICF-shared)
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	// slot 141, shipping 0x144614250 (Super 0x14371f9d0)
	virtual void OnComponentDestroyed(bool bDestroyingHierarchy) override;

	// 0x144623390: clears and releases every script environment, then empties Scripts and the +0x150 set.
	// Called by OnComponentDestroyed, ULuauVM::Deinitialize and ULuauScriptComponent. Name inferred.
	void UnloadScripts();

	// 0x1445d5470: calls the global function EventName in every loaded script's environment, with Key as its argument,
	// under lua_pcall. Callers: ULuauInputPlugin::TickComponent ("OnKeyDown" / "OnKeyUp"). In shipping it is the only
	// instantiation (FKey argument) of what is probably a variadic template. Name inferred.
	void CallScriptEvent(const char* EventName, const FKey& Key);

	// 0x144611bb0: compiles <FolderLocation>/<Name>, runs it in a new environment (0x144611e20) and keeps it in Scripts.
	// Returns the loaded script, or null when the file is missing or the chunk fails. Name inferred.
	ScriptInfo* LoadScript(const FString& Name, TFunction<void(ScriptInfo&)> PreLoad = nullptr);
	// As LoadScript with the source given directly (ULuauScriptComponent / ULuauBehavior load project scripts this way).
	ScriptInfo* LoadScriptSource(const FString& Name, const FString& Source, TFunction<void(ScriptInfo&)> PreLoad = nullptr);
	// The "main" call of 0x1446108d0: calls the script's global "main" under pcall ("Native Main"). Name inferred.
	void RunMain(ScriptInfo& Script);
	// 0x1446108d0 (caller: UCameraLoader's CreateCameraBundle 0x1454603e0 when it reloads an existing camera): reads the script's
	// source again (0x14460f2b0: the search directories first, then <FolderLocation>/<Name>), runs it in the script's existing
	// environment through LoadScriptChunk (PreLoad included) and then calls its "main" ("Native Main"). Name inferred.
	void ReloadScript(ScriptInfo& Script, TFunction<void(ScriptInfo&)> PreLoad = nullptr);
	// 0x1445ff8e0: appends Directory to the script search directories (+0x1A0) unless it is already there (case-insensitive) or
	// does not exist. Name inferred.
	void AddSearchDirectory(const FString& Directory);
	// 0x144619a30: drops Name from the compiled-script cache (+0x150, a TMap<FString, bytecode> filled by 0x14460f2b0) so that the
	// next load compiles the file again. This reconstruction compiles from the file on every load and keeps no cache, so there is
	// nothing to drop. Name inferred.
	void InvalidateScript(const FString& Name);

protected:
	// 0x144611e20: PreScriptLoad on every ILuauPlugin component of the owner and on the owner, PreLoad, luau_load into the
	// script environment, pcall, PostScriptLoad in the same order. Name inferred.
	bool LoadScriptChunk(const FString& ChunkName, const FString& Source, ScriptInfo& Script, const TFunction<void(ScriptInfo&)>& PreLoad);

public:

	// ---- non-reflected members (shipping offsets; asserted in ULuauScriptRunner.cpp) ----
	bool bUnknown0A8 = false;      // +0x0A8 (ULuauScriptComponent's ctor sets it to true)
	FLuauScriptMessageDelegate OnScriptMessage; // +0x0B0 the script message hook (see the delegate type above)
	bool bUnknown0C0 = true;       // +0x0C0 FLuauScriptLog::AddValue 0x144614390 records the call stack of this runner's messages while set
	TOptional<FLuauBridgeRef> UnknownRef0C8; // +0x0C8 (bIsSet +0xD8; dtor unrefs it when set)

	UPROPERTY(EditAnywhere, Category="A2")
	FString FolderLocation; // 0x00E0

	// +0x0F0..+0x13F: TOptional of a 0x40-byte, 16-aligned callable (bIsSet +0x130; dtor 0x1445ec280 calls
	// vtable[2] on the inline/heap callable when set). A std::function-style callable; no reader in the reconstructed paths.
	uint64 UnknownCallable0F0[8];
	bool bUnknownCallable0F0IsSet = false; // +0x130
	uint8 Pad131[0xF];
	TArray<ScriptInfo> Scripts;   // +0x140
	// +0x150..+0x19F: TSet/TMap (0x50 B; ctor: TBitArray MaxBits 128 @+0x17C, FirstFreeIndex -1 @+0x180; UnloadScripts
	// empties it via 0x141827df0/0x140ff62d0/0x140fec280). Its elements are never read by the reconstructed paths.
	uint8 UnknownSet150[0x50];
	TArray<FString> SearchDirectories; // +0x1A0 script search directories (AddSearchDirectory 0x1445ff8e0, read by 0x14460f2b0)
};
