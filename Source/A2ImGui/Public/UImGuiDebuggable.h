// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2ImGuiTypes.h"
#include "UObject/Interface.h"
#include "UImGuiManager.h"
#include "UImGuiDebuggable.generated.h"

// shipping size 0x28
UINTERFACE(BlueprintType)
class A2IMGUI_API UImGuiDebuggable : public UInterface
{
	GENERATED_BODY()
};

// IImGuiDebuggable +0x08 (0x10 bytes; type name unknown): vtable 0x14802BD58 (1 slot, deleting dtor 0x144687C50), +0x08 back pointer.
// Built by the inlined IImGuiDebuggable ctor (e.g. 0x144684E96 in USandboxStatsStore's ctor). Its dtor, inlined into every implementer
// dtor (e.g. 0x144687BD5), hands the pointer to UImGuiManager::DeregisterDebuggable 0x1445C0320.
class FImGuiDebuggableRegistration
{
public:
	explicit FImGuiDebuggableRegistration(IImGuiDebuggable* InDebuggable) : Debuggable(InDebuggable) {}
	virtual ~FImGuiDebuggableRegistration() { UImGuiManager::DeregisterDebuggable(Debuggable); }

	IImGuiDebuggable* Debuggable; // +0x08
};

// The 0x98-byte object owned at IImGuiDebuggable +0x18 (ctor 0x140FCFA60): inline ANSICHAR[128] +0x00, heap fallback +0x80, Ptr +0x88,
using FImGuiDebuggablePathAnsi = TStringConversion<TStringConvert<TCHAR, ANSICHAR>>; // StringLength +0x90 (= StringCast<ANSICHAR>).
class A2IMGUI_API IImGuiDebuggable
{
	GENERATED_BODY()

public:
	// I-vtable (7 slots), recovered from 39 implementers' secondary vtables (e.g. ATeamDisplay 0x148545a58,
	// ULoadedGameMode 0x14804bab8) and IImGuiDebuggable's own vftable 0x14802bd60 (slot 0 = dtor 0x144687b90, sized delete 0x20).
	// Slot 0 dtor, slot 1 _getUObject (UHT), slots 2-6 below. The only override in shipping is UA2LocalPlayer slot 3 (0x1452ee200).
	// No code in the binary queries UImGuiDebuggable (its class singleton 0x149c07738 is only referenced by its own StaticClass),
	// so the slot names are unknown; the roles of slots 2 and 3 come from UImGuiManager::RegisterDebuggable 0x1445c1d30.

	// I-vtable slot 2 (+0x10), default 0x140f9a450 (empty). RegisterDebuggable binds it as the debug window's draw delegate
	// (FSimpleDelegate::CreateRaw(this, &slot 2); vcall thunk 0x140fa09b0 = jmp [vt+0x10]). NOTE: real name unknown (0x14802bd70; no symbols/RTTI, no reflected use).
	virtual void Unknown_ImGuiSlot2() {}

	// I-vtable slot 3 (+0x18), default 0x141f2c3d0 (returns FString(""), ANSI literal 0x14733bb60).
	// RegisterDebuggable converts it to ANSI into ImGuiPathAnsi and registers the window under that path ("/"-separated menu path:
	// UA2LocalPlayer returns "Player/LocalPlayer" (0x1452ee200)). NOTE: real name unknown (0x14802bd78; no symbols/RTTI).
	virtual FString Unknown_ImGuiSlot3() { return FString(""); }

	// I-vtable slot 4 (+0x20), default 0x141f2c3d0 (returns FString("")). NOTE: real name unknown (0x14802bd80; no symbols/RTTI).
	virtual FString Unknown_ImGuiSlot4() { return FString(""); }

	// I-vtable slot 5 (+0x28), default 0x141f2c3d0 (returns FString("")). NOTE: real name unknown (0x14802bd88; no symbols/RTTI).
	virtual FString Unknown_ImGuiSlot5() { return FString(""); }

	// I-vtable slot 6 (+0x30), default 0x140f9a450 (empty). NOTE: real name and parameters unknown (0x14802bd90; no symbols/RTTI).
	virtual void Unknown_ImGuiSlot6() {}

	// ---- Non-reflected I-side state: shipping sizeof(IImGuiDebuggable) == 0x20 (asserted in UImGuiDebuggable.cpp) ----
	// +0x00 I-vptr. The ctor is inlined into every implementer ctor and only stores +0x08 (vtable), +0x10 (= this) and +0x18 (= nullptr);
	// it does not register (the pending list 0x149C07750 that UImGuiManager::Tick 0x1445c3b10 drains has no writer in shipping).

	// +0x08: deregisters this debuggable from its world's UImGuiManager when the implementer is destroyed.
	FImGuiDebuggableRegistration ImGuiRegistration{ this };

	// +0x18: set by UImGuiManager::RegisterDebuggable 0x1445c1d30 (operator new 0x98 + ctor 0x140fcfa60 on slot 3's path). Get() (+0x88)
	// is the const char* window path the manager keeps in its maps, so the conversion must live as long as the registration.
	// The implementer dtor frees it inline (secondary buffer +0x80 via FMemory::Free, then sized delete 0x98: 0x144687bae).
	TUniquePtr<FImGuiDebuggablePathAnsi> ImGuiPathAnsi;
};
