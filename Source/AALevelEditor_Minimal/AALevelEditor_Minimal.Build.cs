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
		// SandboxEngine (USandboxEngine::objectMap, UGamemodesManager) is reached by the lock RPCs and the player map; SandboxEngine
		// depends on A2, which depends on this module, so the reference is circular.
		PrivateDependencyModuleNames.Add("SandboxEngine");
		CircularlyReferencedDependentModules.Add("SandboxEngine");
	}
}
