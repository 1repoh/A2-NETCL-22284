// A2 (not upstream): Dear ImGui user config, selected through IMGUI_USER_CONFIG (ImGuiLibrary.Build.cs).
// The upstream files next to this one are pristine ocornut/imgui (see README_A2.txt). Keep this file free of UE headers:
// it is included first by imgui.h, also from imgui.cpp TUs that include <windows.h> after it.
//
// Shipping evidence (A2-Win64-Shipping.exe):
//  - IM_ASSERT compiles to nothing in shipping: ImGui::NewFrame 0x1444fec30, Begin 0x14442cec0, Render 0x144515de0 and
//    EndFrame 0x14448db60 carry no assert code (an upstream /Od build with the default assert() has a _wassert call at
//    the top of NewFrame). Non-shipping builds route asserts to a non-fatal UE ensure instead (dev aid, not in shipping).
//  - No IMGUI_DISABLE_* / IMGUI_USE_* option is set: the About window's "Config/Build Information" literals at
//    0x147fbd038..0x147fbd0c0 list only __cplusplus, _WIN32, _WIN64, _MSC_VER, _MSVC_LANG, IMGUI_HAS_VIEWPORT, IMGUI_HAS_DOCK.
//  - Obsolete key IO is ON (ImGuiIO::BackendUsingLegacyKeyArrays stored at IO+0x3902 = -1 by the ImGuiIO ctor 0x1444121d0).
#pragma once

#ifndef UE_BUILD_SHIPPING
#define UE_BUILD_SHIPPING 0
#endif

#if UE_BUILD_SHIPPING
#define IM_ASSERT(_EXPR) ((void)0)
#else
IMGUILIBRARY_API void A2ImGuiAssertFailed(const char* Expr, const char* File, int Line);
#define IM_ASSERT(_EXPR) ((_EXPR) ? (void)0 : A2ImGuiAssertFailed(#_EXPR, __FILE__, __LINE__))
#endif
