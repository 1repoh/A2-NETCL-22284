// @reconstructed
// NOTE: (mc helper #36) U-side has no own code: verified InternalConstructor 0x1411b2cf0 (one folded body shared by ~400 classes:
// NOTE:   UInterface ctor 0x14136f340 + vtable store), dtor slot 0 0x1411b9cd0 and vtable 0x14739fc20 are the generic shared ones.
// NOTE: I-side (header): 7-slot I-vtable defaults (0x14802bd60), plus the non-reflected state that makes shipping
// NOTE:   sizeof(IImGuiDebuggable) == 0x20: +0x08 FImGuiDebuggableRegistration (vtable 0x14802bd58, back pointer, dtor 0x144687c50 ->
// NOTE:   UImGuiManager::DeregisterDebuggable 0x1445c0320) and +0x18 TUniquePtr<FImGuiDebuggablePathAnsi> (0x98-byte ANSI conversion of
// NOTE:   the slot 3 path, created by UImGuiManager::RegisterDebuggable 0x1445c1d30). The I-dtor 0x144687b90 is the compiler-generated
// NOTE:   member teardown (no own code). Every implementer inlines ctor and dtor.
// NOTE: Slot names (Unknown_ImGuiSlot2..6) remain placeholders: slot 2 = window draw callback, slot 3 = window path (see header).
#include "UImGuiDebuggable.h"

// Config-independent (no engine base involved): the I-side layout and its two member types.
static_assert(sizeof(FImGuiDebuggableRegistration) == 0x10, "FImGuiDebuggableRegistration size 0x10 (deleting dtor 0x144687c50: sized delete 0x10)");
static_assert(STRUCT_OFFSET(FImGuiDebuggableRegistration, Debuggable) == 0x08, "FImGuiDebuggableRegistration::Debuggable +0x08");
static_assert(sizeof(FImGuiDebuggablePathAnsi) == 0x98, "IImGuiDebuggable +0x18 object size 0x98 (sized delete 0x144687bc8)");
static_assert(STRUCT_OFFSET(IImGuiDebuggable, ImGuiRegistration) == 0x08, "IImGuiDebuggable::ImGuiRegistration +0x08");
static_assert(STRUCT_OFFSET(IImGuiDebuggable, ImGuiPathAnsi) == 0x18, "IImGuiDebuggable::ImGuiPathAnsi +0x18");
static_assert(sizeof(IImGuiDebuggable) == 0x20, "IImGuiDebuggable size 0x20 (I-dtor 0x144687b90: sized delete 0x20)");
