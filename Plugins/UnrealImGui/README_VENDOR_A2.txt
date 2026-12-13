UnrealImGui vendor plugin (runtime module "ImGui", /Script/ImGui): pin findings (mc helper #32, 2026-12-05)
STATUS (2026-12-07): STAGED. Source/ImGui = IDI-Systems/UnrealImGui net_imgui 2995b10 (MIT), adapted: Dear ImGui is A2's 1.90.6 docking +
Stack Layout copy (ThirdParty/ImGui, External "ImGuiLibrary" module, compiled by ImGuiImplementation.cpp like IDI), ImPlot 0.14 from
2995b10, NetImgui 1.9 sources present but disabled (NetImguiLibrary.Build.cs kUseNetImgui = false). A2 fork-only module virtuals
(NetImgui glue, see A2 MODIFICATIONS 3/4) are not reconstructed.

LINEAGE (evidence)
  - Settings/console/log strings are segross/UnrealImGui's: UImGuiSettings {ImGuiInputHandlerClass, ToggleInput, CanvasSize,
    DPIScale, bShare*Input, bUseSoftwareCursor}, "ImGui.ToggleInput"/"ImGui.ToggleDemo"/..., LogImGuiInput(Handler),
    Source\ImGui\Private\Widgets\SImGuiLayout.cpp (__FILE__ 0x147fbb5a0).
  - The fork is IDI-Systems/UnrealImGui (github.com/IDI-Systems/UnrealImGui, MIT, LICENSE "Copyright (c) 2017-2021 Sebastian
    Gross"). The shipped ImGui.uplugin (Extracted\A2\Plugins\UnrealImGui) has VersionName "0.1.0" + Runtime/PreDefault,
    which exists only in IDI's uplugin (063e8a9 2022-10-14 .. 2025-03), differing just by IDI's "Category": "Debug" line.
    segross and benui-dev never used 0.1.0.
  - Bundled libraries in shipping: ImPlot "0.14" (0x147fc44fc, demo "ImPlot 0.14" 0x147fc6dc0 referenced at 0x14456031b;
    ImPlot::* exported, e.g. ?CreateContext@ImPlot@@...). NetImgui "1.9" (0x147fa733c, next to "About NetImgui...").
  - IDI window where ImPlot = 0.14 AND NetImgui = 1.9: branch net_imgui, e65fd85e73085abcb353890b19cb2cab914d946c
    (2023-06-03 "NetImgui 1.9 update") .. 2995b10d57685ed156a084d0bf3c59ee13ce9ddb (2023-07-16), before a0bbb88
    (ImPlot 0.15, 2023-07-19). TEXT() literal sets of Source/ImGui are identical across that window (23 of 74 present in
    the exe; the rest are editor/non-shipping only), so strings cannot narrow it further. Best base: 2995b10.
  - Licenses at 2995b10: LICENSE (MIT, segross), ImGuiLibrary/LICENSE.txt (MIT, ocornut), ImPlotLibrary/LICENSE (MIT,
    Evan Pezent), NetImguiLibrary/LICENSE.txt + Client/LICENSE.txt (MIT, Sammy Fatnassi).

A2 MODIFICATIONS ALREADY VISIBLE (so no public commit matches)
  1. Dear ImGui swapped to 1.90.6 WIP docking b555984a + Stack Layout (IDI at 2995b10 ships 1.89.7, no docking).
     Plugin glue had to be adapted; legacy KeyMap IO is still in use (IO+0x3902 = -1), consistent with pre-2024 IDI input code.
  2. ThirdParty folder renamed: shipping __FILE__ is Source\ThirdParty\ImGui\Private\imgui_demo.cpp (IDI: ImGuiLibrary\Private).
  3. NetImgui SERVER UI sources were compiled in ("This 'NetImgui Server' application allows connection..." 0x147fa7b60,
     "Server Configuration", "netImgui.cfg" 0x147fc1ae8). They are absent from every IDI/segross commit; the source is
     sammyfreg/netImgui's ServerApp. All of these strings are UNREFERENCED by code (pedis refs: none), i.e. linker-stripped.
  4. A context-proxy init 0x144457120 sets io.BackendPlatformName = "NetImgui" (0x147fa7f30), BackendRendererName =
     "DirectX11", IniFilename = NULL (+0x58 byte clear), and clears ConfigFlags bit 10 (ViewportsEnable).
     TODO(ida 0x144457120): identify the owner (vendor ContextProxy vs NetImgui server glue).
  5. FImGuiModule vtable: A2ImGui ToggleImGui 0x1445c3e97 calls the module's slot +0x90 to get FImGuiModuleProperties&
     (bytes 0,1,3,4,5 = InputEnabled, KbNav, KbShared, GpShared, MouseShared). With IDI 2995b10's FImGuiModule
     (8 IModuleInterface slots, WITH_EDITOR-only AddEditorImGuiDelegate dropped, overloads reversed, assuming
     IMGUI_WITH_OBSOLETE_DELEGATES=1; with 0 it moves even lower), GetProperties() lands at +0x80/+0x88, not +0x90. So shipping has ONE extra virtual before it (A2 addition or a later IDI API).
     TODO(ida): dump the FImGuiModule vftable (find it via the module ctor / IMPLEMENT_MODULE "ImGui") before staging.

NETIMGUI RUNTIME STATE
  - Shipping config: no NetImgui key anywhere in Extracted\A2\Config (DefaultImGui.ini has only [/Script/ImGui.ImGuiSettings]:
    ToggleInput T+Shift+Alt, bShare*Input False, ImGuiInputHandlerClass /Script/ImGui.ImGuiInputHandler,
    CanvasSize Viewport 3840x2160 bExtendToViewport). The plugin config (ImGui.uplugin) has no NetImgui setting either.
  - Binary: no live NetImgui client code was found. NetImgui wide strings (UE listen-port logs) are absent and every NetImgui
    ANSI string is unreferenced. => treat as NETIMGUI_ENABLED=0 (IDI ImGui.Build.cs line 52 branch). Pin it as
    NetImgui 1.9 (IDI e65fd85) and keep it DISABLED when the vendor module is staged.

WIRING CONSEQUENCE
  Shipping compiled Dear ImGui inside the vendor "ImGui" module. The staged ThirdParty module "ImGuiLibrary" is a stand-in
  until the vendor module is reconstructed. At that point, compile imgui in exactly ONE module (two copies = two GImGui) and
  re-point A2ImGui's dependency from "ImGuiLibrary" to "ImGui".
