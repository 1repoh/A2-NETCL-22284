// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2ImGuiTypes.h"
#include "Subsystems/WorldSubsystem.h"
#include "ImGuiDelegates.h"
#include "UObject/WeakObjectPtr.h"
#include "UImGuiManager.generated.h"

class IImGuiDebuggable;
class UImGuiManager;

/** The FString-returning delegate a window instance uses for its header label ("Instance %d" when unbound). Shipping calls its
 *  instance's vtable +0x58 with a return slot (delegate Execute returning FString). */
DECLARE_DELEGATE_RetVal(FString, FImGuiWindowInstanceNameDelegate);

/** One extra owner of a window path (record +0x238 element, 0x18 bytes). Added by RegisterWindow 0x1445c1f80 when the path is already bound
 *  to a live draw delegate. Draw / Name are heap copies (FMemory 0x10-byte blocks in shipping). */
struct FImGuiWindowInstance
{
	FWeakObjectPtr Owner;                               // +0x00 (compacted by the window draw 0x1445c2aa0 when stale)
	FSimpleDelegate* Draw = nullptr;                    // +0x08
	FImGuiWindowInstanceNameDelegate* Name = nullptr;   // +0x10 (null when the registering caller passed an unbound name delegate)
};

/** A node of the debug-window tree (0x260 bytes, allocated by RegisterWindow 0x1445c1f80; the root is embedded in UImGuiManager +0x130).
 *  Inner nodes are menus, nodes with bIsWindow are windows. Names INFERRED. */
struct FImGuiWindowRecord
{
	char Name[128] = {};        // +0x000 path segment (menu label of inner nodes)
	char Label[128] = {};       // +0x080 window / menu-item label (= Name)
	char Title[128] = {};       // +0x100 (= Name; no reader found)
	char Path[128] = {};        // +0x180 full registration path (PushID, tooltip, saved as EnabledWindows with ' ' -> '_')
	bool bOpen = false;         // +0x200 window shown (member of UImGuiManager::OpenWindows)
	bool bUnknown201 = false;   // +0x201 (zeroed only)
	bool bUnregistered = false; // +0x202 set by UnregisterWindow 0x1445c4090, cleared by RegisterWindow
	TArray<FImGuiWindowRecord*> Children; // +0x208
	bool bIsWindow = false;     // +0x218 a window was registered at this node
	FSimpleDelegate Draw;       // +0x220
	FWeakObjectPtr Owner;       // +0x230
	TArray<FImGuiWindowInstance> Instances; // +0x238
	int32 WindowFlags = 0;      // +0x248 ImGuiWindowFlags (RegisterWindow: 0x1000 = ImGuiWindowFlags_NoFocusOnAppearing)
	UImGuiManager* Manager = nullptr;     // +0x250
	FImGuiWindowRecord* Parent = nullptr; // +0x258
};

// shipping size 0xB40
UCLASS(Blueprintable, BlueprintType)
class A2IMGUI_API UImGuiManager : public UTickableWorldSubsystem
{
	GENERATED_BODY()

public:
	virtual TStatId GetStatId() const override
	{
		RETURN_QUICK_DECLARE_CYCLE_STAT(UImGuiManager, STATGROUP_Tickables);
	}

	virtual void Initialize(FSubsystemCollectionBase& Collection) override; // 0x1445c1240
	virtual void Deinitialize() override;                                   // 0x1445c00a0
	virtual void Tick(float DeltaTime) override;                            // 0x1445c3b10 (FTickableGameObject subobject, this - 0x30)
	virtual void OnWorldBeginPlay(UWorld& InWorld) override;                // slot 91, 0x1445c1b90

public:
	/** shipping 0x1445c3e50: bound by AVRPlayerController::SetupInputComponent to inputToggleImgui (Triggered) and by its BeginPlay ShowDebugWindow binding. */
	void ToggleImGui();

	/** shipping 0x1445c1d30: registers a debuggable's draw slot as an ImGui debug window under its path. Called only from Tick 0x1445c3b10
	 *  (for pending debuggables of this world); does not use `this` (re-derives the manager from the debuggable's world). */
	void RegisterDebuggable(IImGuiDebuggable* Debuggable);

	/** shipping 0x1445c0320 (43 callers): run by IImGuiDebuggable's +0x08 member dtor. Name inferred: the TU's functions are laid out in
	 *  symbol order and this one sits between Deinitialize 0x1445c00a0 and Initialize 0x1445c1240. */
	static void DeregisterDebuggable(IImGuiDebuggable* Debuggable);

	/** shipping 0x1445c1f80 (0xB17 bytes, 4 callers): adds a window under a "/"-separated path for Owner (also records Path in
	 *  WindowPathsByOwner). Path is also a POINTER key (WindowsByPath): callers keep it alive and pass the same pointer to
	 *  OpenWindow / ToggleWindow. InstanceName labels additional instances registered under the same path. */
	void RegisterWindow(const char* Path, UObject* Owner, const FSimpleDelegate& DrawDelegate, const FImGuiWindowInstanceNameDelegate& InstanceName);

	/** shipping 0x1445c4090 (1 caller: DeregisterDebuggable): marks the window registered under Path unregistered and closes it (Owner is unused, as in shipping). */
	void UnregisterWindow(const char* Path, UObject* Owner);

	/** shipping 0x1445c1040 (UCameraLoader debug keys): opens the window registered under the Path pointer if it is closed. Name INFERRED. */
	void OpenWindow(const char* Path, bool bSave);
	/** shipping 0x1445c3fc0 (UCameraLoader debug keys): opens / closes the window registered under the Path pointer. Name INFERRED. */
	void ToggleWindow(const char* Path, bool bSave);
	/** 0x149C078C0 (read directly by UCameraLoader::TickComponent 0x145488910): the debug windows are shown. */
	static bool IsShowingWindows();

	// ---- Non-reflected layout (shipping offsets; UTickableWorldSubsystem ends +0x40). Asserted in UImGuiManager.cpp. ----
	// +0x40 bool (NetImgui listener started; Deinitialize releases the shared count 0x149C078B0), +0x48 TArray of panel interfaces (drawn by
	// 0x1445c0550, queued through 0x149C07770), +0x60 TArray of 0x10-byte delegates (+0x74 lock count, +0x70 = 2), +0x78 io byte copy.
	// NOTE: those stay opaque: they belong to the vendor "ImGui" module / NetImgui glue (FImGuiModule), which is not staged in this
	// project (Plugins/UnrealImGui/README_VENDOR_A2.txt).
	uint8 Pad_0040[0x19] = {};
	bool bShowRemoteClients = true;   // +0x59 (ctor dword +0x58 = 0x100). Alt+Shift+S toggles it in 0x1445c0550. Name INFERRED.
	bool bUnknown5A = false;          // +0x5A: Alt+Shift+E toggles it; while set the menu bar is drawn inside BeginDisabled(true) and the vendor
	                                  // module input is forced on (0x1445c1110). ToggleImGui clears it. Name unknown.
	bool bWindowRegistrationEnabled = false; // +0x5B: RegisterWindow 0x1445c1f80 returns at once while false (set by Initialize). Name INFERRED.
	bool bLastWantTextInput = false; // +0x5C: ImGuiIO::WantTextInput (IO +0xCC) as last seen by 0x1445c1110. Name INFERRED.
	uint8 Pad_005D[0x23] = {};
	// +0x80: owner -> paths of its windows (written by RegisterWindow 0x1445c1f80, read by DeregisterDebuggable 0x1445c0320). The paths are the
	// const char* buffers the owners keep alive (IImGuiDebuggable::ImGuiPathAnsi), hence pointer keys and pointer hashing.
	TMap<UObject*, TArray<const char*>> WindowPathsByOwner;
	TArray<FImGuiWindowRecord*> OpenWindows;               // +0xD0 (saved by SaveEnabledWindows 0x1445c3660)
	TMap<const char*, FImGuiWindowRecord*> WindowsByPath; // +0xE0 (pointer keys, PointerHash; 0x18-byte pairs)
	FImGuiWindowRecord RootWindow;                         // +0x130 (reset by Initialize / Deinitialize)
	// +0x390..+0x6DF: zeroed by the ctor 0x1445b83e0; no reader in the window code. NOTE: opaque (vendor module / NetImgui glue state).
	uint8 Pad_0390[0x6E0 - 0x390] = {};
	int32 NetImguiPort = 8889;        // +0x6E0 (ctor and Initialize). Name INFERRED (NetImgui's default client port).
	uint8 Pad_06E4[0x700 - 0x6E4] = {};
	TArray<FImGuiWindowRecord*> ClosedWindows; // +0x700 windows closed since the last draw; removed from OpenWindows by the menu-bar pass
	bool bImGuiDelegateBound = false; // +0x710 (0x1445c38b0 stores its argument here: true = NetImgui frames drawn from Tick, false = the vendor
	                                  // module's world delegate draws). Name INFERRED.
	uint8 Pad_0711[0x718 - 0x711] = {};
	FImGuiDelegateHandle WorldDelegateHandle; // +0x718 vendor module world delegate (AddWorldImGuiDelegate, 0x1445c38b0)
	bool bWorldDelegateSet = false;           // +0x728
	uint8 Pad_0729[0x72C - 0x729] = {};
	int32 FrameTimeSamplesPerEntry = 4; // +0x72C (ctor qword +0x72C = 4)
	int32 FrameTimeSampleCounter = 0;   // +0x730
	float FrameTimeHistory[256] = {};   // +0x734 average frame time over FrameTimeSamplesPerEntry ticks (ring)
	float FrameTimeAccumulator = 0.f;   // +0xB34
	int32 FrameTimeHistoryIndex = 0;    // +0xB38
	uint8 Pad_0B3C[0x4] = {};

private:
	void OpenWindowRecord(FImGuiWindowRecord* Record, bool bSave);  // 0x1445c0f90
	void CloseWindowRecord(FImGuiWindowRecord* Record, bool bSave); // 0x1445c04c0
	void SaveEnabledWindows();                                      // 0x1445c3660
	void DrawImGui(bool bRemote);                                   // 0x1445c0550 (world-delegate thunk 0x1445c0f80 passes false)
	void SetRemoteDrawing(bool bRemote);                            // 0x1445c38b0
	void ApplyModuleInputProperties();                              // 0x1445c1110
	void DrawWindowMenu(FImGuiWindowRecord* Parent);                // 0x1445c3380
	void DrawWindow(FImGuiWindowRecord* Record);                    // 0x1445c2aa0
	static void DrawWindowPreview(FImGuiWindowRecord* Record);      // 0x1445c1b00
	void ResetWindowTree();                                         // root reset (inlined in Initialize / Deinitialize)
	void DrawPerformanceWindow();                                    // 0x1445c32c0 ("Game/Performance" window, registered by OnWorldBeginPlay). Name INFERRED.
};

// Dear ImGui types used by the A2ImGui wrappers. Identical redeclarations of imgui.h's (docking b555984a) typedefs, so they stay
// valid once the ImGui library module is wired in.
struct ImGuiInputTextCallbackData;
typedef int ImGuiInputTextFlags;
typedef int (*ImGuiInputTextCallback)(ImGuiInputTextCallbackData* data);

namespace ImGui
{
	/** shipping 0x1445c56b0 (A2ImGui, 19 callers, e.g. UBasicButtonComponent 0x1453b56cf): ImGui::InputText on an FString through a
	 *  1024-byte ANSI stack buffer. Real name unknown (an InputText overload is a guess; callers pass all six arguments). */
	A2IMGUI_API bool InputText(const char* Label, int32 BufSize, FString& Text, ImGuiInputTextFlags Flags = 0, ImGuiInputTextCallback Callback = nullptr, void* UserData = nullptr);
}
