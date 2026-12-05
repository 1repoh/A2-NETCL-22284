using UnrealBuildTool;

public class SandboxEngine : ModuleRules
{
	public SandboxEngine(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
		bLegacyPublicIncludePaths = true;
		ShadowVariableWarningLevel = WarningLevel.Warning;
		bValidateCircularDependencies = false;
		PublicDependencyModuleNames.AddRange(new string[] { "A2", "A2ImGui", "AAProgression", "Core", "CoreUObject", "Engine", "Luau", "NetCore", "NetVars" });
		CircularlyReferencedDependentModules.Add("A2");
	}
}
