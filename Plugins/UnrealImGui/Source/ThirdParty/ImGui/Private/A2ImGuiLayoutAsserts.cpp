// A2 (not upstream): shipping layout checks for the patched Dear ImGui (b555984a + PR #846 v2.0 6f6052c, see README_A2.txt).
// Header-only TU: no UE headers. Values are from A2-Win64-Shipping.exe (Win64).
#include "imgui.h"
#include "imgui_internal.h"
#include <cstddef>

#if defined(_WIN64)
static_assert(sizeof(ImGuiIO) == 0x3918, "ImGuiIO: shipping ImGuiContext ctor 0x14440f760 (IO +0x8, PlatformIO +0x3920)");
static_assert(sizeof(ImGuiStyle) == 0x470, "ImGuiStyle: shipping 0x470 (A2 PATCH LayoutAlign +0x84, ctor 0x144413760)");
static_assert(sizeof(ImGuiWindow) == 0x4B8, "ImGuiWindow: shipping MemAlloc(0x4B8) at 0x144459dfc");
static_assert(sizeof(ImGuiContext) == 0x64D0, "ImGuiContext: shipping MemAlloc(0x64D0) in CreateContext 0x144459180");
static_assert(offsetof(ImGuiContext, IO) == 0x8, "ImGuiContext::IO, ctor 0x14440f760");
static_assert(offsetof(ImGuiContext, PlatformIO) == 0x3920, "ImGuiContext::PlatformIO, ctor 0x14440f797");
static_assert(offsetof(ImGuiContext, Style) == 0x39F8, "ImGuiContext::Style, ctor 0x14440f7ad");
static_assert(offsetof(ImGuiContext, DrawListSharedData) == 0x3E80, "ImGuiContext::DrawListSharedData, ctor 0x14440f7c3");
static_assert(offsetof(ImGuiStyle, LayoutAlign) == 0x84, "A2 PATCH: ImGuiStyle::LayoutAlign, 0x144413d48");
static_assert(offsetof(ImGuiWindow, DC) + offsetof(ImGuiWindowTempData, CurrentLayout) == 0x200, "A2 PATCH: DC.CurrentLayout, ItemSize 0x1444f28cd");
static_assert(offsetof(ImGuiWindow, DC) + offsetof(ImGuiWindowTempData, CurrentLayoutItem) == 0x208, "A2 PATCH: DC.CurrentLayoutItem, ItemAdd 0x1444f20d3");
static_assert(offsetof(ImGuiWindow, DC) + offsetof(ImGuiWindowTempData, Layouts) == 0x220, "A2 PATCH: DC.Layouts, Begin 0x1444317f7");
static_assert(offsetof(ImGuiWindow, DC) + offsetof(ImGuiWindowTempData, ModalDimBgColor) == 0x230, "A2 PATCH: DC.ModalDimBgColor, Begin 0x14443148a");
static_assert(sizeof(ImGuiLayout) == 0x78, "A2 PATCH: ImGuiLayout, CreateNewLayout 0x144459d41");
static_assert(sizeof(ImGuiLayoutItem) == 0x30, "A2 PATCH: ImGuiLayoutItem, GenerateLayoutItem 0x1444d2193");
#endif
