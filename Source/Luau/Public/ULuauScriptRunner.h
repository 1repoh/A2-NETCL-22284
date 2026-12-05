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
	// shipping element dtor (inlined in 0x144623390 / 0x1445eb340): if (Ref != -1) lua_unref(L, Ref)
	~FLuauBridgeRef();
};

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

	// ---- non-reflected members (shipping offsets; asserted in ULuauScriptRunner.cpp) ----
	bool bUnknown0A8 = false;      // +0x0A8 (ULuauScriptComponent's ctor sets it to true)
	uint64 Unknown0B0 = 0;         // +0x0B0 \ owning container of one polymorphic object (dtor 0x1445ec280: if +0xB8 != 0,
	int32 Unknown0B8 = 0;          // +0x0B8 / destroy *(+0xB0) via vtable[0], ResizeAllocation(0, align 16)). TODO(ida 0x1445ec280): type.
	bool bUnknown0C0 = true;       // +0x0C0
	TOptional<FLuauBridgeRef> UnknownRef0C8; // +0x0C8 (bIsSet +0xD8; dtor unrefs it when set)

	UPROPERTY(EditAnywhere, Category="A2")
	FString FolderLocation; // 0x00E0

	// +0x0F0..+0x13F: TOptional of a 0x40-byte, 16-aligned callable (bIsSet +0x130; dtor 0x1445ec280 calls
	// vtable[2] on the inline/heap callable when set). TODO(ida 0x1445ec280): type.
	uint64 UnknownCallable0F0[8];
	bool bUnknownCallable0F0IsSet = false; // +0x130
	uint8 Pad131[0xF];
	TArray<ScriptInfo> Scripts;   // +0x140
	// +0x150..+0x19F: TSet/TMap (0x50 B; ctor: TBitArray MaxBits 128 @+0x17C, FirstFreeIndex -1 @+0x180; UnloadScripts
	// empties it via 0x141827df0/0x140ff62d0/0x140fec280). TODO(ida 0x144623390): element type unknown.
	uint8 UnknownSet150[0x50];
	TArray<FString> UnknownStrings1A0; // +0x1A0 (dtor frees 16-byte elements)
};
