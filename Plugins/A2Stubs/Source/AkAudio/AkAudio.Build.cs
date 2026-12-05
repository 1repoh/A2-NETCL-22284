using UnrealBuildTool;

public class AkAudio : ModuleRules
{
	public AkAudio(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
		bLegacyPublicIncludePaths = true;
		ShadowVariableWarningLevel = WarningLevel.Warning;
		bValidateCircularDependencies = false;
		PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "MovieScene", "NetCore", "PhysicsCore", "SlateCore", "UMG", "WwiseObjectUtils", "WwiseResourceLoader" });
	}
}
