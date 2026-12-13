Dear ImGui for A2 (staged by mc helper #32, 2026-12-05; Boss decisions 2026-12-05: (1) b555984a, (2) stack layout per (a)+(b))

BASE (official ocornut/imgui, https://github.com/ocornut/imgui.git)
  Commit : b555984a94b1c5a5f2f192d1513547c4b112c976 ("Merge branch 'master' into docking", 2024-04-18), tree caf48b99337fdae32b705c83f7a2b8b1e98d87ef
  Branch : docking. The only first-parent docking commit with IMGUI_VERSION_NUM 19052. There is NO tag: shipping sits
           between v1.90.5-docking (1db579d4) and v1.90.6-docking (e391fe2e, which does not match: KeyMap moved, ctx 0x64B0).
  Byte-identical to upstream (git blob ids, checked with `git hash-object --no-filters`, LF):
    imconfig.h d556cbaf  imstb_rectpack.h f6917e7a  imstb_textedit.h c30f1a12  imstb_truetype.h 35c827e6
    imgui_demo.cpp 2bc8720b  imgui_draw.cpp 699ed6d5  imgui_tables.cpp 29998690  imgui_widgets.cpp 8b027414  LICENSE.txt 3282f5b5
  PATCHED (A2 PATCH, below): imgui.h (base 0b4012e5), imgui_internal.h (base e192242e), imgui.cpp (base 12b9530b).
  Not included: backends/, examples/, misc/.

A2 PATCH = Stack Layout, ocornut/imgui PR #846 by thedmd (open PR, MIT: the PR tree's LICENSE.txt is imgui's MIT license,
  "Copyright (c) 2014-2024 Omar Cornut"; the PR touches only imgui.cpp/.h/imgui_internal.h/imgui_demo.cpp)
  PR revision used: 6f6052c3822ba163c024b0d2e30e686876db8aec "Stack Layout implementation v2.0". It was the PR head
    from 2024-01-22T10:10:41Z to 2024-07-06 (issue #846 timeline, head_ref_force_pushed events), i.e. live when 19052
    existed. Parent (base) 9b1790bd (1.90.1 WIP). Current PR head 1d072e52 (v2.2, 1.93.0) is a different design:
    external imgui_stacklayout.* files and no ImGuiWindowTempData fields. It does NOT match shipping.
  Fetched with git directly from github.com/ocornut/imgui (refs/pull/846/head + SHA fetches). Nothing was run from it.
  Upstream diff kept as A2Patches\PR846_v2.0_6f6052c_upstream.diff (imgui.cpp/.h/internal.h/demo, 9b1790bd..6f6052c).
  Applied by 3-way merge onto b555984a. Final delta: A2Patches\A2_PATCH_StackLayout_PR846_6f6052c.diff. Every hunk has a
  `// A2 PATCH (ida 0x...)` line (48 markers; the markers are the only lines not from PR #846 or upstream).
  Conflict resolution, reconstructed from IDA (the PR base predates docking and ModalDimBgColor's position):
    - ImGuiWindowTempData: CurrentLayout/CurrentLayoutItem/LayoutStack/Layouts placed BEFORE ModalDimBgColor
      (Begin 0x14443148a writes ModalDimBgColor at window+0x230; ItemSize 0x1444f28cd reads CurrentLayout at +0x200).
    - ImGuiStyleVar_LayoutAlign / GStyleVarInfo entry placed AFTER the docking DockingSeparatorSize entry
      (GStyleVarInfo 0x147fc9090: [31] = {Float,1,0xD8}, [32] = {Float,1,0x84}).
    - Both IMGUI_HAS_VIEWPORT/IMGUI_HAS_DOCK and IMGUI_HAS_STACK_LAYOUT defined.
  NOT applied: the PR's imgui_demo.cpp "Stack Layout" section. Shipping's /Od demo object keeps all its literals
    (e.g. "Dear ImGui Demo" 0x147fc6e60), yet the PR demo strings ("Stack Layout", "Layout widgets:") are absent.

SPOT-DIFF vs shipping (upstream+patch built /Od with cl and compared by structural token stream; tools in scratchpad\mc32\tools)
  identical (1.000): Render 0x144515de0, EndFrame 0x14448db60, ItemSize 0x1444f2870, ItemAdd 0x1444f1ec0, ButtonEx 0x144441a20,
    ImGuiStyle ctor 0x144413760, ~ImGuiWindow 0x14441bd40, BeginLayout 0x144436bf0, EndLayout 0x14448e800,
    BeginHorizontal(const char*) 0x144435e70, BeginVertical(const char*) 0x14443e240, EndHorizontal 0x14448e7a0,
    EndVertical 0x144495e10, FindLayout 0x144499fd0, CreateNewLayout 0x144459d00, PushLayout 0x1445112f0,
    PopLayout 0x14450ca90, BeginLayoutItem 0x144436ea0, EndLayoutItem 0x14448ed40, GenerateLayoutItem 0x1444d2140,
    CalculateLayoutSize 0x1444452a0, CalculateLayoutItemAlignmentOffset 0x144445160, BalanceLayoutSprings 0x14442c8d0,
    BalanceLayoutItemAlignment 0x14442c790, BalanceLayoutItemsAlignment 0x14442c860, BalanceChildLayouts 0x14442c580,
    TranslateLayoutItem 0x144589460, SignedIndent 0x144567ce0, HasAnyNonZeroSpring 0x1444dbd20.
  NewFrame 0x1444fec30 0.992, Begin 0x14442cec0 0.996, End 0x14448c820 0.989: these differ only in instruction order or
    compiler codegen (inline memset, an inlined helper, the /GS cookie check, lea vs add).
  Not in shipping (unreferenced, so stripped by the linker; PR source kept, unverified): BeginHorizontal/BeginVertical
    (const void*) and (int) overloads, Spring, SuspendLayout, ResumeLayout, AddLayoutSpring.

PIN EVIDENCE (A2-Win64-Shipping.exe)
  "Dear ImGui 1.90.6 WIP (19052)" 0x147fb08c8. "define: IMGUI_HAS_DOCK" 0x147fbd0c0. "##DockNode_%02X" 0x147fb0ce8.
  Sizes are asserted in Private\A2ImGuiLayoutAsserts.cpp: ImGuiIO 0x3918, ImGuiStyle 0x470, ImGuiWindow 0x4B8,
  ImGuiContext 0x64D0 (+ field offsets). A cl /W4 compile of this folder is clean and passes them (UE_BUILD_SHIPPING 0 and 1).

SHIPPING BUILD CONFIG -> this module
  Path A2\Plugins\UnrealImGui\Source\ThirdParty\ImGui\Private\*.cpp (__FILE__). Unoptimized (OptimizeCode = Never),
  no IM_ASSERT code, no IMGUI_DISABLE_* options, legacy key IO on, IMGUI_API exported.
  Own files: Public\A2ImGuiConfig.h (IMGUI_USER_CONFIG), Private\ImGuiLibraryModule.cpp, Private\A2ImGuiLayoutAsserts.cpp.
  In shipping, these sources were compiled INSIDE the vendor runtime module "ImGui" (IDI-Systems/segross layout:
  ThirdPartyBuildImGui.cpp includes them). See ..\..\..\README_VENDOR_A2.txt before wiring the vendor module:
  imgui may be compiled in only ONE module, or there will be two GImGui.
