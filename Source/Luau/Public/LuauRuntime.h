// Luau runtime globals shared by ULuauVM, ULuauScriptRunner and the FLuaRef runtime (mc helper #26).
// Names are inferred (no symbols); addresses are the shipping globals.
#pragma once

#include "CoreMinimal.h"

// shipping 0x149c07ca8 "LogLuau" (defined in ULuauVM.cpp): the VM, the script message globals and the script log.
LUAU_API DECLARE_LOG_CATEGORY_EXTERN(LogLuau, Log, All);

// Luau's own type (lua.h: `typedef struct lua_State lua_State;`). Only used through pointers here.
struct lua_State;

class ULuauScriptRunner;

// 0x14957c4b0: TSet<lua_State*> of lua_States that have been closed. ULuauVM::Deinitialize adds its state after lua_close,
// ULuauVM::Initialize removes it again. Every FLuaRef release skips lua_unref while its state is in this set.
// Hash = PointerHash (ptr >> 4, MurmurFinalize32), element 16 B: matches TSet<lua_State*>.
extern LUAU_API TSet<lua_State*> GClosedLuaStates;

// 0x149c07d3c: number of live registry references held by FLuaRef objects (++ after every counted lua_ref, -- after
// every counted lua_unref). Nothing in shipping reads it except the ++/--.
extern LUAU_API int32 GLuaRefCount;

// 24-byte element of the global script-call stack 0x149c07da0 (pushed/popped by ULuauScriptRunner::CallScriptEvent
// 0x1445d5470 around each script call).
struct FLuauScriptCallFrame
{
	ULuauScriptRunner* Runner = nullptr; // +0x00
	FString FunctionName;               // +0x08
};

// 0x149c07da0: TArray<FLuauScriptCallFrame>.
extern LUAU_API TArray<FLuauScriptCallFrame> GLuauScriptCallStack;
