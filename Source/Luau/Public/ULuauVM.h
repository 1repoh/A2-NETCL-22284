// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "LuauTypes.h"
#include "LuauRuntime.h"
#include "Subsystems/WorldSubsystem.h"
#include "ULuauVM.generated.h"

class ULuauScriptRunner;
struct FLuauBridgeRef;

// Severity of a script log message (the byte the message globals pass to the runner hook): 0 debug, 1 print / log, 2 warn
// (Logging.warn), 3 issue (Logging.error). Index into FLuauScriptLog::LogLevelColors / LogBackgroundLevelColors (5 entries).
enum class ELuauScriptLogSeverity : uint8
{
	Debug = 0,
	Info = 1,
	Warning = 2,
	Error = 3,
};

// A message source (0x28 bytes, heap-allocated by FLuauScriptLog::FindOrAddSource 0x144609a40): a script name of a runner.
struct LUAU_API FLuauScriptLogSource
{
	FString Name;                                // +0x00 script name (or the Logging.warn / Logging.error source string)
	TWeakObjectPtr<ULuauScriptRunner> Runner;    // +0x10 null for the VM's Logging.* messages
	FString Path;                                // +0x18 <Runner->FolderLocation>/<Name> (empty without a runner)
};

// One call-stack frame (0x28 bytes) recorded by FLuauScriptLog::InternStack 0x144603110.
struct LUAU_API FLuauScriptLogFrame
{
	bool bNative = false;                        // +0x00 lua_Debug::what == "C"
	FString Name;                                // +0x08 lua_Debug::name
	FLuauScriptLogSource* Source = nullptr;      // +0x18 the message's source (a Promise frame gets a runner-less source of its own)
	int32 Line = -1;                             // +0x20 lua_Debug::currentline (-1 for native frames)

	bool operator==(const FLuauScriptLogFrame& Other) const
	{
		return bNative == Other.bNative && Name.Equals(Other.Name, ESearchCase::IgnoreCase) && Source == Other.Source && Line == Other.Line;
	}
};

// An interned call stack (0x10 bytes, owned by FLuauScriptLog::Stacks).
struct LUAU_API FLuauScriptLogStack
{
	TArray<FLuauScriptLogFrame> Frames;
};

// One logged value (0x68 bytes, element of FLuauScriptLog::Entries / PendingEntries; built by AddValue 0x144614390).
struct LUAU_API FLuauScriptLogEntry
{
	ELuauScriptLogSeverity Severity = ELuauScriptLogSeverity::Debug; // +0x00
	FLuauScriptLogSource* Source = nullptr;      // +0x08
	FString Text;                                // +0x10 string values (tostring)
	bool bIsNil = false;                         // +0x20
	FLuauScriptLogStack* Stack = nullptr;        // +0x28 null unless the source's runner records stacks
	TOptional<bool> Bool;                        // +0x30 (set flag +0x31)
	TOptional<float> Number;                     // +0x34 (set flag +0x38)
	FLuaRef Value;                               // +0x40 tables, functions, userdata, light userdata and threads
	int32 Unknown60 = 0;                         // +0x60 cleared with the rest for unsupported value types; no reader found
};

// Key funcs of the interned stacks: elements compare by their frames (the shipping set hashes the frames, 0x1446105e0).
struct LUAU_API FLuauScriptLogStackKeyFuncs : BaseKeyFuncs<FLuauScriptLogStack*, TArray<FLuauScriptLogFrame>>
{
	static KeyInitType GetSetKey(ElementInitType Element) { return Element->Frames; }
	static bool Matches(KeyInitType A, KeyInitType B) { return A == B; }
	static uint32 GetKeyHash(KeyInitType Frames);
};

/** The script message log (shipping source Luau/Private/Logging/LuauLogManager.cpp; ctor 0x1445e59c0, dtor 0x1445ebb40): ULuauVM +0x460
 *  (Logging.warn / Logging.error) and UCameraLoader +0x168 (its cameras' print / warn / ... through the runner hook). Values are kept as
 *  Lua values (tables can be expanded in the ImGui view, Draw 0x14461a510). */
struct LUAU_API FLuauScriptLog
{
	FLuauScriptLog();  // 0x1445e59c0
	~FLuauScriptLog(); // 0x1445ebb40
	FLuauScriptLog(const FLuauScriptLog&) = delete;
	FLuauScriptLog& operator=(const FLuauScriptLog&) = delete;

	// 0x144609a40: the source (Runner, Name), created on first use (Path = Runner->FolderLocation/Name).
	FLuauScriptLogSource* FindOrAddSource(ULuauScriptRunner* Runner, FString Name);
	// 0x144614390: appends Value (a registry reference; not consumed) to Entries (PendingEntries while Draw runs), with the call stack of
	// Value.L when the source's runner records stacks (or has none); Error messages also log their call stack.
	void AddValue(FLuauScriptLogSource* Source, uint8 Severity, const FLuauBridgeRef& Value);
	// 0x14461a510: the ImGui log view (search, clear, log file / folder buttons, the colored message list, the stack-trace pane).
	void Draw();

private:
	// 0x144603110: the call stack of L (levels 1..9), interned in Stacks. Native frames are also appended to NativeTrace as "[A2] name".
	FLuauScriptLogStack* InternStack(FLuauScriptLogSource* Source, lua_State* L, FString& NativeTrace);
	void DrawStyleEditor();                                           // 0x14461bb20
	void DrawStackTrace(const FLuauScriptLogEntry& Entry, bool bTooltip); // 0x14461b590
	bool IsExpandable(const FLuaRef& Value) const;                    // 0x1446141d0
	void DrawValueInline(const FLuaRef& Value, bool bCompact);        // 0x14461a0d0
	void DrawValueChildren(const FLuaRef& Value);                     // 0x14461bd50
	void DrawTableRow(const FLuaRef& Key, const FLuaRef& Value);      // 0x144619d10
	void DrawKey(const FLuaRef& Key);                                 // 0x14461b320

public:
	TMap<ULuauScriptRunner*, TMap<FString, FLuauScriptLogSource*>> SourcesByRunner; // +0x000
	TArray<FLuauScriptLogSource*> Sources;                            // +0x050 every source (owned)
	TSet<FLuauScriptLogStack*, FLuauScriptLogStackKeyFuncs> Stacks;   // +0x060 interned call stacks (owned)
	TArray<FLuauScriptLogEntry> Entries;                              // +0x0B0
	FLinearColor ObjectKeyStringColor;                                   // +0x0C0
	FLinearColor StringColor;                                            // +0x0D0
	FLinearColor BoolColor;                                              // +0x0E0
	FLinearColor NilColor;                                               // +0x0F0
	FLinearColor NumberColor;                                            // +0x100
	FLinearColor FunctionColor;                                          // +0x110
	TArray<FLinearColor> LogLevelColors;                                 // +0x120 (5)
	TArray<FLinearColor> LogBackgroundLevelColors;                       // +0x130 (5)
	FLinearColor NativeStackTracePrimaryTextColor;                       // +0x140
	FLinearColor NativeStackTraceTextColor;                              // +0x150
	FLinearColor NativeStackTraceTextBackground;                         // +0x160
	FLinearColor LuaStackTraceTextDeadScript;                            // +0x170 (not in the style editor; frames whose runner is gone)
	FLinearColor LuaStackTraceTextFunction;                              // +0x180
	FLinearColor LuaStackTraceTextScript;                                // +0x190
	bool bShowStyleEditor = false;                                    // +0x1A0 (Shift+Alt shows its checkbox)
	int32 SelectedEntry = -1;                                         // +0x1A4
	bool bDrawing = false;                                            // +0x1A8 AddValue appends to PendingEntries while set
	TArray<FLuauScriptLogEntry> PendingEntries;                       // +0x1B0 moved to Entries at the end of Draw
};
static_assert(sizeof(FLuauScriptLog) == 0x1C0, "ULuauVM +0x460..+0x61F");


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
	// +0x460..+0x61F: the script message log (Logging.warn / Logging.error).
	FLuauScriptLog ScriptLog;
	// +0x620: the ctor sets it (WORD 0x0101 with +0x621). The Gui bindings (e.g. 0x1445e1620) warn when it is clear.
	bool bUnknown620 = true;
	// +0x621: Tick runs lua_gc(L, LUA_GCSTEP, 1000) when set. Ctor: true. Name inferred.
	bool bStepGCOnTick = true;
};
