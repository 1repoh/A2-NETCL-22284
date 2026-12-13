using UnrealBuildTool;

public class A2ForkCompat : ModuleRules
{
	public A2ForkCompat(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
		PrivateDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject" });
	}
}
