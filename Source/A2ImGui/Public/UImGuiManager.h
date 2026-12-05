// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2ImGuiTypes.h"
#include "Subsystems/WorldSubsystem.h"
#include "UImGuiManager.generated.h"

class IImGuiDebuggable;
// shipping size 0xB40
UCLASS(Blueprintable, BlueprintType)
class A2IMGUI_API UImGuiManager : public UTickableWorldSubsystem
{
	GENERATED_BODY()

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
	 *  WindowPathsByOwner). Parameter types of the two delegates inferred from their 0x30-byte TDelegate<void()> instances. */
	void RegisterWindow(const char* Path, UObject* Owner, const FSimpleDelegate& DrawDelegate, const FSimpleDelegate& SecondDelegate);

	/** shipping 0x1445c4090 (1 caller: DeregisterDebuggable): removes the window registered under Path (Owner is passed but unused). */
	void UnregisterWindow(const char* Path, UObject* Owner);

	// ---- Non-reflected layout (shipping offsets; UTickableWorldSubsystem ends +0x40). Asserted in UImGuiManager.cpp. ----
	// +0x40..+0x7F: ctor 0x1445b83e0 sets +0x40 = 0, +0x58 = 256, +0x5C = 0, +0x60..+0x78 (TArray + 2); RegisterWindow reads +0x5B, Initialize
	// sets it. TODO(ida 0x1445b83e0): model these members.
	uint8 Pad_0040[0x40] = {};
	// +0x80: owner -> paths of its windows (written by RegisterWindow 0x1445c1f80, read by DeregisterDebuggable 0x1445c0320). The paths are the
	// const char* buffers the owners keep alive (IImGuiDebuggable::ImGuiPathAnsi), hence pointer keys and pointer hashing.
	TMap<UObject*, TArray<const char*>> WindowPathsByOwner;
	// +0xD0..+0xB3F: +0xE0 TMap<const char*, window record*> (UnregisterWindow), window tree +0x130 (RegisterWindow), +0x6E0 = 8889 (ctor),
	// +0x710 bool (ToggleImGui/Tick), frame-time ring +0x72C..+0xB3B (Tick 0x1445c3b10), ...
	// TODO(ida 0x1445b83e0): model the rest (ctor 0x1445b83e0, dtor 0x1445b8590).
	uint8 Pad_00D0[0xB40 - 0xD0] = {};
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
