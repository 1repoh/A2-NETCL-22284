// @reconstructed
// NOTE: addr-audit 2026-12-05: Hex-Rays data refs re-resolved against the exe (+0x10 selector-base fix applied).
// NOTE: Original source file: A2\Source\A2ImGui\Private\ImGuiManager.cpp (UE_LOG records 0x148010050 line 251, 0x1480102e0 line 1549).
// NOTE: ToggleImGui was added for AVRPlayerController. Its body is TODO because the members it touches (+0x5A, +0x710, the input-state modular feature) are not modeled yet.
// NOTE: Not done yet: Initialize (0x1445c1240), Deinitialize (0x1445c00a0), OnWorldBeginPlay (0x1445c1b90), Tick (0x1445c3b10). Note that vtables.json is OK for this class.
// NOTE: (mc helper #36) IImGuiDebuggable registration: RegisterDebuggable 0x1445c1d30 and DeregisterDebuggable 0x1445c0320 are real;
// NOTE:   RegisterWindow 0x1445c1f80 / UnregisterWindow 0x1445c4090 (window tree, +0xE0 map, 0x260-byte window records) are still TODO.
// NOTE:   Layout: +0x80 WindowPathsByOwner (TMap<UObject*, TArray<const char*>>, ctor 0x1445b83e0) modelled; the rest is padding (sizeof 0xB40).
// NOTE:   Finding: the pending-debuggable list 0x149C07750 is drained by Tick and pruned by DeregisterDebuggable, but nothing in the
// NOTE:   shipping binary adds to it (xrefs: 0x1445c032e, Tick 0x1445c3b10, atexit 0x1472b0610 only), so no debuggable is ever registered
// NOTE:   in shipping and ImGuiPathAnsi stays null.
// NOTE:   ImGui::InputText(const char*, int32, FString&, ...) 0x1445c56b0 (A2ImGui FString wrapper) is real except its two Dear ImGui calls,
// NOTE:   which wait for the ImGui library module (TODO(ida) lines name them).
#include "UImGuiManager.h"
#include "UImGuiDebuggable.h"
#include "Engine/World.h"

// 0x149C07750 (TArray<IImGuiDebuggable*>): pending debuggables. Tick 0x1445c3b10 registers the ones of its world and drops CDOs;
// DeregisterDebuggable removes destroyed ones. No writer exists in the shipping binary.
static TArray<IImGuiDebuggable*> PendingDebuggables;

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(STRUCT_OFFSET(UImGuiManager, Pad_0040) == 0x40, "UImGuiManager::Pad_0040 +0x40 (UTickableWorldSubsystem end)");
static_assert(STRUCT_OFFSET(UImGuiManager, WindowPathsByOwner) == 0x80, "UImGuiManager::WindowPathsByOwner +0x80 (0x1445c03ae, 0x1445c03ca)");
static_assert(sizeof(UImGuiManager) == 0xB40, "UImGuiManager size 0xB40");
#endif

// 0x1445c3e50
void UImGuiManager::ToggleImGui()
{
	// TODO(ida 0x1445c3e50): if (byte +0x5A) { clear it; modular feature off_147FCEB38 -> vt+0x90 input-state struct: bytes 0,1,3,4,5 = 1; 0x1445c3660(this);
	//   first player controller (0x143f835a0 -> 0x14403b600) +0x54C |= 0xB (bShowMouseCursor/bEnableClickEvents/bEnableMouseOverEvents) }
	// else { toggle global dword_149C078C0; if (byte +0x710) 0x1445c38b0(this, 0); input-state byte0 = global, bytes 1,3,4,5 = 1; 0x1445c3660(this);
	//   copy the global into PC +0x54C bits 0, 1 and 3 }
}

// 0x1445c1d30
void UImGuiManager::RegisterDebuggable(IImGuiDebuggable* Debuggable)
{
	if (Debuggable == nullptr)
	{
		return;
	}
	UObject* Object = Debuggable->_getUObject();
	if (Object == nullptr)
	{
		return;
	}
	UWorld* World = Object->GetWorld();
	if (World == nullptr)
	{
		return;
	}
	UImGuiManager* Manager = World->GetSubsystem<UImGuiManager>(); // 0x1445be300
	if (Manager == nullptr)
	{
		return;
	}

	// Raw delegate on I-vtable slot 2 (instance vtable 0x14733b4d0, method = vcall thunk 0x140fa09b0).
	FSimpleDelegate DrawDelegate = FSimpleDelegate::CreateRaw(Debuggable, &IImGuiDebuggable::Unknown_ImGuiSlot2);
	Debuggable->ImGuiPathAnsi = MakeUnique<FImGuiDebuggablePathAnsi>(*Debuggable->Unknown_ImGuiSlot3());
	Manager->RegisterWindow(Debuggable->ImGuiPathAnsi->Get(), Object, DrawDelegate, FSimpleDelegate());
}

// 0x1445c0320
void UImGuiManager::DeregisterDebuggable(IImGuiDebuggable* Debuggable)
{
	PendingDebuggables.Remove(Debuggable); // 0x1411f7970
	if (Debuggable == nullptr)
	{
		return;
	}
	UObject* Object = Debuggable->_getUObject();
	if (Object == nullptr)
	{
		return;
	}
	UWorld* World = Object->GetWorld();
	if (World == nullptr)
	{
		return;
	}
	UImGuiManager* Manager = World->GetSubsystem<UImGuiManager>(); // 0x1445be300
	if (Manager == nullptr)
	{
		return;
	}
	if (Manager->WindowPathsByOwner.Contains(Object))
	{
		for (const char* Path : Manager->WindowPathsByOwner[Object])
		{
			Manager->UnregisterWindow(Path, Object); // 0x1445c4090
		}
	}
}

// 0x1445c1f80
void UImGuiManager::RegisterWindow(const char* Path, UObject* Owner, const FSimpleDelegate& DrawDelegate, const FSimpleDelegate& SecondDelegate)
{
	// TODO(ida 0x1445c1f80): if (!byte +0x5B) return; if FString(Path).Len() > 126: UE_LOG(LogTemp, Error, "Tried to register Debug Method
	//   with a string thats too long, Please decrease the length of the path or increase the NameSize Buffer") (record 0x1480102e0,
	//   ImGuiManager.cpp:1549) and return; WindowPathsByOwner.FindOrAdd(Owner).Add(Path); then split the path at "/" and walk/create
	//   the window tree at +0x130 (0x260-byte nodes) and bind the delegates. Not reconstructed (0xB17 bytes, unmodelled members).
}

// 0x1445c4090
void UImGuiManager::UnregisterWindow(const char* Path, UObject* Owner)
{
	// TODO(ida 0x1445c4090): Record = Find(+0xE0 map, Path); if (Record && Record->bRegistered (+0x200)) { unbind its delegate +0x220;
	//   Record +0x202 = true; if (Parent (+0x250) && Record->bRegistered) { Parent's TArray +0x700 .Add(Record); Record->bRegistered = false } }
}

// 0x1445c56b0
bool ImGui::InputText(const char* Label, int32 BufSize, FString& Text, ImGuiInputTextFlags Flags, ImGuiInputTextCallback Callback, void* UserData)
{
	if (Text.Len() > BufSize || BufSize > 1024)
	{
		// TODO(ida 0x144586e00): ImGui::TextDisabled("Text is too long... Cant edit or view"); (literal 0x1480104d8; Dear ImGui not wired in)
		return false;
	}

	Text.Reserve(BufSize); // 0x140fcb8f0
	char Buffer[1024];
	if (Text.Len() <= BufSize)
	{
		strcpy_s(Buffer, Text.Len() + 1, StringCast<ANSICHAR>(*Text).Get());
	}
	else
	{
		strcpy_s(Buffer, BufSize, StringCast<ANSICHAR>(*Text).Get());
	}

	// TODO(ida 0x1444e7f50): const bool bChanged = ImGui::InputText(Label, Buffer, BufSize, Flags, Callback, UserData); (Dear ImGui not wired in)
	bool bChanged = false;
	if (bChanged)
	{
		Text = FString(Buffer);
	}
	return bChanged;
}
