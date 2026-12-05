// mc helper #32: Dear ImGui 1.90.6 WIP (19052), docking branch, ocornut/imgui commit b555984a (pristine), see README_A2.txt.
// Shipping layout: A2\Plugins\UnrealImGui\Source\ThirdParty\ImGui\Private\imgui_demo.cpp (__FILE__ literals 0x147fa6240..).
// Shipping build config: the whole UnrealImGui plugin, Dear ImGui included, was compiled WITHOUT optimization
// (frame-spilled /Od code in ImGuiIO ctor 0x1444121d0, NewFrame 0x1444fec30, SImGuiLayout code 0x1444557a0), small
// inline members inlined (ImVector::operator[] in NewFrame), buffer security checks on (Begin ends with the /GS cookie check).
using System.IO;
using UnrealBuildTool;

public class ImGuiLibrary : ModuleRules
{
	public ImGuiLibrary(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.NoPCHs;
		bUseUnity = false;
		OptimizeCode = CodeOptimization.Never;   // shipping: unoptimized (see header comment)
		bDisableStaticAnalysis = true;
		bEnableUndefinedIdentifierWarnings = false;
		ShadowVariableWarningLevel = WarningLevel.Off;
		UnsafeTypeCastWarningLevel = WarningLevel.Off;

		PrivateDependencyModuleNames.Add("Core"); // ImGuiLibraryModule.cpp only

		PublicIncludePaths.Add(Path.Combine(ModuleDirectory, "Public"));

		// Export the C++ API from this module's DLL (modular editor) through the UBT-generated IMGUILIBRARY_API.
		PublicDefinitions.Add("IMGUI_API=IMGUILIBRARY_API");
		PublicDefinitions.Add("IMGUI_USER_CONFIG=\"A2ImGuiConfig.h\"");

		// Win32 default clipboard/IME functions stay enabled as in shipping (no IMGUI_DISABLE_WIN32_* define).
		if (Target.Platform == UnrealTargetPlatform.Win64)
		{
			PublicSystemLibraries.AddRange(new string[] { "user32.lib", "imm32.lib" });
			// Dear ImGui TUs include no UE header, so the DLLEXPORT macro behind IMGUILIBRARY_API is undefined there (same as LuauLib).
			PrivateDefinitions.Add("DLLEXPORT=__declspec(dllexport)");
		}
	}
}
