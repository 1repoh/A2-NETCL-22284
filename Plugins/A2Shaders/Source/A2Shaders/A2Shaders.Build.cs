// @reconstructed (hand module: A2Shaders has no reflected types, so genproject only emits its .uplugin)
using UnrealBuildTool;

public class A2Shaders : ModuleRules
{
	public A2Shaders(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
		PublicDependencyModuleNames.AddRange(new string[] { "Core", "RenderCore" });
	}
}
