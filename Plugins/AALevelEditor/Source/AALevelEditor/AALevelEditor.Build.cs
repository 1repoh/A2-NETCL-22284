// A2 in-game level editor. The editor UI and its level.json model (Private/EditorCore) are plain C++ shared with the standalone draft
// app (Tools/A2EditorUI); this module hosts them in-game on Dear ImGui (UnrealImGui "ImGui") over the live SandboxEngine gamemode.
using System.IO;
using UnrealBuildTool;

public class AALevelEditor : ModuleRules
{
	public AALevelEditor(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
		ShadowVariableWarningLevel = WarningLevel.Warning;
		bEnableExceptions = false;
		bUseUnity = false; // the shared EditorCore sources keep file-local helpers with common names
		CppStandard = CppStandardVersion.Cpp20;

		PrivateIncludePaths.Add(Path.Combine(ModuleDirectory, "Private", "EditorCore"));
		PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "ImGui" });
		PrivateDependencyModuleNames.AddRange(new string[]
		{
			"InputCore", "Slate", "SlateCore", "Json", "ImGui", "NetVars", "SandboxEngine", "Luau", "AALevelEditor_Minimal", "EnhancedInput"
		});
		// nlohmann/json without exceptions (parse errors are checked through is_discarded()), Windows min/max off for <algorithm>
		PrivateDefinitions.Add("JSON_NOEXCEPTION=1");
		PrivateDefinitions.Add("IMGUI_DEFINE_MATH_OPERATORS");
	}
}
