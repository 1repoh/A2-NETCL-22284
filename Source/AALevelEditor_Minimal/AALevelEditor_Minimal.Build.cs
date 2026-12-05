using UnrealBuildTool;

public class AALevelEditor_Minimal : ModuleRules
{
	public AALevelEditor_Minimal(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
		bLegacyPublicIncludePaths = true;
		ShadowVariableWarningLevel = WarningLevel.Warning;
		bValidateCircularDependencies = false;
		PublicDependencyModuleNames.AddRange(new string[] { "AAProgression", "Core", "CoreUObject", "Engine", "EnhancedInput", "NetCore", "NetVars" });
	}
}
